#!/usr/bin/env python3
"""Draws 16 original weathered gravestones (arched, pointed, chamfered, shouldered and broken slabs, crosses, a ring cross,
an obelisk) and packs them as assets/stones.zs (same layout as corn.zs and fence.zs). Needs numpy, Pillow, scipy.
Each stone: moonlit right and top edge, dark left edge, pitted weathered face, rain streaks, moss at the foot and on top,
pale lichen, cracks, carved lettering, a dark contact band at the ground.
Canvas 160 x 208 px at 128 px per metre (1.25 m x 1.625 m), ground line 6 px above the bottom.
Usage: python3 tools/stone_gen.py OUT_DIR"""
import math, os, struct, sys
import numpy as np
from PIL import Image, ImageDraw
from scipy.ndimage import gaussian_filter, distance_transform_edt

W, H, LV, S, PPM = 160, 208, 4, 3, 128
BOT = H - 6
RNG = np.random.default_rng(31)


def noise(h, w, sig, rng):
    n = gaussian_filter(rng.standard_normal((h, w)).astype(np.float32), sig)
    return (n - n.mean()) / (n.std() + 1e-6)


def shape_mask(kind, rng):
    """Returns (mask L image at S times size, plinth top y, top y of the stone) for one stone type."""
    im = Image.new('L', (W * S, H * S), 0)
    d = ImageDraw.Draw(im)
    cx, by = W * S // 2, BOT * S
    u = S                                              # one canvas pixel
    plinth = 0
    if kind in ('arch', 'gothic', 'chamfer', 'shoulder', 'broken', 'tall', 'wide'):
        w = {'arch': rng.uniform(56, 74), 'gothic': rng.uniform(54, 68), 'chamfer': rng.uniform(60, 80), 'shoulder': rng.uniform(62, 78),
             'broken': rng.uniform(58, 76), 'tall': rng.uniform(44, 54), 'wide': rng.uniform(84, 104)}[kind] * u
        h = {'arch': rng.uniform(88, 124), 'gothic': rng.uniform(100, 134), 'chamfer': rng.uniform(80, 110), 'shoulder': rng.uniform(86, 116),
             'broken': rng.uniform(70, 110), 'tall': rng.uniform(130, 158), 'wide': rng.uniform(54, 70)}[kind] * u
        if rng.random() < 0.55 and kind != 'wide':
            plinth = rng.uniform(8, 13) * u
            pw = w * 1.22
            d.rectangle([cx - pw / 2, by - plinth, cx + pw / 2, by], fill=255)
        y0 = by - plinth
        if kind in ('arch', 'tall'):
            r = w / 2
            d.rectangle([cx - w / 2, y0 - h + r, cx + w / 2, y0], fill=255)
            d.pieslice([cx - r, y0 - h, cx + r, y0 - h + 2 * r], 180, 360, fill=255)
        elif kind == 'gothic':
            top = y0 - h
            pts = [(cx - w / 2, y0), (cx - w / 2, top + h * 0.42)]
            for i in range(1, 13):
                t = i / 12
                pts.append((cx - w / 2 + (w / 2) * t, top + h * 0.42 - (h * 0.42) * (1 - (1 - t) ** 2.0)))
            for i in range(1, 13):
                t = i / 12
                pts.append((cx + (w / 2) * t, top + (h * 0.42) * (t ** 2.0)))
            pts += [(cx + w / 2, y0)]
            d.polygon(pts, fill=255)
        elif kind == 'chamfer':
            c = w * rng.uniform(0.18, 0.3)
            d.polygon([(cx - w / 2, y0), (cx - w / 2, y0 - h + c), (cx - w / 2 + c, y0 - h), (cx + w / 2 - c, y0 - h), (cx + w / 2, y0 - h + c), (cx + w / 2, y0)], fill=255)
        elif kind == 'shoulder':
            sh = h * rng.uniform(0.12, 0.2); nw = w * rng.uniform(0.5, 0.64)
            d.polygon([(cx - w / 2, y0), (cx - w / 2, y0 - h + sh * 1.8), (cx - nw / 2, y0 - h + sh), (cx - nw / 2, y0 - h + sh * 0.35),
                       (cx - nw / 4, y0 - h), (cx + nw / 4, y0 - h), (cx + nw / 2, y0 - h + sh * 0.35), (cx + nw / 2, y0 - h + sh),
                       (cx + w / 2, y0 - h + sh * 1.8), (cx + w / 2, y0)], fill=255)
        elif kind == 'broken':
            pts = [(cx - w / 2, y0), (cx - w / 2, y0 - h * rng.uniform(0.7, 0.95))]
            n = 6
            hh = [rng.uniform(0.55, 1.0) for _ in range(n)]
            for i in range(n):
                pts.append((cx - w / 2 + w * (i + 0.5) / n, y0 - h * hh[i]))
            pts += [(cx + w / 2, y0 - h * rng.uniform(0.35, 0.7)), (cx + w / 2, y0)]
            d.polygon(pts, fill=255)
        elif kind == 'wide':
            d.rectangle([cx - w / 2, y0 - h, cx + w / 2, y0], fill=255)
            d.pieslice([cx - w / 2, y0 - h - h * 0.35, cx + w / 2, y0 - h + h * 0.35], 180, 360, fill=255)
        top = by - plinth - h
    elif kind in ('cross', 'ring'):
        bw, bh = rng.uniform(46, 60) * u, rng.uniform(16, 24) * u
        d.rectangle([cx - bw / 2, by - bh, cx + bw / 2, by], fill=255)               # base block
        d.rectangle([cx - bw * 0.36, by - bh - 8 * u, cx + bw * 0.36, by - bh], fill=255)
        ch = rng.uniform(96, 124) * u; sw = rng.uniform(11, 15) * u
        ay = by - bh - 8 * u - ch * rng.uniform(0.62, 0.74); aw = rng.uniform(34, 44) * u
        d.rectangle([cx - sw / 2, by - bh - 8 * u - ch, cx + sw / 2, by - bh - 8 * u], fill=255)     # shaft
        d.rectangle([cx - aw, ay - sw / 2, cx + aw, ay + sw / 2], fill=255)                         # arms
        if kind == 'ring':
            rr = aw * 0.78
            d.ellipse([cx - rr, ay - rr, cx + rr, ay + rr], outline=255, width=int(sw * 0.55))
        top = by - bh - 8 * u - ch
    else:                                              # obelisk
        bw, bh = rng.uniform(50, 62) * u, rng.uniform(14, 20) * u
        d.rectangle([cx - bw / 2, by - bh, cx + bw / 2, by], fill=255)
        w0, w1, hh = bw * 0.7, bw * 0.38, rng.uniform(100, 124) * u
        y0 = by - bh
        d.polygon([(cx - w0 / 2, y0), (cx - w1 / 2, y0 - hh), (cx, y0 - hh - 16 * u), (cx + w1 / 2, y0 - hh), (cx + w0 / 2, y0)], fill=255)
        top = y0 - hh - 16 * u
    return im, plinth, top


