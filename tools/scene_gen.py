#!/usr/bin/env python3
"""Generates the open-field scene file (grass ground and cloud sky) for the game. All original, procedural.

Usage: python3 tools/scene_gen.py field|forest|graveyard OUT_DIR [PREVIEW_DIR]
Needs numpy, Pillow and scipy. Writes OUT_DIR/field.sc, forest.sc or graveyard.sc (about 0.6 MB each). The game takes the sky and fog
from field.sc only; forest.sc and graveyard.sc carry the same layout but an empty sky, and only its ground is used. The preview directory gets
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
from PIL import Image, ImageDraw, ImageFilter
from scipy.ndimage import map_coordinates

GW, GH, TPM = 512, 1024, 64         # level 0: 8 m x 16 m of ground at 64 texels per metre (0.16)
NLU, NLV, NCOL = 5, 8, 64
SKW, HOR, SKCOL = 512, 200, 64      # sky image is half horizontal resolution, wraps after SKW columns
SKH = HOR + 1
FOCAL = 400.0
FOG = np.array([42, 42, 62], np.float32)   # same as SKY in main.c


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


def wrapped(d, fn):
    """Calls fn(dx, dy) for the nine tile offsets so that whatever it draws wraps around the tile edges."""
    for ox in (-GW, 0, GW):
        for oy in (-GH, 0, GH):
            fn(ox, oy)


SC = TPM / 32.0          # drawing sizes below are written for 32 texels per metre and scaled by this
AREA = 1.6   # object count per tile relative to 0.15 (richer detail; the tile is still 8 m x 16 m)


def _drawer(img, rng):
    d = ImageDraw.Draw(img)

    def line(px, py, a, ln, c, w):
        x2, y2 = px + ln * np.cos(a), py + ln * np.sin(a)
        wrapped(d, lambda ox, oy: d.line([px + ox, py + oy, x2 + ox, y2 + oy], fill=c, width=max(1, int(round(w)))))

    def blob(px, py, r, c):
        wrapped(d, lambda ox, oy: d.ellipse([px + ox - r, py + oy - r * 0.7, px + ox + r, py + oy + r * 0.7], fill=c))

    def curve(px, py, a, ln, c, w0, w1, rng, bend=0.35):
        """Tapering, wandering line: roots and cracks."""
        n = max(4, int(ln / 3))
        for i in range(n):
            f = i / n
            a += rng.uniform(-bend, bend) * 0.5
            x2, y2 = px + ln / n * np.cos(a), py + ln / n * np.sin(a)
            w = w0 + (w1 - w0) * f
            wrapped(d, lambda ox, oy: d.line([px + ox, py + oy, x2 + ox, y2 + oy], fill=c, width=max(1, int(round(w)))))
            px, py = x2, y2
    return d, line, blob, curve


def rr(rng, c, lo=.7, hi=1.1):
    k = rng.uniform(lo, hi)
    return tuple(int(min(255, v * k)) for v in c)


def make_field_ground(rng):
    """Night path between corn: dark compacted dirt, ruts, cracks, pebbles, fallen corn leaves and husks."""
    clod = fnoise(GH, GW, 16, 8, 1.0, 9.0, 1.8, rng)
    grain = fnoise(GH, GW, 16, 8, 8.0, 28.0, 0.0, rng)
    big = fnoise(GH, GW, 16, 8, 0.12, 1.2, 2.4, rng)
    ruts = fnoise(GH, GW, 16, 8, 0.3, 0.7, 1.0, rng)
    dry = sstep(0.3, 1.3, fnoise(GH, GW, 16, 8, 0.25, 1.5, 2.4, rng))[..., None]
    base = np.array((44, 40, 46), np.float32) * (1 - dry) + np.array((58, 52, 52), np.float32) * dry
    col = base * (1 + 0.20 * clod + 0.14 * grain + 0.10 * big - 0.06 * ruts)[..., None]
    img = Image.fromarray(np.clip(col, 0, 255).astype(np.uint8))
    d, line, blob, curve = _drawer(img, rng)
    for _ in range(int(120 * AREA)):                       # cracks in the dry earth
        curve(rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(0, 6.3), rng.uniform(20, 70) * SC, (22, 20, 24), 2 * SC, 1, rng, 0.8)
    for _ in range(int(420 * AREA)):                       # pebbles with a darker underside
        px, py, r = rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(0.7, 1.7) * SC
        blob(px, py + 0.6 * SC, r, (22, 21, 25))
        blob(px, py, r, rr(rng, (60, 59, 66), .6, 1.05))
    for _ in range(int(560 * AREA)):                       # fallen corn leaves, long and curved
        c = rr(rng, (88, 78, 62), .45, 0.9)
        curve(rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(0, 6.3), rng.uniform(14, 40) * SC, c, 3.0 * SC, 1, rng, 0.5)
    for _ in range(int(70 * AREA)):                        # husks and dry stalks
        c = rr(rng, (104, 92, 70), .45, .85)
        curve(rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(0, 6.3), rng.uniform(10, 26) * SC, c, 2 * SC, 1, rng, 0.6)
    out = np.asarray(img.filter(ImageFilter.GaussianBlur(0.5 * SC)), np.float32)
    wet = sstep(0.5, 1.7, fnoise(GH, GW, 16, 8, 0.2, 1.0, 2.2, rng))[..., None]     # soft dark damp patches
    return out * (1 - 0.35 * wet)


def make_forest_ground(rng):
    """Night forest floor: dark loam and moss, dense dim needles, roots, stones, dead leaves, a few pale grass blades."""
    clod = fnoise(GH, GW, 16, 8, 1.0, 9.0, 1.8, rng)
    grain = fnoise(GH, GW, 16, 8, 8.0, 28.0, 0.0, rng)
    big = fnoise(GH, GW, 16, 8, 0.12, 1.2, 2.4, rng)
    moss = sstep(0.2, 1.4, fnoise(GH, GW, 16, 8, 0.2, 1.6, 2.6, rng))[..., None]
    wet = sstep(0.4, 1.6, fnoise(GH, GW, 16, 8, 0.15, 0.9, 2.2, rng))[..., None]
    litter = np.array((34, 31, 30), np.float32) * (1 - wet) + np.array((24, 24, 28), np.float32) * wet
    green = np.array((28, 40, 32), np.float32)
    col = (litter * (1 - moss) + green * moss) * (1 + 0.22 * clod + 0.16 * grain + 0.10 * big)[..., None]
    img = Image.fromarray(np.clip(col, 0, 255).astype(np.uint8))
    d, line, blob, curve = _drawer(img, rng)
    for _ in range(int(48 * AREA)):                        # roots: thick, wandering, dark with a lit top edge
        px, py, a, ln = rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(0, 6.3), rng.uniform(40, 110) * SC
        curve(px, py + 1.2 * SC, a, ln, (14, 13, 15), 6 * SC, 2 * SC, rng)
        curve(px, py, a, ln, (44, 38, 34), 5 * SC, 1.5 * SC, rng)
    for _ in range(int(1500 * AREA)):                      # pine needles: dense, short, dim
        line(rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(0, 6.3), rng.uniform(5, 12) * SC, rr(rng, (78, 62, 46), .55, 1.05), 1)
    for _ in range(int(150 * AREA)):                       # needle clumps
        px, py = rng.uniform(0, GW), rng.uniform(0, GH)
        for _ in range(int(rng.integers(6, 14))):
            a = rng.uniform(0, 6.3)
            line(px + rng.normal(0, 3 * SC), py + rng.normal(0, 3 * SC), a, rng.uniform(6, 12) * SC, rr(rng, (70, 56, 42), .6, 1.0), 1)
    for _ in range(int(150 * AREA)):                       # dead leaves
        curve(rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(0, 6.3), rng.uniform(6, 14) * SC, rr(rng, (80, 64, 46), .4, .8), 3 * SC, 1.5 * SC, rng, 0.4)
    for _ in range(int(26 * AREA)):                        # fallen twigs, forked
        px, py, a, ln = rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(0, 6.3), rng.uniform(20, 55) * SC
        c = rr(rng, (40, 33, 28), .8, 1.1)
        curve(px, py, a, ln, c, 2.2 * SC, 1.2 * SC, rng, 0.25)
        for t in (0.4, 0.7):
            line(px + ln * t * np.cos(a), py + ln * t * np.sin(a), a + rng.choice([-.7, .7]), ln * 0.35, c, 1.2 * SC)
    for _ in range(int(90 * AREA)):                        # stones
        px, py, r = rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(0.8, 2.4) * SC
        blob(px, py + 0.7 * SC, r, (14, 14, 18))
        blob(px, py, r, rr(rng, (46, 48, 54), .6, 1.1))
    for _ in range(int(90 * AREA)):                        # sparse pale grass blades, fine
        px, py = rng.uniform(0, GW), rng.uniform(0, GH)
        for _ in range(int(rng.integers(5, 11))):
            line(px + rng.normal(0, 1.2 * SC), py + rng.normal(0, 1.2 * SC), rng.uniform(0, 6.3), rng.uniform(8, 20) * SC, rr(rng, (66, 74, 64), .7, 1.15), 1)
    return np.asarray(img.filter(ImageFilter.GaussianBlur(0.45 * SC)), np.float32)


def make_graveyard_ground(rng):
    """Night graveyard ground: dark wet soil, bright moss patches, dead leaves, grave mounds, flat slabs, puddles, fine grass."""
    clod = fnoise(GH, GW, 16, 8, 1.0, 9.0, 1.8, rng)
    grain = fnoise(GH, GW, 16, 8, 8.0, 28.0, 0.0, rng)
    big = fnoise(GH, GW, 16, 8, 0.12, 1.2, 2.4, rng)
    moss = sstep(0.1, 1.3, fnoise(GH, GW, 16, 8, 0.25, 1.8, 2.6, rng))[..., None]
    moss2 = sstep(0.9, 1.7, fnoise(GH, GW, 16, 8, 0.4, 2.5, 2.2, rng))[..., None]
    wet = sstep(0.3, 1.5, fnoise(GH, GW, 16, 8, 0.15, 0.9, 2.2, rng))[..., None]
    soil = np.array((38, 36, 40), np.float32) * (1 - wet) + np.array((24, 25, 31), np.float32) * wet
    green = np.array((34, 54, 30), np.float32) * (1 - moss2) + np.array((50, 82, 36), np.float32) * moss2
    # grave mounds: long soft bumps (long axis along the walking direction), lit from the right
    yy, xx = np.mgrid[0:GH, 0:GW].astype(np.float32)
    hgt = np.zeros((GH, GW), np.float32)
    for _ in range(11):
        cx, cy = rng.uniform(0, GW), rng.uniform(0, GH)
        ax, ay = rng.uniform(0.5, 0.75) * TPM, rng.uniform(1.05, 1.5) * TPM
        dx = (xx - cx + GW / 2) % GW - GW / 2
        dy = (yy - cy + GH / 2) % GH - GH / 2
        hgt += np.exp(-((dx / ax) ** 4 + (dy / ay) ** 4) * 0.9) * rng.uniform(0.7, 1.2)
    gx = np.gradient(hgt, axis=1)
    shade = np.clip(1 + 9.0 * gx * (TPM / 64.0), 0.45, 1.6)[..., None]
    mossy = np.clip(moss + 0.55 * hgt[..., None], 0, 1)
    col = (soil * (1 - mossy) + green * mossy) * (1 + 0.22 * clod + 0.16 * grain + 0.10 * big)[..., None] * shade
    img = Image.fromarray(np.clip(col, 0, 255).astype(np.uint8))
    d, line, blob, curve = _drawer(img, rng)
    for _ in range(int(14 * AREA)):                        # flat grave slabs and kerb stones, lit edge on the right
        px, py = rng.uniform(0, GW), rng.uniform(0, GH)
        w, h = rng.uniform(0.7, 1.1) * TPM, rng.uniform(1.3, 2.0) * TPM
        c = rr(rng, (52, 54, 62), .7, 1.1)
        wrapped(d, lambda ox, oy: d.rectangle([px + ox - w / 2, py + oy - h / 2, px + ox + w / 2, py + oy + h / 2], fill=c))
        wrapped(d, lambda ox, oy: d.rectangle([px + ox + w / 2 - 1.2 * SC, py + oy - h / 2, px + ox + w / 2, py + oy + h / 2], fill=tuple(min(255, int(v * 1.22)) for v in c)))
        wrapped(d, lambda ox, oy: d.rectangle([px + ox - w / 2, py + oy - h / 2, px + ox - w / 2 + 2 * SC, py + oy + h / 2], fill=(16, 16, 20)))
        for _ in range(int(rng.integers(2, 5))):           # moss and cracks on the slab
            blob(px + rng.uniform(-w / 2, w / 2), py + rng.uniform(-h / 2, h / 2), rng.uniform(2, 6) * SC, (36, 62, 32))
    for _ in range(int(650 * AREA)):                       # dead leaves: dim grey-brown, flat
        curve(rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(0, 6.3), rng.uniform(5, 13) * SC, rr(rng, (66, 60, 56), .35, .8), 3.2 * SC, 1.5 * SC, rng, 0.4)
    for _ in range(int(16 * AREA)):                        # wet shine: irregular cold puddles with a soft highlight
        px, py, r = rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(4, 10) * SC
        for _ in range(4):
            qx, qy, qr = px + rng.normal(0, r * 0.6), py + rng.normal(0, r * 0.5), r * rng.uniform(0.5, 0.9)
            blob(qx, qy, qr, (18, 22, 32))
            blob(qx - qr * 0.1, qy - qr * 0.1, qr * 0.6, (40, 50, 72))
        blob(px - r * 0.3, py - r * 0.3, r * 0.2, (82, 96, 124))
    for _ in range(int(120 * AREA)):                       # pebbles
        px, py, r = rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(0.7, 1.7) * SC
        blob(px, py + 0.6 * SC, r, (16, 16, 20))
        blob(px, py, r, rr(rng, (56, 58, 66), .6, 1.05))
    for _ in range(int(26 * AREA)):                        # twigs
        px, py, a, ln = rng.uniform(0, GW), rng.uniform(0, GH), rng.uniform(0, 6.3), rng.uniform(16, 44) * SC
        curve(px, py, a, ln, rr(rng, (40, 33, 30), .8, 1.1), 2.0 * SC, 1.0 * SC, rng, 0.25)
    for _ in range(int(240 * AREA)):                       # dark green blades, short tufts
        px, py = rng.uniform(0, GW), rng.uniform(0, GH)
        for _ in range(int(rng.integers(4, 10))):
            line(px + rng.normal(0, 1.4 * SC), py + rng.normal(0, 1.4 * SC), rng.uniform(0, 6.3), rng.uniform(6, 15) * SC, rr(rng, (44, 70, 40), .6, 1.15), 1)
    return np.asarray(img.filter(ImageFilter.GaussianBlur(0.45 * SC)), np.float32)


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
        d = 0.30 + 0.42 * sstep(0.05, 0.95, v)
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
        thin = np.array((74, 74, 112)) * (1 - s) + FOG * s
        dense = np.array((30, 30, 56)) * (1 - s) + FOG * s
        rows.append((np.round(thin), np.round(dense)))
    return rows


def main():
    if len(sys.argv) < 3 or sys.argv[1] not in ('field', 'forest', 'graveyard'):
        sys.exit(__doc__)
    kind, out_dir = sys.argv[1], sys.argv[2]
    prev = sys.argv[3] if len(sys.argv) > 3 else None
    os.makedirs(out_dir, exist_ok=True)
    rng = np.random.default_rng({'field': 2026, 'forest': 2027, 'graveyard': 2028}[kind])
    ground = {'field': make_field_ground, 'forest': make_forest_ground, 'graveyard': make_graveyard_ground}[kind](rng)
    levels = rip_levels(ground)
    pal, idx = quantize(levels)
    sky = make_sky(rng) if kind == 'field' else np.zeros((SKH, SKW), np.uint8)
    rows = sky_colours()
    path = os.path.join(out_dir, kind + '.sc')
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
    print(kind + '.sc', os.path.getsize(path) // 1024, 'KB')
    if prev:
        os.makedirs(prev, exist_ok=True)
        Image.fromarray(pal[idx[0][0]]).save(os.path.join(prev, kind + '_ground_tile.png'))
        if kind == 'field':
            pl = np.zeros((SKH, SKW, 3), np.uint8)
            for y in range(SKH):
                t = sky[y].astype(np.float32)[:, None] / (SKCOL - 1)
                pl[y] = np.clip(rows[y][0] * (1 - t) + rows[y][1] * t, 0, 255)
            Image.fromarray(pl).save(os.path.join(prev, 'sky.png'))


if __name__ == '__main__':
    main()
