#!/usr/bin/env python3
"""Open field sprites -> assets/grass.zs. Frames 0-5 dry grass, 6-7 hay bales, 8-9 fence posts,
10-15 wild grass tussocks and 16-19 low tufts for the open field (1.20)."""
import os, random, struct, sys, math
from PIL import Image, ImageDraw
W, H, S, PPM, LV = 192, 134, 3, 96, 4
R = random.Random(31)
base = (H - 4) * S

def c(rgb, k): return tuple(int(v * k) for v in rgb) + (255,)

def grass(d, dense):
    for _ in range(dense):
        x = R.gauss(W / 2, W / 6) * S
        h = R.uniform(.18, .62) * PPM * S * max(.4, 1 - abs(x / S - W / 2) / W * 1.3)
        lean = R.uniform(-.45, .45) * h
        k = R.uniform(.45, 1.0)
        b = base - R.uniform(0, .07) * PPM * S
        pts = [(x, b), (x + lean * .3, b - h * .6), (x + lean, b - h)]
        d.line(pts[:2], fill=c((82, 74, 60), k), width=2 * S)
        d.line(pts[1:], fill=c((128, 118, 92), k), width=S)
        if R.random() < .08:
            d.ellipse([pts[2][0] - S, pts[2][1] - 3 * S, pts[2][0] + S, pts[2][1] + 3 * S], fill=c((140, 128, 100), k))

def bale(d):
    cx, r = W / 2 * S, .66 * PPM * S
    cy = base - r * .94
    d.rounded_rectangle([cx - r * .9, cy - r, cx + r * 1.35, cy + r * .94], radius=r * .5, fill=c((52, 46, 38), 1))
    d.ellipse([cx - r * 1.15, cy - r, cx + r * .75, cy + r * .95], fill=c((76, 66, 50), 1))
    for i in range(700):
        a, q = R.uniform(0, 6.283), r * math.sqrt(R.random()) * .93
        x, y = cx - r * .2 + math.cos(a) * q, cy + math.sin(a) * q
        k = .65 + .6 * max(0, math.cos(a + .8)) * q / r
        d.line([x, y, x - math.sin(a) * 7 * S, y + math.cos(a) * 7 * S], fill=c((96, 86, 66), k), width=S)
    d.arc([cx - r * 1.15, cy - r, cx + r * .75, cy + r * .95], 250, 20, fill=(150, 156, 172, 255), width=2 * S)
    grass(d, 45)

def post(d):
    x, top, lean = W / 2 * S, base - R.uniform(1.0, 1.25) * PPM * S, R.uniform(-9, 9) * S
    d.line([x, base, x + lean, top], fill=c((58, 50, 42), 1), width=9 * S)
    d.line([x + 4 * S, base, x + lean + 4 * S, top], fill=c((124, 128, 142), 1), width=S)
    grass(d, 40)

