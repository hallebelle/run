#!/usr/bin/env python3
"""Packs the Blender renders of the wreck (tools/heli_blender.py) into assets/heli.rgba.
Usage: heli_gen.py RENDER_DIR assets
File: int32 w, h; then w*h RGBA bytes (lit by the fire); then w*h RGB bytes (moon light only, same alpha).
The game mixes the two per pixel so the fire flickers on the hull. Canvas 640 x 240 (the render size at SCALE 1)."""
import sys, struct, numpy as np
from PIL import Image
W, H = 640, 240
def load(path):
    im = Image.open(path).convert("RGBA"); a = np.asarray(im).astype(np.float32) / 255
    pm = np.dstack([a[..., :3] * a[..., 3:4], a[..., 3:4]])                       # premultiplied, so edges do not halo
    chans = [np.asarray(Image.fromarray(pm[..., i]).resize((W, H), Image.LANCZOS)) for i in range(4)]
    pm = np.clip(np.dstack(chans), 0, 1); al = pm[..., 3:4]
    rgb = np.where(al > 1e-4, pm[..., :3] / np.maximum(al, 1e-4), 0)
    return np.clip(rgb, 0, 1), al[..., 0]
fire, al = load(sys.argv[1] + "/heli_fire.png"); cold, _ = load(sys.argv[1] + "/heli_cold.png")
al = np.where(al < 0.02, 0, al)
f8 = (np.dstack([fire, al]) * 255 + 0.5).astype(np.uint8); c8 = (cold * 255 + 0.5).astype(np.uint8)
open(sys.argv[2] + "/heli.rgba", "wb").write(struct.pack("<ii", W, H) + f8.tobytes() + c8.tobytes())
print("heli.rgba", W, H, "covered px", int((al > 0).sum()))
