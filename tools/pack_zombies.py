#!/usr/bin/env python3
"""Packs Blender renders into assets/zombieN.zs for the game.

Usage: python3 tools/pack_zombies.py RENDER_DIR OUT_DIR

Input per type T (0-7; types missing from RENDER_DIR are skipped): t{T}_00..19.png (450x690 RGBA) and matching .json eye positions.
Output file format (little endian):
  'ZS01', u16 frames, u16 width, u16 height, u16 levels, u16 canvas_w_mm, u16 canvas_h_mm, u16 foot_mm
  then for each level, for each frame: width>>level by height>>level pixels, RGB565 (0xF81F = transparent),
  then for each walk frame: u16 x1, y1, x2, y2 (eyes, level 0 pixels). Frames 0-15 walk, 16-19 fall.
"""
import struct, sys, os, json
import numpy as np
from PIL import Image

SRC = sys.argv[1]; OUT = sys.argv[2]
NWALK, NDIE, LEVELS = 16, 4, 4
W0, H0 = 225, 345                      # 150 px per metre
CANVAS_W_MM, CANVAS_H_MM, FOOT_MM = 1500, 2300, 230
KEY = 0xF81F
rng = np.random.default_rng(7)


def load(path):
    a = np.asarray(Image.open(path).convert('RGBA'), dtype=np.float32) / 255.0
    rgb, al = a[..., :3], a[..., 3:]
    # Grade: slightly desaturate, darken and add contrast, so the set sits in the grey scene.
    lum = (rgb * [.3, .59, .11]).sum(-1, keepdims=True)
    rgb = lum + (rgb - lum) * .8
    rgb = np.clip((rgb - .08) * 1.12 * .92, 0, 1)
    return np.concatenate([rgb * al, al], -1)          # premultiplied


def box2(a):
    h, w = a.shape[0] // 2 * 2, a.shape[1] // 2 * 2
    a = a[:h, :w]
    return (a[0::2, 0::2] + a[1::2, 0::2] + a[0::2, 1::2] + a[1::2, 1::2]) / 4


def to565(a):
    al = a[..., 3]
    rgb = np.where(al[..., None] > 1e-4, a[..., :3] / np.maximum(al[..., None], 1e-4), 0)
    rgb = np.clip(rgb + rng.normal(0, .012, rgb.shape), 0, 1)       # a little grain
    r = (rgb[..., 0] * 31 + .5).astype(np.uint16)
    g = (rgb[..., 1] * 63 + .5).astype(np.uint16)
    b = (rgb[..., 2] * 31 + .5).astype(np.uint16)
    px = (r << 11) | (g << 5) | b
    px = np.where(px == KEY, KEY ^ 1, px)
    return np.where(al >= .5, px, KEY).astype(np.uint16)


os.makedirs(OUT, exist_ok=True)
for t in range(8):
    if not os.path.exists(os.path.join(SRC, f't{t}_00.png')): continue      # only the types that were rendered are (re)written
    names = [f't{t}_{i:02d}.png' for i in range(NWALK + NDIE)]
    frames = [box2(load(os.path.join(SRC, n))) for n in names]
    assert frames[0].shape[:2] == (H0, W0), frames[0].shape
    levels = [frames]
    for _ in range(LEVELS - 1):
        levels.append([box2(f) for f in levels[-1]])
    with open(os.path.join(OUT, f'zombie{t}.zs'), 'wb') as f:
        f.write(b'ZS01' + struct.pack('<7H', len(frames), W0, H0, LEVELS, CANVAS_W_MM, CANVAS_H_MM, FOOT_MM))
        for li, lv in enumerate(levels):
            for fr in lv:
                assert fr.shape[:2] == (H0 >> li, W0 >> li)
                f.write(to565(fr).astype('<u2').tobytes())
        for i in range(NWALK):
            f.write(struct.pack('<4H', *json.load(open(os.path.join(SRC, f't{t}_{i:02d}.json')))))
    print(f'zombie{t}.zs', os.path.getsize(os.path.join(OUT, f'zombie{t}.zs')) // 1024, 'KB')
