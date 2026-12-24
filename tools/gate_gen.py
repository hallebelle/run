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


def stone(mk, tone=1.0, mossy=1.0):
    """Weathered, mossy stone inside the mask (drawn at S times size)."""
    m = np.asarray(mk, np.float32) / 255.0
    hh, ww = m.shape
    def noise(sig):
        n = gaussian_filter(NR.standard_normal((hh, ww)).astype(np.float32), sig); return (n - n.mean()) / (n.std() + 1e-6)
    col = (0.8 + 0.09 * noise(S) + 0.11 * noise(5 * S))[..., None] * np.array((122, 126, 124), np.float32) * tone
    moss = np.clip(noise(4 * S) * 0.7 + 0.5 * noise(S) - 0.35, 0, 1)[..., None] * mossy
    col = col * (1 - moss) + np.array((60, 82, 42), np.float32) * moss
    edge = np.clip((m - gaussian_filter(m, 2 * S)) * 2.2, 0, 1)[..., None]          # worn light edges
    col = col * (1 + 0.5 * edge)
    return Image.fromarray(np.dstack([np.clip(col, 0, 255), m * 255]).astype(np.uint8), 'RGBA')


def blank(): return Image.new('RGBA', (W * S, H * S), (0, 0, 0, 0))


def put(im, pts, tone=1.0, mossy=1.0):
    mk = Image.new('L', im.size, 0); ImageDraw.Draw(mk).polygon([(x * S, y * S) for x, y in pts], fill=255)
    im.alpha_composite(stone(mk, tone, mossy))


def box(im, x0, y0, x1, y1, tone=1.0): put(im, [(x0, y0), (x1, y0), (x1, y1), (x0, y1)], tone)


def down(im): return im.resize((W, H), Image.LANCZOS)


def railing():
    """Stone kerb, square iron pickets, two rails, tall fleur finials between short spikes."""
    im = blank(); d = ImageDraw.Draw(im)
    iron = tint((62, 66, 68), R.uniform(.9, 1.15)); hi = tint(iron, 1.8)
    def bar(a, c, w):
        d.line([a[0] * S, a[1] * S, c[0] * S, c[1] * S], fill=iron, width=int(w * S))
        d.line([(a[0] + w * .3) * S, a[1] * S, (c[0] + w * .3) * S, c[1] * S], fill=hi, width=S)
    def poly(p): d.polygon([(x * S, y * S) for x, y in p], fill=iron, outline=hi)
    base = BOT - 46
    for i in range(10):
        x = 14 + i * 25.3; tall = i % 2 == 0
        top = base - (132 if tall else 108) + R.uniform(-4, 4)
        bar((x, base), (x, top), 6)
        if tall:                                                       # collar, side scrolls and a leaf point
            for sd in (-1, 1):
                d.arc([(x + sd * 8 - 7) * S, (top - 4) * S, (x + sd * 8 + 7) * S, (top + 18) * S], 0, 360, fill=iron, width=3 * S)
            poly([(x - 8, top), (x + 8, top), (x + 8, top - 5), (x - 8, top - 5)])
            poly([(x, top - 34), (x + 7, top - 19), (x, top - 4), (x - 7, top - 19)])
        else:
            poly([(x - 6, top), (x, top - 20), (x + 6, top)])
    for y in (base - 96, base - 12): bar((0, y), (W, y), 8)
    box(im, 0, base, W, BOT, 0.8); box(im, 0, base, W, base + 7, 1.05)
    return down(im)


def pillar(kind):
    """Square stone post on a wider foot, with a moulded cap and pyramid top."""
    im = blank(); c = W / 2
    top = BOT - 262 - kind * 4
    box(im, c - 46, BOT - 66, c + 46, BOT, 0.85)
    box(im, c - 36, top, c + 36, BOT - 66)
    box(im, c + 18, top, c + 36, BOT - 66, 1.18)
    box(im, c - 44, top - 14, c + 44, top, 1.1)
    box(im, c - 48, top - 28, c + 48, top - 14, 0.95)
    put(im, [(c - 44, top - 28), (c, top - 66), (c, top - 28)], 0.85)
    put(im, [(c, top - 28), (c, top - 66), (c + 44, top - 28)], 1.2)
    return down(im)


def casket():
    """Stone casket seen from its foot end, head end raised on rubble, leaning a little. Frames: inside, front wall."""
    back, front = blank(), blank()
    B = BOT
    for x, w, h in ((52, 40, 62), (170, 44, 74), (110, 50, 48)):      # rubble holding the head end up
        put(back, [(x, B), (x + 6, B - h), (x + w, B - h + 8), (x + w + 8, B)], 0.6)
    put(back, [(34, B - 90), (66, B - 196), (190, B - 204), (226, B - 82)], 1.05)        # rim
    put(back, [(54, B - 92), (80, B - 183), (177, B - 190), (205, B - 86)], 0.28, 0.3)   # hollow
    put(front, [(34, B - 90), (226, B - 82), (228, B - 68), (32, B - 77)], 1.2)          # front lip
    put(front, [(40, B - 77), (220, B - 68), (210, B - 14), (52, B - 26)], 0.85)         # foot end wall
    put(front, [(92, B - 62), (166, B - 57), (163, B - 33), (95, B - 38)], 0.6, 0.4)     # carved panel
    return [down(back), down(front)]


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
    frames = [railing() for _ in range(10)] + [pillar(0), pillar(1)] + casket()
    with open(os.path.join(out, 'gate.zs'), 'wb') as f:
        f.write(b'ZS01' + struct.pack('<7H', len(frames), W, H, LV, int(W / .15), int(H / .15), 33))
        for l in range(LV):
            for im in frames:
                f.write(pack565(im.resize((W >> l, H >> l), Image.BOX) if l else im))
    sheet = Image.new('RGBA', (W * 6, H * 3), (60, 60, 80, 255))
    for i, im in enumerate(frames):
        sheet.alpha_composite(im, ((i % 6) * W, (i // 6) * H))
    sheet.convert('RGB').save(os.path.join(out, 'gate_preview.png'))
    print('gate.zs', os.path.getsize(os.path.join(out, 'gate.zs')) // 1024, 'KB')


if __name__ == '__main__':
    main()