def carve(img, mask, kind, top, rng):
    """Darkens carved lettering, an arch and a small cross on the face; returns an engraving mask (1 = carved)."""
    eng = Image.new('L', (W * S, H * S), 0)
    d = ImageDraw.Draw(eng)
    cx = W * S // 2
    if kind in ('arch', 'gothic', 'chamfer', 'shoulder', 'tall', 'wide'):
        y = top + rng.uniform(22, 36) * S
        if rng.random() < 0.7:                          # small cross above the text
            c = rng.uniform(4, 6) * S
            d.line([cx, y - c * 1.5, cx, y + c * 1.5], fill=255, width=S)
            d.line([cx - c, y - c * 0.4, cx + c, y - c * 0.4], fill=255, width=S)
            y += 16 * S
        for i in range(int(rng.integers(3, 6))):
            ln = rng.uniform(16, 30) * S * (1.0 - 0.12 * i)
            x = cx - ln / 2
            while x < cx + ln / 2:                      # broken line of "letters"
                seg = rng.uniform(1.5, 4) * S
                d.line([x, y, min(x + seg, cx + ln / 2), y], fill=255, width=max(1, int(1.6 * S)))
                x += seg + rng.uniform(1, 2.4) * S
            y += 8 * S
    elif kind in ('cross', 'ring'):
        pass
    return np.asarray(eng, np.float32) / 255.0


