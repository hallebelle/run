#!/usr/bin/env python3
"""Packs the pistol renders into assets/pistol.ps for the game.

Usage: python3 tools/pack_pistol.py RENDER_DIR OUT_DIR
Input: pistol_00.png .. pistol_14.png (RGBA, all the same size).
Output (little endian): 'PS01', u16 frames, u16 width, u16 height, then each frame as RGB565.
0xF81F means transparent. Frames: 0 idle, 1 fire, 2 recoil, 3 slide returning, 4 reload mag out, 5 reload mag in, 6 empty, 7 reload tilt halfway, 8 reload mag clear,
9-11 as 4, 5, 8 with a loaded magazine, 12 reload pose without magazine, 13 empty magazine alone, 14 loaded magazine alone.
"""
import struct, sys, os
import numpy as np
from PIL import Image

SRC, OUT = sys.argv[1], sys.argv[2]
N, KEY = 15, 0xF81F
rng = np.random.default_rng(11)
frames = []
for i in range(N):
    a = np.asarray(Image.open(os.path.join(SRC, f'sk_{i:02d}.png')).convert('RGBA'), dtype=np.float32) / 255.0
    rgb, al = a[..., :3], a[..., 3]
    rgb = np.clip(rgb + rng.normal(0, .008, rgb.shape), 0, 1)
    r = (rgb[..., 0] * 31 + .5).astype(np.uint16)
    g = (rgb[..., 1] * 63 + .5).astype(np.uint16)
    b = (rgb[..., 2] * 31 + .5).astype(np.uint16)
    px = (r << 11) | (g << 5) | b
    px = np.where(px == KEY, KEY ^ 1, px)
    frames.append(np.where(al >= .5, px, KEY).astype(np.uint16))
h, w = frames[0].shape
os.makedirs(OUT, exist_ok=True)
with open(os.path.join(OUT, 'skorpion.sk'), 'wb') as f:
    f.write(b'PS01' + struct.pack('<3H', N, w, h))
    for fr in frames:
        f.write(fr.astype('<u2').tobytes())
print('skorpion.sk', os.path.getsize(os.path.join(OUT, 'skorpion.sk')) // 1024, 'KB', w, 'x', h)
