#!/usr/bin/env python3
"""python3 tools/icon_gen.py pkg/icon.png: the Ports list picture (250 x 250).
The title only, on black, in the menu's own lettering (G and word() are taken from tools/menu_gen.py)."""
import math, os, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageChops

src = open(os.path.join(os.path.dirname(__file__), 'menu_gen.py')).read()
exec(src[src.index('G = {'):src.index('    return out.crop(box)')] + '    return out.crop(box)\n')

N = 500                                             # drawn at 2x

def fit(m, w):
    return m.resize((w, round(m.height * w / m.width)), Image.LANCZOS)
top = fit(word('ZOMBIE', 80, 3, .6, 5.0, fill=(188, 12, 14)), 460)
run = fit(word('RUN', 80, 8, .6, 5.0), 300)

img = Image.new('RGBA', (N, N), (0, 0, 0, 255))
gap = 14
y = (N - top.height - gap - run.height) // 2
img.alpha_composite(top, ((N - top.width) // 2, y))
img.alpha_composite(run, ((N - run.width) // 2, y + top.height + gap))
img.convert('RGB').resize((250, 250), Image.LANCZOS).save(sys.argv[1], optimize=True)
