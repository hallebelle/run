#!/usr/bin/env python3
"""Draws the original cemetery entrance and packs it as assets/gate.zs (same layout as fence.zs, taller canvas):
frames 0-9 iron railing panels (1.6 m between post centres, spiked bars, some bent or missing),
frames 10-11 stone gate pillars (about 2.2 m high, ball finial or cross, moss and cracks).
Usage: python3 tools/gate_gen.py OUT_DIR   (needs numpy, Pillow, scipy)"""
import math, os, random, struct, sys
import numpy as np
from PIL import Image, ImageDraw
from scipy.ndimage import gaussian_filter

W, H, LV, S = 256, 360, 4, 3          # 150 px per metre; drawn S times larger
BOT = H - 5
R = random.Random(41)
NR = np.random.default_rng(41)


def tint(c, f): return tuple(max(0, min(255, int(v * f))) for v in c)


def railing():
    im = Image.new('RGBA', (W * S, H * S), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    iron = tint((86, 88, 100), R.uniform(.85, 1.1))
    top_y = (BOT - R.uniform(122, 134)) * S
    # two posts (thicker bars with a ball on top)
    for x in (8 * S, (W - 8) * S):
        d.rectangle([x - 4.5 * S, top_y - 6 * S, x + 4.5 * S, BOT * S], fill=iron)
        d.rectangle([x + 2.5 * S, top_y - 6 * S, x + 4.5 * S, BOT * S], fill=tint(iron, 1.5))
        d.ellipse([x - 6 * S, top_y - 17 * S, x + 6 * S, top_y - 5 * S], fill=iron)
        d.ellipse([x + 1 * S, top_y - 15 * S, x + 4 * S, top_y - 11 * S], fill=tint(iron, 1.7))
    rails = [BOT * S - 24 * S, BOT * S - 92 * S]
    n = 16
    for i in range(1, n):
        x = (8 + (W - 16) * i / n) * S
        h = top_y + R.uniform(-2, 2) * S
        roll = R.random()
        if roll < .08:
            continue                                                   # bar missing
        lean = 0
        yt = h
        if roll < .2:                                                  # bent bar
            lean = R.uniform(-9, 9) * S; yt = h + R.uniform(8, 26) * S
        d.line([x, BOT * S, x + lean, yt], fill=iron, width=int(2.6 * S))
        d.line([x + 1.2 * S, BOT * S, x + lean + 1.2 * S, yt], fill=tint(iron, 1.6), width=max(1, S // 2))
        d.polygon([(x + lean - 3.2 * S, yt + 1), (x + lean + 3.2 * S, yt + 1), (x + lean, yt - 11 * S)], fill=iron)   # spear tip
        d.line([x + lean + 1 * S, yt, x + lean + 0.3 * S, yt - 9 * S], fill=tint(iron, 1.6), width=max(1, S // 2))
    for ry in rails:
        d.rectangle([8 * S, ry - 2.2 * S, (W - 8) * S, ry + 2.2 * S], fill=iron)
        d.line([8 * S, ry - 2 * S, (W - 8) * S, ry - 2 * S], fill=tint(iron, 1.6), width=max(1, S // 2))
    if R.random() < .5:                                                # a rusty patch of lighter, warmer colour
        for _ in range(4):
            x = R.uniform(30, W - 30) * S; y = R.uniform(top_y / S, BOT - 10) * S
            d.ellipse([x - 3 * S, y - 5 * S, x + 3 * S, y + 5 * S], fill=(104, 78, 60, 150))
    return im.resize((W, H), Image.LANCZOS)


def pillar(kind):
    w, h = 0.5 * 150, 2.15 * 150                                        # 75 x 322 px
    im = Image.new('RGBA', (W * S, H * S), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    cx, by = W * S / 2, BOT * S
    pw = w * S
    d.rectangle([cx - pw * 0.62, by - 36 * S, cx + pw * 0.62, by], fill=(255, 255, 255, 255))                      # plinth
    d.rectangle([cx - pw / 2, by - h * S + 40 * S, cx + pw / 2, by - 36 * S], fill=(255, 255, 255, 255))           # shaft
    d.rectangle([cx - pw * 0.62, by - h * S + 22 * S, cx + pw * 0.62, by - h * S + 40 * S], fill=(255, 255, 255, 255))   # cap
    d.rectangle([cx - pw * 0.5, by - h * S + 12 * S, cx + pw * 0.5, by - h * S + 22 * S], fill=(255, 255, 255, 255))
    if kind == 0:                                                      # ball finial
        d.ellipse([cx - 17 * S, by - h * S - 22 * S, cx + 17 * S, by - h * S + 14 * S], fill=(255, 255, 255, 255))
    else:                                                              # small cross finial
        d.rectangle([cx - 4 * S, by - h * S - 38 * S, cx + 4 * S, by - h * S + 12 * S], fill=(255, 255, 255, 255))
        d.rectangle([cx - 15 * S, by - h * S - 22 * S, cx + 15 * S, by - h * S - 14 * S], fill=(255, 255, 255, 255))
    mk = np.asarray(im.split()[3], np.float32) / 255.0
    hh, ww = mk.shape
    rng = NR
    def noise(sig):
        n = gaussian_filter(rng.standard_normal((hh, ww)).astype(np.float32), sig); return (n - n.mean()) / (n.std() + 1e-6)
    n1, n2 = noise(1.5 * S), noise(5 * S)
    rows = np.arange(hh, dtype=np.float32)[:, None]; cols = np.arange(ww, dtype=np.float32)[None, :]
    rel = (cols - (cx - pw / 2)) / pw                                    # 0 left .. 1 right across the shaft
    shade = 0.62 + 0.45 * np.clip(rel, 0, 1.2) ** 1.5                    # lit from the right
    block = (np.sin((by - rows) / S / 17.0 * math.pi * 2) > 0.96) * 0.16   # courses of masonry: thin dark joints
    streak = gaussian_filter(rng.standard_normal((hh, ww)).astype(np.float32), (18 * S, 1.0 * S)); streak = (streak - streak.mean()) / (streak.std() + 1e-6)
    base = (0.72 + 0.07 * n1 + 0.05 * n2 - 0.07 * np.clip(streak, 0, 3) - block)
    col = base[..., None] * np.array((126, 130, 142), np.float32) * shade[..., None]
    hgt = (by - rows) / S
    moss = np.clip(np.clip(1 - hgt / 70, 0, 1) * 1.3 + 0.45 * noise(2 * S) - 0.3, 0, 1)[..., None]
    col = col * (1 - moss) + np.array((54, 84, 40), np.float32) * moss * np.clip(shade, .7, 1.3)[..., None]
    col *= (1 - 0.5 * np.clip(1 - hgt / 5.0, 0, 1))[..., None]
    out = np.dstack([np.clip(col, 0, 255).astype(np.uint8), (mk * 255).astype(np.uint8)])
    im2 = Image.fromarray(out, 'RGBA')
    return im2.resize((W, H), Image.LANCZOS)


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
    frames = [railing() for _ in range(10)] + [pillar(0), pillar(1)]
    with open(os.path.join(out, 'gate.zs'), 'wb') as f:
        f.write(b'ZS01' + struct.pack('<7H', 12, W, H, LV, int(W / .15), int(H / .15), 33))
        for l in range(LV):
            for im in frames:
                f.write(pack565(im.resize((W >> l, H >> l), Image.BOX) if l else im))
    sheet = Image.new('RGBA', (W * 6, H * 2), (60, 60, 80, 255))
    for i, im in enumerate(frames):
        sheet.alpha_composite(im, ((i % 6) * W, (i // 6) * H))
    sheet.convert('RGB').save(os.path.join(out, 'gate_preview.png'))
    print('gate.zs', os.path.getsize(os.path.join(out, 'gate.zs')) // 1024, 'KB')


if __name__ == '__main__':
    main()
