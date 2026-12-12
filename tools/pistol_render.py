#!/usr/bin/env python3
"""Renders the first-person pistol frames with a small numpy ray marcher (original model, no outside assets).

Usage: python3 tools/pistol_render.py OUT_DIR [SCALE]

Writes pistol_00.png .. pistol_05.png (RGBA, 2x supersampled then reduced) into OUT_DIR:
  0 idle, 1 fire (muzzle flash, slide back), 2 recoil (slide back, pistol kicked up),
  3 slide returning, 4 reload: mag sliding out, 5 reload: new mag going in.
Viewed from behind and above, no hand. Pack with tools/pack_pistol.py.
"""
import sys, os
import numpy as np
from PIL import Image

OUT = sys.argv[1]
SS = 2                      # supersampling
CW, CH = 288, 320           # final canvas
os.makedirs(OUT, exist_ok=True)


def rbox(p, c, h, r):
    q = np.abs(p - c) - (np.array(h) - r)
    return np.linalg.norm(np.maximum(q, 0), axis=-1) + np.minimum(q.max(-1), 0) - r


def cylz(p, x, y, zc, rad, hl):
    d = np.hypot(p[..., 0] - x, p[..., 1] - y) - rad
    a = np.abs(p[..., 2] - zc) - hl
    return np.minimum(np.maximum(d, a), 0) + np.hypot(np.maximum(d, 0), np.maximum(a, 0))


def sph(p, c, r):
    return np.linalg.norm(p - np.array(c), axis=-1) - r


def rotx(p, a):
    c, s = np.cos(a), np.sin(a)
    y = p[..., 1] * c - p[..., 2] * s
    z = p[..., 1] * s + p[..., 2] * c
    return np.stack([p[..., 0], y, z], -1)


def rotz(p, a):
    c, s = np.cos(a), np.sin(a)
    x = p[..., 0] * c - p[..., 1] * s
    y = p[..., 0] * s + p[..., 1] * c
    return np.stack([x, y, p[..., 2]], -1)


PIVOT = np.array([0.0, -0.06, 0.02])


def scene(p, P):
    """Returns (distance, material). Materials: 0 slide steel, 1 polymer frame, 2 white dots, 3 mag metal."""
    q = p - PIVOT                                   # pistol pose: roll, pitch, shift
    q = rotz(q, -P['roll'])
    q = rotx(q, -P['pitch'])
    q = q + PIVOT - np.array([P['dx'], P['dy'], P['dz']])
    sz = P['slide']
    # slide
    slide = rbox(q, (0, 0.0, 0.095 + sz), (0.0145, 0.0135, 0.095), 0.004)
    # ejection-port style notch near the top front keeps it from reading as a plain bar
    slide = np.maximum(slide, -rbox(q, (0, 0.0135, 0.15 + sz), (0.0045, 0.0022, 0.02), 0.001) * 1.0) if False else slide
    rear = rbox(q, (0, 0.0152, 0.011 + sz), (0.0128, 0.0042, 0.0075), 0.0012)
    notch = rbox(q, (0, 0.0175, 0.0045 + sz), (0.0034, 0.0045, 0.006), 0.0004)
    rear = np.maximum(rear, -notch)
    front = rbox(q, (0, 0.0165, 0.178 + sz), (0.0026, 0.0038, 0.0045), 0.0008)
    # fine serrations on the rear top corners (displacement)
    ser = 0.00035 * np.maximum(0, np.sin(q[..., 2] * 900)) * (q[..., 2] < 0.05 + sz) * (np.abs(q[..., 0]) > 0.009)
    slide = np.minimum(slide, np.minimum(rear, front))
    barrel = cylz(q, 0, 0.001, 0.1875, 0.0062, 0.0175)
    steel = np.minimum(slide, barrel)
    # frame, hammer, grip
    frame = rbox(q, (0, -0.0225, 0.082), (0.0132, 0.011, 0.085), 0.003)
    back = rbox(q, (0, -0.012, -0.004), (0.0125, 0.0165, 0.0125), 0.003)
    hammer = rbox(q, (0, 0.0045, -0.0135), (0.0035, 0.0055, 0.0045), 0.0012)
    g = rotx(q - np.array([0, -0.017, -0.004]), 0.20)     # grip leans back toward the shooter
    grip = rbox(g, (0, -0.058, -0.0), (0.0168, 0.060, 0.0235), 0.004)
    beaver = rbox(q, (0, -0.0045, -0.0215), (0.0105, 0.0042, 0.0065), 0.002)
    poly = np.minimum.reduce([frame, back, hammer, grip, beaver])
    # magazine floor plate; slides out of the grip bottom in the reload frames
    m = rotx(q - np.array([0, -0.017, -0.004]), 0.20)
    mag = rbox(m, (0, -0.121 + P['mag'], 0.0), (0.0172, 0.0045, 0.0245), 0.002)
    magbody = rbox(m, (0, -0.075 + P['mag'], 0.0), (0.0145, 0.050, 0.019), 0.002)
    magm = np.minimum(mag, magbody) if P['mag'] < -0.001 else mag
    dots = np.minimum.reduce([
        sph(q, (-0.0088, 0.0162, 0.0044 + sz), 0.0019),
        sph(q, (0.0088, 0.0162, 0.0044 + sz), 0.0019),
        sph(q, (0, 0.0186, 0.1752 + sz), 0.0017)])
    ds = np.stack([steel, poly, dots, magm], -1)
    return ds.min(-1), ds.argmin(-1), q