frames = []
for i in range(10):
    im = Image.new('RGBA', (W * S, H * S), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    if i < 6: grass(d, 110 + i * 12)
    elif i < 8: bale(d)
    else: post(d)
    frames.append(im.resize((W, H), Image.LANCZOS))

# 1.20: wild grass. Its own random stream, so frames 0-9 stay as they were.
W_ = random.Random(120)
STRAW, PALE, OLIVE, RUST = (158, 138, 90), (172, 166, 132), (104, 112, 68), (126, 92, 58)

def blade(d, x, y, h, lean, droop, col, k, w):
    """A tapered, curved blade: up from (x, y), bending over toward lean; dark at the root, light at the tip."""
    cx, cy = x + lean * .15, y - h * .85
    ex, ey = x + lean, y - h * (1 - droop)
    N, p = 7, (x, y)
    for i in range(1, N + 1):
        t = i / N
        q = ((1 - t) ** 2 * x + 2 * t * (1 - t) * cx + t * t * ex, (1 - t) ** 2 * y + 2 * t * (1 - t) * cy + t * t * ey)
        d.line([p, q], fill=c(col, k * (.42 + .72 * t)), width=max(S * 2 // 3, int(w * S * (1 - .75 * t) + .5)))
        p = q
    return p

def wild(d, n, tall, spread, mix, heads):
    """1.22: a low, wide mat of hair-thin blades, a few longer ones, and thin foxtail stalks above it."""
    blades = []
    for _ in range(int(n * 1.3)):
        off = W_.gauss(0, spread)
        x = (W / 2 + off) * S
        h = tall * 1.18 * S * W_.uniform(.35, 1.0) * max(.6, 1 - abs(off) / (spread * 4))
        if W_.random() < .06: h *= W_.uniform(1.25, 1.6)             # stray longer blades: ragged outline
        lean = (off / spread * .18 + W_.gauss(0, .34)) * h
        lean = max(-x + 3 * S, min(W * S - 3 * S - x, lean))
        droop = W_.uniform(0, .12) + max(0, abs(lean) / h - .3) * .6
        col = W_.choices((STRAW, PALE, OLIVE, RUST), mix)[0]
        blades.append((W_.uniform(.62, 1.08), x, base - W_.uniform(0, 3) * S, h, lean, droop, col, W_.uniform(1.0, 1.6)))
    for k, x, y, h, lean, droop, col, w in sorted(blades):          # dim blades first: the clump gets depth
        blade(d, x, y, h, lean, droop, col, k, w)
    for _ in range(heads):                                          # foxtails: a thin stem, a long narrow tilted head
        x = (W / 2 + W_.gauss(0, spread * .5)) * S
        h = W_.uniform(58, 84) * S
        side = W_.gauss(0, .22)
        ex, ey = blade(d, x, base, h, side * h, W_.uniform(0, .04), STRAW, W_.uniform(.8, 1.0), 1.1)
        hl, tip = W_.uniform(9, 14) * S, side * .9 + W_.uniform(-.15, .15)
        d.line([ex, ey, ex + tip * hl, ey - hl], fill=c(PALE, W_.uniform(.82, 1.0)), width=int(3.4 * S))

#        blades, height (px, 96 = 1 m), spread, straw/pale/olive/rust, foxtails
for n, tall, spread, mix, heads in ((170, 34, 24, (5, 3, 3, 0), 5), (180, 30, 27, (3, 2, 5, 0), 0),
                                    (150, 40, 21, (5, 4, 2, 0), 7), (160, 32, 26, (4, 2, 4, 1), 0),
                                    (190, 27, 29, (4, 3, 3, 0), 1), (150, 37, 23, (4, 3, 3, 0), 2),
                                    (110, 17, 27, (3, 2, 5, 1), 0), (100, 21, 23, (5, 3, 2, 1), 0),
                                    (130, 14, 30, (3, 2, 5, 1), 0), (100, 19, 26, (4, 3, 3, 1), 0)):
    im = Image.new('RGBA', (W * S, H * S), (0, 0, 0, 0))
    wild(ImageDraw.Draw(im), n, tall, spread, mix, heads)
    frames.append(im.resize((W, H), Image.LANCZOS))

def pack(im, cut=110):
    out = bytearray()
    for r, g, b, a in im.getdata():
        v = 0xF81F
        if a >= cut:
            v = (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3)
            if v == 0xF81F: v ^= 1
        out += struct.pack('<H', v)
    return out

with open(os.path.join(sys.argv[1], 'grass.zs'), 'wb') as f:
    f.write(b'ZS01' + struct.pack('<7H', len(frames), W, H, LV, W * 1000 // PPM, H * 1000 // PPM, 1000 * 4 // PPM))
    for l in range(LV):
        for n, im in enumerate(frames):
            # wild grass keeps thinner coverage in the small levels, or far blades would vanish
            f.write(pack(im.resize((W >> l, H >> l), Image.BOX) if l else im, (60 if l else 80) if n >= 10 else 110))
