#!/usr/bin/env python3
"""Draws 12 original corn stalks and packs them as assets/corn.zs (same layout as the zombie files).
Usage: python3 tools/corn_gen.py OUT_DIR"""
import math, os, random, struct, sys
from PIL import Image, ImageDraw

W, H, LV, S, K = 210, 330, 4, 3, (255, 0, 255)   # 150 px per metre; drawn S times larger
R = random.Random(11)

def tint(c, f): return tuple(min(255, int(v * f)) for v in c)

def leaf(d, x, y, side, length, wid, col):
    up, droop = R.uniform(.45, .9), R.uniform(.7, 1.3)
    a, b = [], []
    for i in range(13):
        t = i / 12
        px = x + side * length * t
        py = y - length * (up * t - droop * t * t)
        w = wid * math.sin(math.pi * min(.93, t * .85 + .12))
        a.append((px, py - w)); b.append((px, py + w))
    d.polygon(a + b[::-1], fill=col)
    d.line([((p[0]+q[0])/2, (p[1]+q[1])/2) for p, q in zip(a, b)], fill=tint(col, 1.35), width=S)

def stalk():
    im = Image.new('RGBA', (W*S, H*S), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    base = R.choice([(104,116,52), (132,128,62), (158,140,78), (86,104,46)])
    x, bottom, top = W*S/2, H*S - 6*S, R.uniform(35, 75)*S
    lean = R.uniform(-12, 12)*S
    at = lambda t: (x + lean*t*t, bottom + (top-bottom)*t)
    for i in range(10):
        d.line([at(i/10), at((i+1)/10)], fill=tint(base, .85 + .03*i), width=int((8 - i*.45)*S))
    side = R.choice([-1, 1])
    for i in range(9):
        t = .08 + i*.095
        px, py = at(t); side = -side
        dry = (194,166,100) if t < .35 else base
        leaf(d, px, py, side, R.uniform(55, 100)*S, R.uniform(6, 11)*S, tint(dry, R.uniform(.7, 1.15)))
    if R.random() < .7:
        px, py = at(.5)
        d.ellipse([px+2*S, py-28*S, px+17*S, py+16*S], fill=(150,150,78))
        d.line([px+10*S, py-26*S, px+18*S, py-42*S], fill=(130,86,50), width=3*S)
    tx, ty = at(1)
    for _ in range(9):
        d.line([tx, ty+6*S, tx+R.uniform(-30, 30)*S, ty-R.uniform(8, 32)*S], fill=tint((190,160,96), R.uniform(.8,1.1)), width=2*S)
    return im

def pack565(im):
    out = bytearray()
    for r, g, b, a in im.getdata():
        if a < 128: v = 0xF81F
        else:
            v = (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3)
            if v == 0xF81F: v ^= 1
        out += struct.pack('<H', v)
    return out

frames = [stalk().resize((W, H), Image.LANCZOS) for _ in range(12)]
os.makedirs(sys.argv[1], exist_ok=True)
with open(os.path.join(sys.argv[1], 'corn.zs'), 'wb') as f:
    f.write(b'ZS01' + struct.pack('<7H', 12, W, H, LV, 1500, 2500, 40))
    for l in range(LV):
        for im in frames:
            f.write(pack565(im.resize((W >> l, H >> l), Image.BOX) if l else im))
