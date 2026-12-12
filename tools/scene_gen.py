#!/usr/bin/env python3
"""Generates the open-field scene file (grass ground and cloud sky) for the game. All original, procedural.

Usage: python3 tools/scene_gen.py field OUT_DIR [PREVIEW_DIR]
Needs numpy, Pillow and scipy. Writes OUT_DIR/field.sc (about 0.6 MB). The preview directory gets
ground_tile.png, ground_mips.png and sky.png for a quick look.

File layout (little endian):
  'SC01', 10 x u16: gw gh tpm ncol nlu nlv skw skh skcols nphase
  ground palette: ncol x (r g b)
  ground rip-map: for lv in 0..nlv-1, for lu in 0..nlu-1: (gw>>lu) x (gh>>lv) bytes of palette indices
      (level lu halves the width, level lv halves the height; texels per metre = tpm >> level)
  sky cloud density: skh rows x skw bytes, 0 = thin cloud, skcols-1 = dense (wraps around horizontally)
  per phase: fog colour (r g b), then per sky row: thin cloud colour (r g b), dense cloud colour (r g b)
Phases: only 0 (day, grey overcast) so far; dusk, evening and night come with the time-of-day step.
"""
import os, struct, sys
import numpy as np
from PIL import Image
from scipy.ndimage import map_coordinates

GW, GH, TPM = 256, 512, 32          # level 0: 8 m x 16 m of ground at 32 texels per metre
NLU, NLV, NCOL = 4, 7, 64
SKW, HOR, SKCOL = 512, 200, 64      # sky image is half horizontal resolution, wraps after SKW columns
SKH = HOR + 1
FOCAL = 400.0
FOG = np.array([120, 128, 132], np.float32)   # same as SKY in main.c


def sstep(a, b, x):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


def fnoise(h, w, ph, pw, kmin, kmax, beta, rng):
    """Periodic band-limited noise, zero mean, unit deviation. ph, pw: tile size in physical units;
    kmin, kmax: cycles per unit; beta: power-spectrum slope."""
    spec = np.fft.fft2(rng.standard_normal((h, w)))
    ky = np.fft.fftfreq(h)[:, None] * h / ph
    kx = np.fft.fftfreq(w)[None, :] * w / pw
    k = np.sqrt(kx * kx + ky * ky)
    k[0, 0] = 1e9
    amp = k ** (-beta / 2) / (1 + (kmin / k) ** 4) / (1 + (k / kmax) ** 4)
    amp[0, 0] = 0
    n = np.fft.ifft2(spec * amp).real
    return ((n - n.mean()) / n.std()).astype(np.float32)


def make_ground(rng):
    m1 = fnoise(GH, GW, 16, 8, 0.12, 0.9, 2.6, rng)     # lush / dry patches, metres across
    m2 = fnoise(GH, GW, 16, 8, 0.25, 1.8, 2.4, rng)     # bare earth patches
    clump = fnoise(GH, GW, 16, 8, 1.0, 5.0, 2.0, rng)   # tufts, decimetres
    grain = fnoise(GH, GW, 16, 8, 5.0, 16.0, 0.0, rng)  # blades, texel scale
    hue = fnoise(GH, GW, 16, 8, 0.5, 3.0, 2.0, rng)
    dry = sstep(-0.2, 1.3, m1)[..., None]
    earth = sstep(1.1, 1.9, m2)[..., None]
    lush, dryc, earthc = (np.array(c, np.float32) for c in ((64, 80, 44), (108, 102, 66), (86, 70, 52)))
    col = lush * (1 - dry) + dryc * dry
    col = col * (1 - earth) + earthc * earth
    col[..., 1] *= 1 + 0.07 * hue                       # slight yellow / blue-green drift
    shade = 1 + 0.20 * clump + 0.14 * grain
    shade *= 1 - 0.22 * sstep(0.4, 1.6, -clump)         # dark pockets between tufts
    col = col * shade[..., None]
    grey = col.mean(-1, keepdims=True)
    col = grey + (col - grey) * 0.82                    # overcast light: less saturated
    r = rng.random((GH, GW))
    col[r < 0.006] = np.array((150, 140, 82)) * rng.uniform(.75, 1.1, ((r < 0.006).sum(), 1))   # dead blades
    col[r > 0.992] = np.array((22, 30, 16)) * rng.uniform(.8, 1.3, ((r > 0.992).sum(), 1))      # dark gaps
    return np.clip(col, 0, 255)


def rip_levels(img):
    out = []
    for lv in range(NLV):
        row = []
        for lu in range(NLU):
            h, w = GH >> lv, GW >> lu
            row.append(img.reshape(h, 1 << lv, w, 1 << lu, 3).mean((1, 3)))
        out.append(row)
    return out


