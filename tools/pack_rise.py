#!/usr/bin/env python3
"""Packs the rise and coffin renders into assets/rise0-7.zs and assets/coffins.zs (run tools/pack_assets.py afterwards).

Usage: python3 tools/pack_rise.py RENDER_DIR COFFIN_DIR ASSETS_DIR
  RENDER_DIR holds one folder r0..r7 per zombie look (RISE=1 blender -b -P tools/zombie_blender.py -- TYPE 0 RENDER_DIR/rTYPE)
  COFFIN_DIR is the output of tools/coffin_blender.py
Format (little endian): 'RS01', u16 frames, canvas width, canvas height (stored pixels), pixels per metre, ground height above the
canvas bottom (mm). Per frame: u16 x, y, w, h (crop on the canvas), head x, y, eye x1, y1, x2, y2 (canvas pixels), then 4 mip levels
of RGB565 (0xF81F = transparent). Zombie files: frames 0-17 out of the ground, 18-31 casket A, 32-45 casket B."""
import json, os, struct, sys
import numpy as np
from PIL import Image

KEY, PPM, BELOW_MM = 0xF81F, 75, 650

def load(path, scenery=False):
    a = np.asarray(Image.open(path).convert('RGBA'), dtype=np.float32) / 255.0
    rgb, al = a[..., :3], a[..., 3:]
    lum = (rgb * [.3, .59, .11]).sum(-1, keepdims=True)
    rgb = lum + (rgb - lum) * .8
    rgb = np.clip((rgb - (.04 if scenery else .08)) * (1.0 if scenery else 1.03), 0, 1)     # same grade as the walking sheets
    return box2(np.concatenate([rgb * al, al], -1))

def box2(a):
    return (a[0::2, 0::2] + a[1::2, 0::2] + a[0::2, 1::2] + a[1::2, 1::2]) / 4

def to565(a):
    al = a[..., 3]
    rgb = np.clip(a[..., :3] / np.maximum(al[..., None], 1e-4), 0, 1)
    px = ((rgb[..., 0] * 31 + .5).astype(np.uint16) << 11) | ((rgb[..., 1] * 63 + .5).astype(np.uint16) << 5) | (rgb[..., 2] * 31 + .5).astype(np.uint16)
    px &= 0xF79E                                      # 4 bits per channel, packs much smaller
    return np.where(al >= .5, px, KEY).astype('<u2').tobytes()

def frame(img, meta):
    H, W = img.shape[:2]
    ys, xs = np.nonzero(img[..., 3] >= .5)
    if len(xs) == 0: xs, ys = np.array([W // 2]), np.array([H // 2])
    x, y = int(xs.min()), int(ys.min())
    w, h = (int(xs.max()) - x + 8) // 8 * 8, (int(ys.max()) - y + 8) // 8 * 8      # multiples of 8: exact mip levels
    x, y = max(min(x, W - w), 0), max(min(y, H - h), 0)
    crop = img[y:y + h, x:x + w]
    assert crop.shape[:2] == (h, w)
    out = struct.pack('<4H', x, y, w, h) + struct.pack('<6H', *(max(v, 0) for v in meta))
    for level in range(4):
        out += to565(crop)
        if level < 3: crop = box2(crop)
    return out

def write(path, frames, size):
    with open(path, 'wb') as f:
        f.write(b'RS01' + struct.pack('<5H', len(frames), size[1], size[0], PPM, BELOW_MM) + b''.join(frames))
    print(os.path.basename(path), os.path.getsize(path) // 1024, 'KB')

def main(src, cof, out):
    names = [f'g{i:02d}' for i in range(18)] + [f'{c}{i:02d}' for c in 'ab' for i in range(14)]
    for t in range(8):
        d = os.path.join(src, f'r{t}')
        frames = []
        for n in names:
            img = load(os.path.join(d, n + '.png')); m = json.load(open(os.path.join(d, n + '.json')))
            frames.append(frame(img, m['head'] + m['eyes'][0] + m['eyes'][1]))
        write(os.path.join(out, f'rise{t}.zs'), frames, img.shape)
    frames = []
    for i in range(14):
        img = load(os.path.join(cof, f'c{i:02d}.png'), True); frames.append(frame(img, [0] * 6))
    write(os.path.join(out, 'coffins.zs'), frames, img.shape)

if __name__ == '__main__':
    main(*sys.argv[1:4])
