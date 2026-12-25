#!/usr/bin/env python3
"""0.89: assets/sounds/click.raw, the flashlight switch (synthesised here; s16le mono 44100 Hz). Usage: python3 tools/click_gen.py"""
import numpy as np
R = 44100
rng = np.random.default_rng(89)
a = np.zeros(int(0.09 * R), np.float32)
for at, amp in ((0.0, 0.9), (0.038, 0.55)):              # press, then the spring coming back
    n = int(0.03 * R); t = np.arange(n) / R; i = int(at * R)
    a[i:i + n] += amp * np.exp(-t / 0.004) * (0.55 * rng.uniform(-1, 1, n) + 0.3 * np.sin(2 * np.pi * 2300 * t) + 0.25 * np.sin(2 * np.pi * 850 * t))
(np.clip(a, -1, 1) * 32767).astype("<i2").tofile("assets/sounds/click.raw")
