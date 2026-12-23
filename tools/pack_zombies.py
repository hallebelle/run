#!/usr/bin/env python3
"""Packs Blender renders into assets/zombieN.zs for the game.

Usage: python3 tools/pack_zombies.py RENDER_DIR OUT_DIR

Input per type T (0-7; types missing from RENDER_DIR are skipped): t{T}_00..25.png (450x690 RGBA) and matching .json eye positions.
If only the reach frames t{T}_20..25.png are there, they replace (or are added to) the frames of the existing OUT_DIR/zombie{T}.zs.
Output file format (little endian):
  'ZS01', u16 frames, u16 width, u16 height, u16 levels, u16 canvas_w_mm, u16 canvas_h_mm, u16 foot_mm
  then for each level, for each frame: width>>level by height>>level pixels, RGB565 (0xF81F = transparent),
  then for each walk frame and then each reach frame: u16 x1, y1, x2, y2 (eyes, level 0 pixels). Frames 0-15 walk, 16-19 fall,
  20-22 reach with the arm on the right of the screen, 23-25 with the left one (coming up, open, clawing).
"""
from pack_assets import read_asset
import struct, sys, os, json
import numpy as np
from PIL import Image

SRC = sys.argv[1]; OUT = sys.argv[2]
NWALK, NDIE, NREACH, LEVELS = 16, 4, 6, 4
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


def pyramid(names):
    frames = [box2(load(os.path.join(SRC, n))) for n in names]
    assert frames[0].shape[:2] == (H0, W0), frames[0].shape
    levels = [frames]
    for _ in range(LEVELS - 1):
        levels.append([box2(f) for f in levels[-1]])
    return [[to565(f).astype('<u2').tobytes() for f in lv] for lv in levels]


def old_sheet(path):
    """The walk and fall frames (as stored bytes, per level) and the eye table of an existing sheet."""
    d = read_asset(path)
    n, w, h, nl = struct.unpack_from('<4H', d, 4)
    assert d[:4] == b'ZS01' and (w, h, nl) == (W0, H0, LEVELS) and n >= NWALK + NDIE
    p, levels = 18, []
    for li in range(nl):
        size = (w >> li) * (h >> li) * 2
        levels.append([d[p + i * size:p + (i + 1) * size] for i in range(NWALK + NDIE)])
        p += n * size
    return levels, d[p:p + NWALK * 8]


def eye_table(t, frames):
    return b''.join(struct.pack('<4H', *json.load(open(os.path.join(SRC, f't{t}_{i:02d}.json')))) for i in frames)


os.makedirs(OUT, exist_ok=True)
for t in range(8):
    have = lambda i: os.path.exists(os.path.join(SRC, f't{t}_{i:02d}.png'))
    full, reach = have(0), have(NWALK + NDIE)
    if not full and not reach: continue                 # only the types that were rendered are (re)written
    path = os.path.join(OUT, f'zombie{t}.zs')
    if full:
        levels = pyramid([f't{t}_{i:02d}.png' for i in range(NWALK + NDIE + NREACH)])
        eyes = eye_table(t, list(range(NWALK)) + list(range(NWALK + NDIE, NWALK + NDIE + NREACH)))
    else:
        levels, eyes = old_sheet(path)
        for lv, new in zip(levels, pyramid([f't{t}_{i:02d}.png' for i in range(NWALK + NDIE, NWALK + NDIE + NREACH)])):
            lv += new
        eyes += eye_table(t, range(NWALK + NDIE, NWALK + NDIE + NREACH))
    with open(path, 'wb') as f:
        f.write(b'ZS01' + struct.pack('<7H', len(levels[0]), W0, H0, LEVELS, CANVAS_W_MM, CANVAS_H_MM, FOOT_MM))
        for lv in levels:
            f.write(b''.join(lv))
        f.write(eyes)
    print(f'zombie{t}.zs', os.path.getsize(path) // 1024, 'KB')
