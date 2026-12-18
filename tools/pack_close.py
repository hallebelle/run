#!/usr/bin/env python3
"""python3 tools/pack_close.py RENDER_DIR assets: packs close0..7.png (CLOSE=1 renders) into assets/close.zc
(8 frames of 512 x 512 RGB565, 0xF81F = transparent, no header)."""
import sys
import numpy as np
from PIL import Image

with open(sys.argv[2] + '/close.zc', 'wb') as f:
    for t in range(8):
        a = np.asarray(Image.open('%s/close%d.png' % (sys.argv[1], t)).convert('RGBA'), dtype=np.float32)
        c = np.clip((a[..., :3] - 14) * 1.06, 0, 255).astype(np.uint16)
        p = (c[..., 0] >> 3) << 11 | (c[..., 1] >> 2) << 5 | c[..., 2] >> 3
        p[p == 0xF81F] = 0xF81E
        p[a[..., 3] < 128] = 0xF81F
        f.write(p.astype('<u2').tobytes())