def normal(p, P):
    e = 0.0006
    ex = np.array([e, 0, 0]); ey = np.array([0, e, 0]); ez = np.array([0, 0, e])
    n = np.stack([scene(p + ex, P)[0] - scene(p - ex, P)[0],
                  scene(p + ey, P)[0] - scene(p - ey, P)[0],
                  scene(p + ez, P)[0] - scene(p - ez, P)[0]], -1)
    return n / np.maximum(np.linalg.norm(n, axis=-1, keepdims=True), 1e-9)


def render(P, seed):
    rng = np.random.default_rng(seed)
    w, h = CW * SS, CH * SS
    # camera behind and above the slide, looking forward and slightly down
    cam = np.array([0.0, 0.085, -0.115])
    pitch = -0.40
    fov_px = 1.30 * h                                           # pixels per unit at z=1
    xs = (np.arange(w) - w / 2 + 0.5) / fov_px
    ys = -(np.arange(h) - P['horizon'] * SS + 0.5) / fov_px
    X, Y = np.meshgrid(xs, ys)
    d = np.stack([X, Y, np.ones_like(X)], -1)
    d = rotx(d, -pitch)
    d /= np.linalg.norm(d, axis=-1, keepdims=True)
    d = d.reshape(-1, 3)
    n = len(d)
    t = np.zeros(n); hit = np.zeros(n, bool); alive = np.ones(n, bool)
    mat = np.zeros(n, int)
    for _ in range(70):
        idx = np.nonzero(alive)[0]
        if len(idx) == 0: break
        p = cam + d[idx] * t[idx, None]
        dist, m, _q = scene(p, P)
        t[idx] += dist
        done = dist < 0.00025
        hit[idx[done]] = True; mat[idx[done]] = m[done]
        alive[idx[done]] = False
        alive[idx[t[idx] > 0.9]] = False
    pts = cam + d * t[:, None]
    img = np.zeros((n, 4))
    hi = np.nonzero(hit)[0]
    if len(hi):
        p = pts[hi]
        N = normal(p, P)
        _, _, q = scene(p, P)
        light = np.array([-0.35, 0.85, -0.25]); light /= np.linalg.norm(light)
        fill = np.array([0.5, 0.2, 0.6]); fill /= np.linalg.norm(fill)
        diff = np.clip((N * light).sum(-1), 0, 1)
        dif2 = np.clip((N * fill).sum(-1), 0, 1)
        view = -d[hi]
        hv = light + view; hv /= np.linalg.norm(hv, axis=-1, keepdims=True)
        spec = np.clip((N * hv).sum(-1), 0, 1)
        m = mat[hi]
        base = np.array([[.27, .285, .32], [.075, .075, .08], [.93, .93, .90], [.13, .13, .15]])[m]
        shin = np.array([60., 8., 20., 40.])[m]
        sp = np.array([.55, .12, .15, .35])[m] * spec ** shin * 2
        # grip texture: stipple on the polymer
        stip = (rng.random(len(hi)) - .5) * np.array([0.015, 0.03, 0.0, 0.015])[m]
        # slide top: soft sky reflection
        sky = np.clip(N[:, 1], 0, 1) * np.array([.10, .015, 0, .04])[m]
        shade = 0.30 + 0.95 * diff + 0.25 * dif2
        col = base * shade[:, None] + sp[:, None] + sky[:, None] + stip[:, None]
        # dots are lit evenly
        col[m == 2] = base[m == 2] * 0.95
        img[hi, :3] = np.clip(col, 0, 1)
        img[hi, 3] = 1
    img = img.reshape(h, w, 4)
    # muzzle flash painted over the render, in 2D, at the front sight position
    if P['flash'] > 0:
        # project the muzzle (barrel tip) to the image
        tip = np.array([0, 0.001, 0.205]) + np.array([P['dx'], P['dy'], P['dz']])
        v = tip - cam
        v = rotx(v[None], pitch)[0]
        px = w / 2 + v[0] / v[2] * fov_px
        py = P['horizon'] * SS - v[1] / v[2] * fov_px
        yy, xx = np.mgrid[0:h, 0:w]
        dx = (xx - px) / SS; dy = (yy - py) / SS
        r = np.hypot(dx, dy); ang = np.arctan2(dy, dx)
        star = 1 + 0.6 * np.cos(ang * 5 + 0.4) + 0.3 * np.cos(ang * 9)
        glow = np.clip(1 - r / (34 * star * P['flash']), 0, 1) ** 1.6
        core = np.clip(1 - r / (13 * P['flash']), 0, 1) ** 1.2
        add = glow[..., None] * np.array([1.0, 0.62, 0.18]) + core[..., None] * np.array([0.5, 0.5, 0.35])
        a_new = np.clip(np.maximum(img[..., 3], np.maximum(glow * 1.2, core)), 0, 1)
        rgb = img[..., :3] * img[..., 3:] + add * (1 - 0.0)
        img[..., :3] = np.clip(rgb / np.maximum(a_new[..., None], 1e-4), 0, 1) * (a_new[..., None] > 0)
        img[..., 3] = a_new
    # reduce
    img[..., :3] *= img[..., 3:]
    img = img.reshape(CH, SS, CW, SS, 4).mean((1, 3))
    a = img[..., 3:]
    rgb = np.where(a > 1e-4, img[..., :3] / np.maximum(a, 1e-4), 0)
    return np.dstack([np.clip(rgb, 0, 1), a])


