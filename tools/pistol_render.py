#!/usr/bin/env python3
"""Renders the first-person 1911-style pistol (original model, no markings, no hand) with a numpy ray marcher.

Usage: python3 tools/pistol_render.py OUT_DIR [SS] [FRAME]
Writes pistol_00..08.png: 0 idle, 1 fire, 2 recoil, 3 slide returning, 4 reload mag half out, 5 mag going in, 6 empty (slide locked back),
7 reload tilt halfway, 8 reload mag clear of the grip (4, 5, 8 are tilted up and canted).
The canvas is a fixed screen region (X0, Y0, CW, CH); main.c draws it at the bottom right.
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



SS = int(sys.argv[2]) if len(sys.argv) > 2 else 2
X0, Y0, CW, CH = 272, 150, 384, 394     # screen region covered by the sprite
FOC, CX, CY = 620.0, 320.0, 200.0       # pistol camera; vanishing point on the aim dot

def poly(a, b, pts):
    """2D signed distance to a polygon."""
    d = np.full(a.shape, 1e9); inside = np.zeros(a.shape, bool)
    for (x1, y1), (x2, y2) in zip(pts, pts[1:] + pts[:1]):
        ex, ey = x2 - x1, y2 - y1
        wx, wy = a - x1, b - y1
        h = np.clip((wx * ex + wy * ey) / (ex * ex + ey * ey), 0, 1)
        d = np.minimum(d, (wx - ex * h) ** 2 + (wy - ey * h) ** 2)
        if ey:
            inside ^= ((y1 > b) != (y2 > b)) & (a < x1 + ex * (b - y1) / ey)
    return np.where(inside, -1, 1) * np.sqrt(d)

def ext(p, pts, half, r=0.0015):
    """Side profile in (z, y), extruded to +-half in x, rounded edges."""
    u = poly(p[..., 2], p[..., 1], pts) + r
    v = np.abs(p[..., 0]) - half + r
    return np.minimum(np.maximum(u, v), 0) + np.hypot(np.maximum(u, 0), np.maximum(v, 0)) - r

GRIP = [(-.004, -.012), (.056, -.015), (.052, -.034), (.030, -.108), (-.024, -.101), (-.012, -.068), (-.003, -.040)]
WOOD = [(.004, -.022), (.047, -.022), (.026, -.098), (-.016, -.093), (-.006, -.066), (.003, -.040)]
# materials: 0 slide, 1 frame, 2 dots, 3 magazine, 4 wood, 5 bright steel, 6 black

def scene(p, P):
    q = (p - P['pos']) @ P['R']                       # world -> pistol coordinates
    s = q - np.array([0, 0, P['slide']])
    x, y, z = s[..., 0], s[..., 1], s[..., 2]
    slide = ext(s, [(0, 0), (.192, 0), (.192, .022), (.187, .027), (.004, .027), (0, .022)], .0118, .004)
    cuts = np.maximum.reduce([np.sin(z * 1500 + y * 500) * .0009, z - .046, .008 - z, .0095 - np.abs(x), .002 - y])
    slide = np.maximum(slide, -cuts)
    port = rbox(s, (.010, .024, .088), (.006, .008, .022), .001)
    slide = np.maximum(slide, -port)
    rear = np.maximum(rbox(s, (0, .030, .012), (.0095, .0045, .006), .001),
                      -rbox(s, (0, .0335, .012), (.0026, .0035, .009), .0003))
    front = ext(s, [(.174, .026), (.186, .026), (.182, .0345), (.178, .0345)], .0017, .0005)
    bush = cylz(s, 0, .0145, .1935, .0098, .0035)
    bush = np.maximum(bush, -cylz(s, 0, .0145, .198, .0058, .008))
    plug = cylz(s, 0, .003, .1915, .0055, .0025)
    slide = np.minimum.reduce([slide, rear, front])
    bright = np.minimum(bush, plug)
    frame = ext(q, [(-.004, 0), (.160, 0), (.160, -.012), (.150, -.018), (.056, -.018), (.0, -.016)], .0112, .002)
    grip = ext(q, GRIP, .0125, .004)
    guard = np.maximum(ext(q, [(.048, -.014), (.108, -.016), (.104, -.038), (.092, -.048), (.058, -.048), (.044, -.040)], .0055, .002),
                       -(poly(q[..., 2], q[..., 1], [(.052, -.018), (.098, -.018), (.095, -.036), (.088, -.042), (.060, -.042), (.052, -.036)])))
    beaver = ext(q, [(.008, 0), (-.012, 0), (-.026, -.004), (-.027, -.009), (-.012, -.012), (-.002, -.026), (.008, -.022)], .0085, .002)
    hammer = np.maximum(ext(q, [(.002, -.002), (-.010, .006), (-.022, .022), (-.016, .027), (-.008, .022), (-.006, .014), (.002, .012)], .0042, .0012),
                        -(np.hypot(q[..., 2] + .013, q[..., 1] - .018) - .0042))
    frame = np.minimum.reduce([frame, grip, guard, beaver])
    trig = ext(q, [(.062, -.017), (.070, -.017), (.066, -.028), (.068, -.038), (.063, -.038), (.060, -.028)], .0038, .001)
    safety = ext(q - np.array([-.012, 0, 0]), [(-.002, -.002), (.032, -.004), (.036, -.009), (.014, -.010), (-.002, -.011)], .0024, .001)
    stop = ext(q - np.array([-.012, 0, 0]), [(.068, -.002), (.102, -.003), (.102, -.007), (.080, -.010), (.068, -.008)], .0016, .0008)
    pin = np.hypot(q[..., 2] - .075, q[..., 1] + .006) - .0036
    pin = np.maximum(pin, np.abs(q[..., 0] + .012) - .002)
    steel = np.minimum.reduce([hammer, trig, safety, stop, pin])
    wood = ext(q, WOOD, .0155, .0025)
    screws = 1e9
    for sz, sy in ((.026, -.031), (.008, -.086)):
        sc = np.maximum(np.hypot(q[..., 2] - sz, q[..., 1] - sy) - .0045, np.abs(q[..., 0]) - .0165)
        screws = np.minimum(screws, sc)
    steel = np.minimum(steel, screws)
    m = q - np.array([0, P['mag'], 0])
    mag = ext(m, [(-.026, -.103), (.032, -.110), (.031, -.117), (-.027, -.110)], .0118, .0015)
    if P['mag'] < -.001:
        mag = np.minimum(mag, ext(m, [(-.015, -.035), (.040, -.035), (.024, -.104), (-.022, -.100)], .0085, .001))
    dots = np.minimum.reduce([sph(s, (-.0058, .0315, .0058), .0017), sph(s, (.0058, .0315, .0058), .0017),
                              sph(s, (0, .0325, .1765), .0014)])
    ds = np.stack([slide, frame, dots, mag, wood, np.minimum(bright, steel)], -1)
    return ds.min(-1), ds.argmin(-1), q

def normal(p, P):
    e = .0004
    n = np.stack([scene(p + o, P)[0] - scene(p - o, P)[0] for o in np.eye(3) * e], -1)
    return n / np.maximum(np.linalg.norm(n, axis=-1, keepdims=True), 1e-9)

def pose(yaw=11, pitch=1, roll=-2, sx=488, sy=402, z=.30, back=0, **kw):
    a, b, c = np.radians([yaw, pitch, roll])
    Ry = np.array([[np.cos(a), 0, -np.sin(a)], [0, 1, 0], [np.sin(a), 0, np.cos(a)]])   # muzzle toward centre
    Rx = np.array([[1, 0, 0], [0, np.cos(b), np.sin(b)], [0, -np.sin(b), np.cos(b)]])   # muzzle up
    Rz = np.array([[np.cos(c), -np.sin(c), 0], [np.sin(c), np.cos(c), 0], [0, 0, 1]])
    pos = np.array([(sx - CX) / FOC * z, -(sy - CY) / FOC * z, z - back])
    return dict(R=Ry @ Rx @ Rz, pos=pos, **kw)

def render(P, seed):
    rng = np.random.default_rng(seed)
    w, h = CW * SS, CH * SS
    X, Y = np.meshgrid((X0 + (np.arange(w) + .5) / SS - CX) / FOC, -(Y0 + (np.arange(h) + .5) / SS - CY) / FOC)
    d = np.stack([X, Y, np.ones_like(X)], -1).reshape(-1, 3)
    d /= np.linalg.norm(d, axis=-1, keepdims=True)
    n = len(d)
    t = np.full(n, .18); hit = np.zeros(n, bool); mat = np.zeros(n, int)
    idx = np.arange(n)
    for _ in range(90):
        if not len(idx): break
        dist, m, _q = scene(d[idx] * t[idx, None], P)
        t[idx] += dist * .9
        done = dist < .00018
        hit[idx[done]] = True; mat[idx[done]] = m[done]
        idx = idx[~done & (t[idx] < .7)]
    img = np.zeros((n, 4))
    hi = np.nonzero(hit)[0]
    p = d[hi] * t[hi, None]
    N = normal(p, P)
    q = scene(p, P)[2]
    m = mat[hi]
    unit = lambda v: np.array(v) / np.linalg.norm(v)
    light, fill = unit([-.45, .80, -.35]), unit([-.8, .1, -.3])
    diff = np.clip(N @ light, 0, 1); dif2 = np.clip(N @ fill, 0, 1)
    hv = light - d[hi]; hv /= np.linalg.norm(hv, axis=-1, keepdims=True)
    spec = np.clip((N * hv).sum(-1), 0, 1)
    base = np.array([[.15, .165, .20], [.13, .14, .17], [.93, .93, .9], [.20, .20, .22], [.36, .19, .085], [.34, .35, .38]])[m]
    shin = np.array([28., 24, 8, 24, 14, 30])[m]
    k = np.array([.55, .40, 0, .4, .18, .6])[m]
    col = base * (.40 + .85 * diff + .35 * dif2)[:, None] + (k * spec ** shin)[:, None]
    # sky reflection on top faces and a rim on edges make the blued steel read
    metal = (m != 4) & (m != 2)
    col += (metal * (.13 * np.clip(N[:, 1], 0, 1) + .22 * np.clip(1 + (N * d[hi]).sum(-1), 0, 1) ** 3))[:, None]
    # wood grain and diamond checkering
    wd = m == 4
    zz, yy = q[:, 2], q[:, 1]
    grain = 1 + .16 * np.sin(yy * 260 + 5 * np.sin(zz * 190) + zz * 900)
    check = np.where((np.abs(np.sin((zz + yy) * 1250)) < .35) | (np.abs(np.sin((zz - yy) * 1250)) < .35), .62, 1.08)
    col[wd] *= (grain * check)[wd][:, None]
    col += (rng.random(len(hi)) - .5)[:, None] * .02
    col[m == 2] = base[m == 2]
    img[hi, :3] = np.clip(col, 0, 1); img[hi, 3] = 1
    img = img.reshape(h, w, 4)
    if P['flash']:
        tip = P['pos'] + P['R'] @ np.array([0, .0145, .212])
        px = (CX + FOC * tip[0] / tip[2] - X0) * SS; py = (CY - FOC * tip[1] / tip[2] - Y0) * SS
        gy, gx = np.mgrid[0:h, 0:w]
        dx, dy = (gx - px) / SS, (gy - py) / SS
        r = np.hypot(dx, dy); ang = np.arctan2(dy, dx)
        star = 1 + .5 * np.cos(ang * 5 + .4) + .25 * np.cos(ang * 9)
        glow = np.clip(1 - r / (46 * star), 0, 1) ** 1.4
        core = np.clip(1 - r / 18, 0, 1)
        add = glow[..., None] * np.array([1., .62, .18]) + core[..., None] * np.array([.5, .5, .4])
        a_new = np.clip(np.maximum(img[..., 3], glow * 1.6), 0, 1)
        img[..., :3] = np.clip((img[..., :3] * img[..., 3:] + add) / np.maximum(a_new[..., None], 1e-4), 0, 1)
        img[..., 3] = a_new
    img[..., :3] *= img[..., 3:]
    img = img.reshape(CH, SS, CW, SS, 4).mean((1, 3))
    a = img[..., 3:]
    return np.dstack([np.clip(np.where(a > 1e-4, img[..., :3] / np.maximum(a, 1e-4), 0), 0, 1), a])

# Reload: muzzle up, gun canted to the side so the magazine well and the magazine are in full view.
RL = dict(flash=0, slide=-.040, roll=-55, pitch=35, yaw=5, z=.42, sx=535, sy=372)
FRAMES = [
    pose(slide=0, mag=0, flash=0),
    pose(slide=-.040, mag=0, flash=1, pitch=4, back=.006),
    pose(slide=-.038, mag=0, flash=0, pitch=8, back=.012, sy=395),
    pose(slide=-.016, mag=0, flash=0, pitch=4, back=.006),
    pose(**{**RL, 'mag': -.075}),
    pose(**{**RL, 'mag': -.030}),
    pose(slide=-.040, mag=0, flash=0),
    pose(flash=0, slide=-.040, mag=0, roll=-28, pitch=18, yaw=8, z=.34, sx=500, sy=385),   # 7: halfway into / out of the tilt
    pose(**{**RL, 'mag': -.105}),                                                          # 8: magazine clear of the grip
]
only = [int(sys.argv[3])] if len(sys.argv) > 3 else range(len(FRAMES))
for i in only:
    Image.fromarray((render(FRAMES[i], i) * 255 + .5).astype(np.uint8), 'RGBA').save(os.path.join(OUT, f'pistol_{i:02d}.png'))
    print('frame', i, flush=True)
