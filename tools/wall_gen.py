#!/usr/bin/env python3
"""Draws the corn wall textures (original, procedural) and writes assets/wall.cw.
Usage: python3 tools/wall_gen.py OUT_DIR
Layout: 'CW01', 32 x RGB palette (index 0 = see-through), then for 2 variants, 3 mips: (1024>>l) columns x (200>>l) bytes, column major."""
import math, os, random, sys
import numpy as np
from PIL import Image, ImageDraw

W, H, S = 1024, 200, 2          # 64 texels per metre: 16 m long, 3.1 m high
R = random.Random(5)

def shade(y, f):
    k = (.22 + .78 * max(0, min(1, 1 - y / (H * S))) ** .8) * f     # moonlit tops, dark roots
    return (int(150 * k), int(132 * k), int(100 * k * 1.06), 255)

def variant(n_stalk, fill):
    im = Image.new('RGBA', (W*S, H*S), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    def both(fn):                                   # draw wrapped so the tile repeats
        for o in (-W*S, 0, W*S): fn(o)
    for _ in range(fill):                           # dim leaves behind, closing the lower part
        x, y, f = R.uniform(0, W*S), R.uniform(H*S*.45, H*S), R.uniform(.25, .5)
        dx, dy = R.uniform(-60, 60), R.uniform(-30, 70)
        both(lambda o: d.line([x+o, y, x+o+dx, y+dy], fill=shade(y, f), width=R.randint(10, 18)))
    for i in range(n_stalk):
        x = (i + R.random()) * W*S / n_stalk
        top, f, lean = R.uniform(14, 90)*S, R.uniform(.6, 1.15), R.uniform(-30, 30)
        both(lambda o: d.line([x+o, H*S, x+o+lean, top], fill=shade(H*S*.55, f), width=4*S))
        for j in range(11):
            t = R.random(); y = H*S + (top - H*S) * t; side = R.choice((-1, 1))
            ln, up, droop = R.uniform(30, 75)*S, R.uniform(.4, 1), R.uniform(.8, 1.5)
            w, lf = R.uniform(2.5, 5.5)*S, f * R.uniform(.7, 1.2)
            a, b = [], []
            for k in range(9):
                u = k / 8
                px, py = x + lean*t + side*ln*u*.8, y - ln*(up*u - droop*u*u)
                ww = w * math.sin(math.pi * min(.93, u*.85 + .12))
                a.append((px, py-ww)); b.append((px, py+ww))
            both(lambda o: d.polygon([(p+o, q) for p, q in a + b[::-1]], fill=shade(y, lf)))
        for _ in range(6):
            ex, ey = R.uniform(-14, 14)*S, R.uniform(6, 16)*S
            both(lambda o: d.line([x+lean+o, top, x+lean+o+ex, top-ey], fill=shade(top, f), width=S))
    return np.asarray(im.resize((W, H), Image.BOX), np.float32)

imgs = [variant(75, 1500), variant(60, 900)]
px = np.concatenate([i[i[..., 3] > 127][:, :3] for i in imgs]).astype(np.uint8)
q = Image.fromarray(px[::7].reshape(-1, 1, 3)).quantize(31, Image.Quantize.MEDIANCUT)
pal = np.zeros((32, 3), np.uint8); pal[1:] = np.array(q.getpalette()[:93], np.uint8).reshape(31, 3)
out = bytearray(b'CW01' + pal.tobytes())
for im in imgs:
    for l in range(3):
        s = 1 << l
        b = im.reshape(H//s, s, W//s, s, 4)
        a = (b[..., 3] / 255).sum((1, 3))
        c = (b[..., :3] * (b[..., 3:] / 255)).sum((1, 3)) / np.maximum(a, 1e-3)[..., None]
        idx = ((c[..., None, :] - pal[1:].astype(np.float32)) ** 2).sum(-1).argmin(-1) + 1
        idx[a < s*s*.45] = 0
        out += idx.T.astype(np.uint8).tobytes()
os.makedirs(sys.argv[1], exist_ok=True)
open(os.path.join(sys.argv[1], 'wall.cw'), 'wb').write(out)
