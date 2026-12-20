#!/usr/bin/env python3
"""Draws the corn wall textures (original, procedural) and writes assets/wall.cw.   (0.39: four layered planes)
Usage: python3 tools/wall_gen.py OUT_DIR
Layout: 'CW02', 32 x RGB palette (index 0 = see-through), then for 4 variants, 3 mips: (1024>>l) columns x (200>>l) bytes, column major.
Variants 0 and 1 are the two OUTER faces of a wall: separate plants with ears, tassels, yellowed and dead ones, gaps between
them. Variants 2 and 3 are the darker INNER planes: lower, denser, mostly leaves. The game stacks all four 0.43 m apart,
so the stalks parallax against each other as you run past instead of sliding by like one picture."""
import math, os, random, sys
import numpy as np
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import corn_art as ca

W, H, S = 1024, 200, 2          # 64 texels per metre: 16 m long, 3.1 m high
K = 64 / 150.0                  # corn_art works at 150 px per metre

def vgrad(im, lo):
    """Roots are dark, tops catch the moon."""
    a = np.asarray(im, np.float32)
    y = np.linspace(0, 1, a.shape[0])[:, None]
    k = lo + (1 - lo) * (1 - y) ** .8
    a[..., :3] *= k[..., None]
    return Image.fromarray(a.astype(np.uint8), 'RGBA')

def variant(seed, front):
    R = random.Random(seed)
    im = Image.new('RGBA', (W * S, H * S), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    def wrapped(x, fn, margin):
        for o in (-W * S, 0, W * S):
            if -margin < x + o < W * S + margin: fn(o)
    # dim leaf mass low down: closes the lower part of the inner planes, only a sparse screen on the outer ones
    for _ in range(260 if front else 1500):
        x, y, f = R.uniform(0, W * S), R.uniform(H * S * (.62 if front else .40), H * S), R.uniform(.22, .42)
        dx, dy = R.uniform(-60, 60), R.uniform(-30, 70)
        c = ca.mul(R.choice(ca.GREEN), f)
        rx, ry = R.uniform(12, 26), R.uniform(4, 9)
        wrapped(x, lambda o: d.ellipse([x + o - rx, y - ry, x + o + rx, y + ry], fill=c), 120)
    n = 44 if front else 64
    plants = []
    for i in range(n):
        if front and R.random() < .12: continue                       # a gap between plants
        x = (i + R.uniform(-.3, .7)) * W * S / n
        ds = R.uniform(.82, 1.18)
        if front: top_m = R.uniform(1.9, 3.0) if R.random() > .12 else R.uniform(1.3, 1.9)
        else: top_m = R.uniform(1.5, 2.5)
        r = R.random()
        kind = 'green' if r < .84 else 'dry' if r < .92 else 'dead' if r < .96 else 'broken'
        if not front and kind == 'broken': kind = 'green'
        plants.append((ds, x, top_m, kind, R.randrange(1 << 30)))
    for ds, x, top_m, kind, sd in sorted(plants):                      # small (far) first, big (near) last
        hpx = top_m * 64 * S
        sc = K * ds
        bright = (.50 + .50 * ds) if front else (.28 + .20 * ds)
        def go(o, ds=ds, x=x, hpx=hpx, sc=sc, kind=kind, sd=sd, bright=bright):
            ca.plant(d, S, x + o, H * S + 4 * S, hpx, sc, random.Random(sd), kind, bright,
                     ears=front, tassels=front or sd % 3 == 0, nleaf=9 if front else 7)
        wrapped(x, go, 140)
    im = vgrad(im, .50 if front else .70)
    return np.asarray(im.resize((W, H), Image.BOX), np.float32)

imgs = [variant(11, True), variant(12, True), variant(21, False), variant(22, False)]
px = np.concatenate([i[i[..., 3] > 127][:, :3] for i in imgs]).astype(np.uint8)
q = Image.fromarray(px[::7].reshape(-1, 1, 3)).quantize(31, Image.Quantize.MEDIANCUT)
pal = np.zeros((32, 3), np.uint8); pal[1:] = np.array(q.getpalette()[:93], np.uint8).reshape(31, 3)
out = bytearray(b'CW02' + pal.tobytes())
for im in imgs:
    for l in range(3):
        s = 1 << l
        b = im.reshape(H // s, s, W // s, s, 4)
        a = (b[..., 3] / 255).sum((1, 3))
        c = (b[..., :3] * (b[..., 3:] / 255)).sum((1, 3)) / np.maximum(a, 1e-3)[..., None]
        idx = ((c[..., None, :] - pal[1:].astype(np.float32)) ** 2).sum(-1).argmin(-1) + 1
        idx[a < s * s * .45] = 0
        out += idx.T.astype(np.uint8).tobytes()
os.makedirs(sys.argv[1], exist_ok=True)
open(os.path.join(sys.argv[1], 'wall.cw'), 'wb').write(out)
# preview: the four planes one above the other on a sky colour
prev = Image.new('RGB', (W, H * 4), (40, 50, 80))
for i, im in enumerate(imgs):
    t = Image.fromarray(im.astype(np.uint8), 'RGBA'); prev.paste(t, (0, i * H), t)
prev.save(os.path.join(sys.argv[1], 'wall_preview.png'))