def stone(idx):
    kinds = ['arch', 'gothic', 'chamfer', 'shoulder', 'broken', 'tall', 'wide', 'cross', 'ring', 'obelisk',
             'arch', 'gothic', 'broken', 'cross', 'shoulder', 'tall']
    kind = kinds[idx]
    rng = np.random.default_rng(1000 + idx * 17)
    m, plinth, top = shape_mask(kind, rng)
    mk = np.asarray(m, np.float32) / 255.0
    hh, ww = mk.shape
    inside = distance_transform_edt(mk > 0.5).astype(np.float32)
    # lit edges: right and top are bright, left is dark (moon right of centre, a little above)
    k = 3 * S
    right = (mk > .5) & ~(np.roll(mk, -k, 1) > .5)
    left = (mk > .5) & ~(np.roll(mk, k, 1) > .5)
    upper = (mk > .5) & ~(np.roll(mk, k, 0) > .5)
    n1 = noise(hh, ww, 1.4 * S, rng); n2 = noise(hh, ww, 4 * S, rng)
    pits = noise(hh, ww, 0.7 * S, rng)
    streak = gaussian_filter(rng.standard_normal((hh, ww)).astype(np.float32), (14 * S, 0.9 * S))
    streak = (streak - streak.mean()) / (streak.std() + 1e-6)
    base = 0.74 + 0.07 * n1 + 0.05 * n2 + 0.035 * pits - 0.07 * np.clip(streak, 0, 3)
    base = base * (0.82 + 0.18 * np.clip((np.arange(hh)[:, None] - top * 1.0) / max(1, (BOT * S - top)), 0, 1))   # darker toward the top? no: slightly lighter down
    base = base[..., None] * np.array((118, 124, 138), np.float32)
    shade = np.ones((hh, ww), np.float32)
    shade += 0.75 * (right & (inside < 3.2 * S)) + 0.45 * (upper & (inside < 3.0 * S)) - 0.45 * (left & (inside < 3.2 * S))
    shade -= 0.25 * np.clip(1 - inside / (9 * S), 0, 1) * (~right)          # edge falloff: faces turn away
    col = base * shade[..., None]
    # moss: foot, top edge, and the dark left side
    yy = np.arange(hh, dtype=np.float32)[:, None]
    hgt = (BOT * S - yy) / S                                                  # px above the ground
    mn = noise(hh, ww, 2.2 * S, rng) + 0.6 * noise(hh, ww, 0.9 * S, rng)
    foot = np.clip(1 - hgt / rng.uniform(26, 44), 0, 1) ** 0.8
    moss = np.clip(foot * 1.2 + 0.5 * mn - 0.25, 0, 1)
    moss += (upper & (inside < 6 * S)) * np.clip(mn + 0.3, 0, 1) * 0.5
    moss = np.clip(moss * (mk > .5), 0, 1)[..., None]
    mcol = np.array((56, 88, 40), np.float32) * (0.75 + 0.35 * np.clip(noise(hh, ww, 1.0 * S, rng) * 0.5 + 0.5, 0, 1))[..., None]
    col = col * (1 - moss) + mcol * moss * np.clip(shade, 0.7, 1.4)[..., None]
    # pale lichen patches
    li = np.clip(noise(hh, ww, 3.0 * S, rng) - 1.1, 0, 1) * 1.6
    col = col * (1 - li[..., None] * 0.3) + np.array((140, 148, 134), np.float32) * (li[..., None] * 0.3) * 0.8
    # cracks
    crack = Image.new('L', (ww, hh), 0)
    cd = ImageDraw.Draw(crack)
    for _ in range(int(rng.integers(1, 4))):
        x = rng.uniform(W * S * 0.35, W * S * 0.65); y = rng.uniform(top, BOT * S - 12 * S); a = rng.uniform(1.0, 2.2)
        for _ in range(int(rng.integers(6, 16))):
            a += rng.uniform(-0.7, 0.7); ln = rng.uniform(2, 5) * S
            x2, y2 = x + ln * math.cos(a), y + ln * math.sin(a)
            cd.line([x, y, x2, y2], fill=255, width=max(1, S // 2 + 1)); x, y = x2, y2
    cr = gaussian_filter(np.asarray(crack, np.float32) / 255.0, 0.5 * S)
    col *= (1 - 0.6 * np.clip(cr * 2, 0, 1))[..., None]
    # engraving: dark with a bright lower lip
    eng = carve(m, mk, kind, top, rng)
    eng_b = gaussian_filter(eng, 0.4 * S)
    col *= (1 - 0.62 * eng_b)[..., None]
    lip = np.roll(eng_b, int(S * 0.9), 0) * (1 - eng_b)
    col += 28 * lip[..., None] * (mk[..., None] > .5)
    # contact band at the ground
    col *= (1 - 0.55 * np.clip(1 - hgt / 5.0, 0, 1))[..., None]
    a = (mk * 255).astype(np.uint8)
    rgba = np.dstack([np.clip(col, 0, 255).astype(np.uint8), a])
    im = Image.fromarray(rgba, 'RGBA')
    # grass blades at the foot (drawn on top, they may cross the stone edge)
    gd = ImageDraw.Draw(im)
    for _ in range(int(rng.integers(14, 26))):
        gx = W * S / 2 + rng.normal(0, 30 * S) if kind != 'wide' else W * S / 2 + rng.normal(0, 40 * S)
        gh = rng.uniform(5, 13) * S; ang = rng.uniform(-0.5, 0.5)
        c = tuple(int(v * rng.uniform(0.7, 1.15)) for v in (44, 72, 38)) + (255,)
        gd.line([gx, BOT * S + 2 * S, gx + gh * math.sin(ang), BOT * S + 2 * S - gh], fill=c, width=max(1, S // 2 + 1))
    tilt = rng.uniform(-6.5, 6.5) * (1.0 if kind not in ('cross', 'ring', 'obelisk') else 0.5)
    if idx in (3, 6, 12):
        tilt = rng.choice([-1, 1]) * rng.uniform(6, 9)
    im = im.rotate(tilt, center=(W * S / 2, BOT * S), resample=Image.BICUBIC)
    return im.resize((W, H), Image.LANCZOS)


def pack565(im):
    out = bytearray()
    for r, g, b, a in (im.get_flattened_data() if hasattr(im, 'get_flattened_data') else im.getdata()):
        if a < 128:
            v = 0xF81F
        else:
            v = (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3)
            if v == 0xF81F:
                v ^= 1
        out += struct.pack('<H', v)
    return out


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    frames = [stone(i) for i in range(16)]
    with open(os.path.join(out, 'stones.zs'), 'wb') as f:
        # canvas 1.25 m x 1.625 m, bottom edge 0.047 m below the ground line
        f.write(b'ZS01' + struct.pack('<7H', 16, W, H, LV, int(W * 1000 / PPM), int(H * 1000 / PPM), int((H - BOT) * 1000 / PPM)))
        for l in range(LV):
            for im in frames:
                f.write(pack565(im.resize((W >> l, H >> l), Image.BOX) if l else im))
    sheet = Image.new('RGBA', (W * 8, H * 2), (46, 48, 70, 255))
    for i, im in enumerate(frames):
        sheet.alpha_composite(im, ((i % 8) * W, (i // 8) * H))
    sheet.convert('RGB').save(os.path.join(out, 'stones_preview.png'))
    print('stones.zs', os.path.getsize(os.path.join(out, 'stones.zs')) // 1024, 'KB')


if __name__ == '__main__':
    main()
