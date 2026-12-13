#!/usr/bin/env python3
"""Draws 12 original weathered fence panels (two posts, two rails, some broken) and packs them as assets/fence.zs
(same layout as the zombie and corn files). One panel is 1.6 m between post centres.
Usage: python3 tools/fence_gen.py OUT_DIR"""
import math, os, random, struct, sys
from PIL import Image, ImageDraw

W, H, LV, S = 256, 184, 4, 3          # 150 px per metre; drawn S times larger
BOT = H - 5                            # ground line, in px
R = random.Random(23)

def tint(c, f): return tuple(max(0, min(255, int(v * f))) for v in c)

def board(d, p0, p1, thick, col):
    """A weathered board from p0 to p1, with grain lines and a knot or two."""
    (x0, y0), (x1, y1) = p0, p1
    ln = math.hypot(x1 - x0, y1 - y0) or 1
    nx, ny = -(y1 - y0) / ln, (x1 - x0) / ln
    h = thick / 2
    d.polygon([(x0 + nx*h, y0 + ny*h), (x1 + nx*h, y1 + ny*h), (x1 - nx*h, y1 - ny*h), (x0 - nx*h, y0 - ny*h)], fill=col)
    for _ in range(max(3, int(thick / (3*S)))):
        o = R.uniform(-.85, .85) * h
        a, b = R.uniform(0, .3), R.uniform(.5, 1)
        d.line([(x0 + (x1-x0)*a + nx*o, y0 + (y1-y0)*a + ny*o), (x0 + (x1-x0)*b + nx*o, y0 + (y1-y0)*b + ny*o)],
               fill=tint(col, R.uniform(.62, .85)), width=max(1, S // 2))
    if R.random() < .6:
        t = R.uniform(.15, .85); kx, ky = x0 + (x1-x0)*t, y0 + (y1-y0)*t
        d.ellipse([kx - 3*S, ky - 2*S, kx + 3*S, ky + 2*S], fill=tint(col, .5))
    d.line([(x0 + nx*h, y0 + ny*h), (x1 + nx*h, y1 + ny*h)], fill=tint(col, 1.18), width=max(1, S // 2))

def post(d, x, top, col, lean):
    w = R.uniform(12, 16) * S
    pts = [(x - w/2, BOT*S), (x + w/2, BOT*S), (x + w/2 + lean, top + 5*S), (x + lean, top - 2*S), (x - w/2 + lean, top + 6*S)]
    d.polygon(pts, fill=col)
    for _ in range(4):
        o = R.uniform(-.35, .35) * w
        d.line([(x + o, BOT*S - 4*S), (x + o + lean, top + 12*S)], fill=tint(col, R.uniform(.6, .85)), width=max(1, S // 2))
    d.line([(x + w/2, BOT*S), (x + w/2 + lean, top + 5*S)], fill=tint(col, .6), width=S)

def panel():
    im = Image.new('RGBA', (W*S, H*S), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    k = R.uniform(.88, 1.1); base = tuple(int(v * k) for v in (150, 138, 118))
    lx, rx = 8*S, (W - 8)*S
    tl, tr = (BOT - R.uniform(135, 160)) * S, (BOT - R.uniform(135, 160)) * S
    ll, lr = R.uniform(-3, 3) * S, R.uniform(-3, 3) * S
    post(d, lx, tl, tint(base, R.uniform(.85, 1.05)), ll)
    post(d, rx, tr, tint(base, R.uniform(.85, 1.05)), lr)
    for ry in (BOT - 118, BOT - 62):
        roll = R.random()
        a = (lx + ll, (ry + R.uniform(-4, 4)) * S); b = (rx + lr, (ry + R.uniform(-4, 4)) * S)
        t = R.uniform(15, 21) * S
        col = tint(base, R.uniform(.8, 1.05))
        if roll < .12:
            continue                                       # rail missing
        if roll < .32:                                     # one end has dropped
            if R.random() < .5: a = (a[0] + 8*S, a[1] + R.uniform(24, 46)*S)
            else: b = (b[0] - 8*S, b[1] + R.uniform(24, 46)*S)
        board(d, a, b, t, col)
    if R.random() < .22:                                   # diagonal brace
        board(d, (lx + 6*S, (BOT - 30) * S), (rx - 6*S, (BOT - 128) * S), 13*S, tint(base, .9))
    return im

def pack565(im):
    out = bytearray()
    for r, g, b, a in im.get_flattened_data() if hasattr(im, 'get_flattened_data') else im.getdata():
        if a < 128: v = 0xF81F
        else:
            v = (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3)
            if v == 0xF81F: v ^= 1
        out += struct.pack('<H', v)
    return out

frames = [panel().resize((W, H), Image.LANCZOS) for _ in range(12)]
os.makedirs(sys.argv[1], exist_ok=True)
with open(os.path.join(sys.argv[1], 'fence.zs'), 'wb') as f:
    # canvas 1.707 m x 1.227 m, bottom edge 0.033 m below the ground line
    f.write(b'ZS01' + struct.pack('<7H', 12, W, H, LV, int(W / .15), int(H / .15), 33))
    for l in range(LV):
        for im in frames:
            f.write(pack565(im.resize((W >> l, H >> l), Image.BOX) if l else im))
sheet = Image.new('RGBA', (W * 4, H * 3), (60, 60, 80, 255))
for i, im in enumerate(frames): sheet.alpha_composite(im, ((i % 4) * W, (i // 4) * H))
sheet.convert('RGB').save(os.path.join(sys.argv[1], 'fence_preview.png'))
