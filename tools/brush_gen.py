#!/usr/bin/env python3
"""Draws forest undergrowth and packs it as assets/brush.zs (ZS01, like fence.zs).
Frames: 0-5 dead shrubs, 6-9 ferns, 10-11 fallen logs. Usage: python3 tools/brush_gen.py OUT_DIR"""
import math, os, random, struct, sys
from PIL import Image, ImageDraw

W, H, LV, S = 256, 184, 4, 3          # 150 px per metre
BOT = H - 5
R = random.Random(41)

def tint(c, f): return tuple(max(0, min(255, int(v * f))) for v in c)

def twig(d, x, y, a, ln, w, col, depth):
    x1, y1 = x + math.cos(a) * ln, y - math.sin(a) * ln
    d.line([x*S, y*S, x1*S, y1*S], fill=tint(col, R.uniform(.8, 1.2)), width=max(S, int(w*S)))
    if depth:
        for _ in range(R.randint(2, 3)):
            twig(d, x1, y1, a + R.uniform(-.9, .9), ln * R.uniform(.55, .8), w * .6, col, depth - 1)

def shrub(d):
    for _ in range(R.randint(6, 9)):
        twig(d, W/2 + R.uniform(-30, 30), BOT, R.uniform(.5, 2.6), R.uniform(30, 55), 3.5, (104, 92, 76), 3)

def fern(d):
    for _ in range(R.randint(9, 13)):
        side, ln, up = R.choice((-1, 1)), R.uniform(50, 110), R.uniform(.8, 1.8)
        col = tint(R.choice(((70, 96, 58), (96, 100, 56), (120, 98, 60))), R.uniform(.8, 1.15))
        prev = (W/2, BOT)
        for i in range(1, 15):
            t = i / 14
            p = (W/2 + side * ln * t, BOT - ln * (up * t - up * .75 * t * t))
            d.line([prev[0]*S, prev[1]*S, p[0]*S, p[1]*S], fill=col, width=2*S)
            l = 17 * (1 - t) + 4
            for s in (-1, 1):
                d.polygon([(p[0]*S, p[1]*S), ((p[0] + side*l*.5)*S, (p[1] + s*l)*S), ((p[0] + side*7)*S, p[1]*S)], fill=tint(col, R.uniform(.8, 1.2)))
            prev = p

def log(d):
    r, x0, x1 = R.uniform(17, 23), 14, W - 14
    yl, yr = BOT - r, BOT - r - R.uniform(-4, 10)
    for i in range(int(r * 2)):                      # shaded from the top (moonlit) to the bottom
        o = i - r
        d.line([x0*S, (yl + o)*S, x1*S, (yr + o*.85)*S], fill=tint((96, 80, 64), 1.35 - .85 * i / (r*2)), width=2*S)
    for _ in range(70):
        x, o = R.uniform(x0, x1 - 30), R.uniform(-r*.8, r*.8)
        y = yl + (yr - yl) * (x - x0) / (x1 - x0) + o
        d.line([x*S, y*S, (x + R.uniform(8, 30))*S, (y + R.uniform(-2, 2))*S], fill=(46, 38, 32), width=S)
    d.ellipse([(x0 - r*.45)*S, (yl - r)*S, (x0 + r*.45)*S, (yl + r)*S], fill=(150, 124, 92), outline=(60, 48, 38), width=3*S)
    for _ in range(3):
        x = R.uniform(50, W - 60)
        twig(d, x, yl - r + 6, R.uniform(.8, 2.3), R.uniform(20, 45), 4, (86, 74, 60), 1)

def pack565(im):
    out = bytearray()
    for r, g, b, a in im.getdata():
        if a < 128: v = 0xF81F
        else:
            v = (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3)
            if v == 0xF81F: v ^= 1
        out += struct.pack('<H', v)
    return out

frames = []
for i in range(12):
    im = Image.new('RGBA', (W*S, H*S), (0, 0, 0, 0))
    (shrub if i < 6 else fern if i < 10 else log)(ImageDraw.Draw(im))
    frames.append(im.resize((W, H), Image.LANCZOS))
with open(os.path.join(sys.argv[1], 'brush.zs'), 'wb') as f:
    f.write(b'ZS01' + struct.pack('<7H', 12, W, H, LV, int(W / .15), int(H / .15), 33))
    for l in range(LV):
        for im in frames:
            f.write(pack565(im.resize((W >> l, H >> l), Image.BOX) if l else im))
