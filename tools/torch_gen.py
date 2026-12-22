#!/usr/bin/env python3
"""0.79: the hardcore flashlight. Ray-marched tactical light -> assets/torch.rgba ("TQ01", x, y, w, h as int16, RGBA).
Numbers match main.c: camera F, HOR, W and the lens position TLX, TLY, TLZ (the beam starts there)."""
import numpy as np, os, struct
W, HOR, F = 640, 200, 400.0
L = np.array([-0.235, 0.264, 0.54]); U = np.array([0.118, 0.020, 0.993]); U /= np.linalg.norm(U)
LEN = 0.23; A = L - U * LEN
# side axes: E1 points up across the body, E2 to the right
E1 = np.array([0, -1.0, 0]); E1 -= U * E1.dot(U); E1 /= np.linalg.norm(E1); E2 = np.cross(E1, U)
if E2[0] < 0: E2 = -E2
PS, PR = zip((0, .0215), (.004, .0255), (.024, .0255), (.026, .0195), (.031, .0195), (.033, .0222), (.128, .0222),
             (.130, .0250), (.142, .0250), (.144, .0222), (.150, .0222), (.178, .0350), (.183, .0350), (.184, .0300),
             (.188, .0300), (.189, .0350), (.193, .0350), (.194, .0300), (.198, .0300), (.199, .0355), (.208, .0355),
             (.210, .0390), (.230, .0390))
def parts(p):
    q = p - A; s = q @ U; a = q @ E1; b = q @ E2
    return s, np.hypot(a, b), np.arctan2(b, a), a, b
def sdf(p):
    s, rho, ang, a, b = parts(p)
    body = np.maximum.reduce([rho - np.interp(s, PS, PR), -s, s - LEN])
    notch = np.maximum(LEN - .009 - s, np.sin(ang * 6) * .004)          # crenellated bezel: negative inside a notch
    body = np.maximum(body, -np.maximum(notch, (LEN - .009) - s))
    button = (np.sqrt(((s - .136) / 1.7) ** 2 + (a - .0245) ** 2 + (b - .004) ** 2) - .0072)
    return np.minimum(body, button)
X0, Y0, X1, Y1, SS = -60, 300, 330, 560, 3
ys, xs = np.mgrid[0:(Y1 - Y0) * SS, 0:(X1 - X0) * SS]
d = np.stack([((xs + .5) / SS + X0 - W / 2) / F, ((ys + .5) / SS + Y0 - HOR) / F, np.ones(xs.shape)], -1).reshape(-1, 3)
d /= np.linalg.norm(d, axis=1)[:, None]
t = np.full(len(d), .12); hit = np.zeros(len(d), bool); live = np.arange(len(d))
for _ in range(220):
    dist = sdf(d[live] * t[live, None])
    hit[live[dist < .00012]] = True
    t[live] += np.maximum(dist, 0) * .55
    live = live[(dist >= .00012) & (t[live] < .9)]
    if not len(live): break
V = d[hit]; P = V * t[hit, None]; e = .00025
N = np.stack([sdf(P + o) - sdf(P - o) for o in np.eye(3) * e], -1); N /= np.linalg.norm(N, axis=1)[:, None] + 1e-12
s, rho, ang, a, b = parts(P)
radial = (a[:, None] * E1 + b[:, None] * E2) / (rho[:, None] + 1e-9)
tang = np.cross(U, radial)
def diamond(s0, s1, freq, n, depth):                                    # knurling: tilt the normal on two crossing spirals
    m = ((s > s0) & (s < s1) & (rho > .018))[:, None]
    p1 = s * freq + ang * n / (2 * np.pi); p2 = s * freq - ang * n / (2 * np.pi)
    f1 = np.where(p1 % 1 < .5, 1.0, -1.0); f2 = np.where(p2 % 1 < .5, 1.0, -1.0)
    off = (U * (f1 + f2)[:, None] + tang * (f1 - f2)[:, None]) * depth
    groove = np.minimum(np.abs((p1 % 1) - .5), np.abs((p2 % 1) - .5)) < .08
    return np.where(m, off, 0), np.where(m[:, 0] & groove, .45, 1.0)
o1, g1 = diamond(.040, .120, 190, 26, .34); o2, g2 = diamond(.006, .022, 260, 34, .30)
N = N + o1 + o2; N /= np.linalg.norm(N, axis=1)[:, None]
ao = g1 * g2
for lo, hi in ((.026, .031), (.144, .150), (.184, .188), (.194, .198)): ao = np.where((s > lo) & (s < hi), ao * .45, ao)
def light(dirv, col, diff, spec, power):
    l = np.array(dirv, float); l /= np.linalg.norm(l)
    h = l - V; h /= np.linalg.norm(h, axis=1)[:, None]
    nl = np.clip(N @ l, 0, 1); nh = np.clip((N * h).sum(1), 0, 1)
    return np.array(col, float) * (diff * nl + spec * nh ** power)[:, None]
C = np.array([8, 8, 10.0]) + light((.55, -.8, -.15), (150, 170, 215), .26, .85, 28)   # moon, upper right
C += light((-.8, -.35, -.3), (110, 120, 150), .10, .28, 12)                             # cool fill from the left
C += light((.3, .9, .1), (170, 125, 80), .16, .15, 8)                                   # warm bounce off the lit ground
fres = (1 - np.clip(-(N * V).sum(1), 0, 1)) ** 3
C += fres[:, None] * np.array([52, 56, 70.0])
C *= ao[:, None]
C *= .34                                                                               # 0.80: the body is nearly black
btn = (np.sqrt(((s - .136) / 1.7) ** 2 + (a - .0245) ** 2 + (b - .004) ** 2) < .0076)
C[btn] *= np.array([.75, .7, .7]); C[btn] += light((.55, -.8, -.15), (130, 140, 170), .2, .3, 60)[btn]
rng = np.random.default_rng(7); C *= 1 + .07 * rng.standard_normal((len(C), 1))         # anodised grain
C *= (.55 + .45 * np.clip((s - .0) / .12, 0, 1))[:, None]                               # the hand end sits in shadow
edge = np.clip((s - (LEN - .026)) / .026, 0, 1)                                         # spill from the lens wraps the bezel
C += (edge ** 2 * (.7 + .5 * np.clip(N @ U + .5, 0, 1)))[:, None] * np.array([255, 236, 180.0])
img = np.zeros((len(d), 4)); img[hit, :3] = np.clip(C, 0, 255); img[hit, 3] = 1
h, w = (Y1 - Y0), (X1 - X0)
img = img.reshape(h, SS, w, SS, 4).sum((1, 3))
al = img[..., 3] / SS ** 2; rgb = img[..., :3] / np.maximum(img[..., 3:], 1)
out = np.dstack([rgb, al * 255]).round().astype(np.uint8)
yy, xx = np.nonzero(out[..., 3]); a0, a1, b0, b1 = xx.min(), xx.max() + 1, yy.min(), yy.max() + 1
path = os.path.join(os.path.dirname(__file__), '..', 'assets', 'torch.rgba')
with open(path, 'wb') as f:
    f.write(b'TQ01' + struct.pack('<4h', X0 + a0, Y0 + b0, a1 - a0, b1 - b0)); f.write(out[b0:b1, a0:a1].tobytes())
print(X0 + a0, Y0 + b0, a1 - a0, b1 - b0)