# slide: z offset of the slide, mag: floor plate offset, pitch/roll radians, horizon: image row (canvas px) of the view axis
FRAMES = [
    dict(slide=0.000, mag=0.0, pitch=0.00, roll=0.00, dx=0, dy=0.000, dz=0.000, flash=0, horizon=112),
    dict(slide=-0.028, mag=0.0, pitch=0.05, roll=0.00, dx=0, dy=0.003, dz=-0.007, flash=1.0, horizon=112),
    dict(slide=-0.024, mag=0.0, pitch=0.08, roll=0.00, dx=0, dy=0.005, dz=-0.010, flash=0, horizon=112),
    dict(slide=-0.010, mag=0.0, pitch=0.03, roll=0.00, dx=0, dy=0.002, dz=-0.004, flash=0, horizon=112),
    dict(slide=0.000, mag=-0.07, pitch=-0.05, roll=-0.30, dx=-0.006, dy=0.0, dz=0.000, flash=0, horizon=112),
    dict(slide=0.000, mag=-0.03, pitch=-0.03, roll=-0.22, dx=-0.004, dy=0.0, dz=0.000, flash=0, horizon=112),
]
for i, P in enumerate(FRAMES):
    im = render(P, i)
    Image.fromarray((im * 255 + .5).astype(np.uint8), 'RGBA').save(os.path.join(OUT, f'pistol_{i:02d}.png'))
    print('frame', i)
