#!/usr/bin/env python3
"""Draws 12 original corn plants (0.39: shaded ribbon leaves, ribbed stem, ears in husks, tassels, dry, dead and broken
plants) and packs them as assets/corn.zs (same layout as the zombie files). Also writes corn_preview.png.
Frames 0-5 lean to the left, 6-11 lean to the right (the game puts a plant at a wall face and picks the side that leans
over the path). Per side: 0-2 healthy, 3 yellowed, 4 dead, 5 broken.
Usage: python3 tools/corn_gen.py OUT_DIR   (numpy not needed; Pillow only)"""
import os, random, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image, ImageDraw
import corn_art as ca

W, H, LV, S = 210, 330, 4, 3     # 150 px per metre; drawn S times larger
R = random.Random(39)
KINDS = ['green', 'green', 'green', 'dry', 'dead', 'broken']

def make(kind, sgn):
    im = Image.new('RGBA', (W * S, H * S), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    top = R.uniform(40, 62) * S if kind != 'broken' else R.uniform(70, 95) * S
    hpx = H * S - 6 * S - top
    ca.plant(d, S, W * S / 2, H * S - 6 * S, hpx, 1.0, R, kind, 1.0, lean=sgn * R.uniform(22, 42) * S)
    return im.resize((W, H), Image.LANCZOS)

def pack565(im):
    out = bytearray()
    for r, g, b, a in im.getdata():
        if a < 128: v = 0xF81F
        else:
            v = (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3)
            if v == 0xF81F: v ^= 1
        out += struct.pack('<H', v)
    return out

frames = [make(KINDS[i % 6], -1 if i < 6 else 1) for i in range(12)]
os.makedirs(sys.argv[1], exist_ok=True)
prev = Image.new('RGB', (W * 6, H * 2), (30, 36, 52))
for i, f in enumerate(frames): prev.paste(f, ((i % 6) * W, (i // 6) * H), f)
prev.save(os.path.join(sys.argv[1], 'corn_preview.png'))
with open(os.path.join(sys.argv[1], 'corn.zs'), 'wb') as f:
    f.write(b'ZS01' + struct.pack('<7H', 12, W, H, LV, 1500, 2500, 40))
    for l in range(LV):
        for im in frames:
            f.write(pack565(im.resize((W >> l, H >> l), Image.BOX) if l else im))
