#!/usr/bin/env python3
"""python3 tools/pack_pin.py RENDER_DIR assets: packs pin0..7.png (PIN=1 renders, the zombie bent over the player, no head, 768 x 640)
into assets/pin.zc (8 frames of 768 x 640 RGB565, 0xF81F = transparent, no header). The head origin is at pixel (384, 220)."""
import sys
import numpy as np
from PIL import Image

with open(sys.argv[2] + '/pin.zc', 'wb') as f:
    for t in range(8):
        a = np.asarray(Image.open('%s/pin%d.png' % (sys.argv[1], t)).convert('RGBA'), dtype=np.float32)
        assert a.shape[:2] == (640, 768), a.shape
        c = np.clip((a[..., :3] - 14) * 0.90, 0, 255).astype(np.uint16)
        p = (c[..., 0] >> 3) << 11 | (c[..., 1] >> 2) << 5 | c[..., 2] >> 3
        p[p == 0xF81F] = 0xF81E
        p[a[..., 3] < 128] = 0xF81F
        f.write(p.astype('<u2').tobytes())