def quantize(levels):
    """One shared NCOL palette for every level, no dithering."""
    sample = np.concatenate([lv.reshape(-1, 3) for row in levels for lv in row[:1] + row[1:2]]).astype(np.uint8)
    pal_img = Image.fromarray(sample.reshape(-1, 1, 3)).quantize(NCOL, Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    pal = np.array(pal_img.getpalette()[:NCOL * 3], np.uint8).reshape(NCOL, 3)
    idx = []
    for row in levels:
        r = []
        for lv in row:
            d = ((lv[:, :, None, :] - pal[None, None].astype(np.float32)) ** 2).sum(-1)
            r.append(d.argmin(-1).astype(np.uint8))
        idx.append(r)
    return pal, idx


def make_sky(rng):
    P = 1024
    base = fnoise(P, P, P, P, 2.5 / P, 0.035, 3.6, rng)
    wx = fnoise(P, P, P, P, 1.5 / P, 5.0 / P, 2.5, rng) * 16
    wy = fnoise(P, P, P, P, 1.5 / P, 5.0 / P, 2.5, rng) * 16
    yy, xx = np.mgrid[0:P, 0:P].astype(np.float32)
    base = map_coordinates(base, [yy + wy, xx + wx], order=1, mode='grid-wrap')
    lo, hi = np.percentile(base, [4, 96])
    base = np.clip((base - lo) / (hi - lo), 0, 1)
    pyr = [base]
    while len(pyr) < 11:
        b = pyr[-1]
        pyr.append(b.reshape(b.shape[0] // 2, 2, b.shape[1] // 2, 2).mean((1, 3)))
    S = 420.0                                   # plane texels per unit of cloud height
    seam = 96
    wide = SKW + seam
    dx = (np.arange(wide) - SKW / 2) * 2 + 1.0  # screen pixel offset of each image column
    img = np.zeros((SKH, wide), np.float32)
    for y in range(SKH):
        e = HOR - y + 0.5                       # pixels above the horizon
        z0, fz, fx = S * FOCAL / e, S * FOCAL / (e * e), 2 * S / e
        x = dx * S / e
        lev = int(np.clip(np.floor(np.log2(max(fx, 1.0))) + (1 if e < 80 else 0), 0, 10))   # extra blur low in the sky, no crawling grain
        taps = int(np.clip(round(fz / max(fx, 1.0)), 1, 24))
        acc = 0
        for k in range(taps):
            z = z0 + ((k + 0.5) / taps - 0.5) * fz
            c = [np.full(wide, z / 2 ** lev), x / 2 ** lev]
            acc = acc + map_coordinates(pyr[lev], c, order=1, mode='grid-wrap')
        v = acc / taps
        d = 0.22 + 0.56 * sstep(0.08, 0.92, v)
        img[y] = 0.45 + (d - 0.45) * sstep(4.0, 95.0, e)    # haze takes the contrast away near the horizon
    out = np.zeros((SKH, SKW), np.float32)
    out[:, seam:] = img[:, seam:SKW]
    w = ((np.arange(seam) + 0.5) / seam)[None]
    out[:, :seam] = img[:, SKW:SKW + seam] * (1 - w) + img[:, :seam] * w   # cross-fade so the image wraps
    return np.clip(np.round(out * (SKCOL - 1)), 0, SKCOL - 1).astype(np.uint8)


def sky_colours():
    rows = []
    for y in range(SKH):
        s = (y / HOR) ** 1.6
        thin = np.array((124, 134, 148)) * (1 - s) + FOG * s
        dense = np.array((62, 68, 78)) * (1 - s) + FOG * s
        rows.append((np.round(thin), np.round(dense)))
    return rows


def main():
    if len(sys.argv) < 3 or sys.argv[1] != 'field':
        sys.exit(__doc__)
    out_dir = sys.argv[2]
    prev = sys.argv[3] if len(sys.argv) > 3 else None
    os.makedirs(out_dir, exist_ok=True)
    rng = np.random.default_rng(2026)
    ground = make_ground(rng)
    levels = rip_levels(ground)
    pal, idx = quantize(levels)
    sky = make_sky(rng)
    rows = sky_colours()
    path = os.path.join(out_dir, 'field.sc')
    with open(path, 'wb') as f:
        f.write(b'SC01' + struct.pack('<10H', GW, GH, TPM, NCOL, NLU, NLV, SKW, SKH, SKCOL, 1))
        f.write(pal.tobytes())
        for lv in range(NLV):
            for lu in range(NLU):
                f.write(idx[lv][lu].tobytes())
        f.write(sky.tobytes())
        f.write(bytes(FOG.astype(np.uint8)))
        for thin, dense in rows:
            f.write(bytes(thin.astype(np.uint8)) + bytes(dense.astype(np.uint8)))
    print('field.sc', os.path.getsize(path) // 1024, 'KB')
    if prev:
        os.makedirs(prev, exist_ok=True)
        Image.fromarray(pal[idx[0][0]]).save(os.path.join(prev, 'ground_tile.png'))
        sheet = np.zeros((GH >> 0, GW + 20 + 128 + 20 + 64, 3), np.uint8)
        sheet[:, :GW] = pal[idx[0][0]]
        sheet[:GH >> 1, GW + 20:GW + 20 + 128] = pal[idx[1][1]]
        sheet[:GH >> 3, GW + 40 + 128:GW + 40 + 128 + 32] = pal[idx[3][3]]
        Image.fromarray(sheet).save(os.path.join(prev, 'ground_mips.png'))
        pl = np.zeros((SKH, SKW, 3), np.uint8)
        for y in range(SKH):
            t = sky[y].astype(np.float32)[:, None] / (SKCOL - 1)
            pl[y] = np.clip(rows[y][0] * (1 - t) + rows[y][1] * t, 0, 255)
        Image.fromarray(pl).save(os.path.join(prev, 'sky.png'))


if __name__ == '__main__':
    main()
