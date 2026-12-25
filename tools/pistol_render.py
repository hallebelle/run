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
# materials: 0 slide, 1 frame, 2 dots, 3 magazine, 4 wood, 5 bright steel, 6 polymer, 7 brass, 8 copper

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
    barrel = cylz(q, 0, .0145, .1745, .0055, .0240)          # 0.43: the barrel belongs to the frame, so it stays put and sticks out in front of a slide that is back (tip at z .1985)
    bright = np.minimum.reduce([bush, plug, barrel])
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
    # 0.66: magazine after a product photo: feed lips, ribs, catch slot, three witness holes, polymer base plate, hollow points
    m = q - np.array([0, P['mag'], 0])
    mx, my, mz = m[..., 0], m[..., 1], m[..., 2]
    u = mz - .18 * (my + .07)                                  # across the magazine, following the rake of the grip
    base = ext(m, [(-.022, -.1015), (.022, -.1055), (.0214, -.113), (-.0226, -.109)], .0088, .0012)     # 0.67: flush with the body
    base = np.maximum(base, -np.maximum(np.abs(my + .1055 + .09 * mz) - .0005, .0076 - np.abs(mx)))
    mag = brass = copper = np.full(mx.shape, 1e9)
    if P['mag'] < -.001:
        mag = ext(m, [(-.0065, -.0145), (.012, -.015), (.021, -.019), (.025, -.029), (.0355, -.031), (.022, -.106), (-.022, -.102)], .0082, .0022)
        mag = np.maximum(mag, -rbox(m, (0, -.014, .006), (.0046, .009, .032), .002))           # open top between the lips
        rib = np.maximum.reduce([np.abs(u + .011) - .0011, .0075 - np.abs(mx), my + .022])            # long rear rib
        rib = np.minimum(rib, np.maximum.reduce([np.abs(u - .0095) - .0015 * np.clip((-my - .030) / .012, .2, 1), .0075 - np.abs(mx), my + .030, -.066 - my]))
        slot = rbox(np.stack([mx, my, u], -1), (0, -.040, .017), (.02, .0026, .0052), .0018)
        holes = 1e9
        for hy in (-.047, -.067, -.089):
            holes = np.minimum(holes, rbox(np.stack([mx, my, u], -1), (0, hy, -.001), (.02, .0025, .0044), .0024))
        mag = np.maximum.reduce([mag, -rib, -slot, -holes])
        if P.get('loaded'):
            brass = np.maximum(holes + .0002, np.abs(mx) - .0071)                              # cartridges seen through the holes
            for cy, cz in ((-.0142, .0055), (-.0238, .0075)):
                case = np.maximum(np.hypot(mx, my - cy) - .0050, np.abs(mz - cz) - .0120)
                case = np.maximum(case, -np.maximum(np.abs(mz - cz + .0095) - .0007, .0043 - np.hypot(mx, my - cy)))
                nose = (np.sqrt((mx / .0046) ** 2 + ((my - cy) / .0046) ** 2 + ((mz - cz - .0120) / .0175) ** 2) - 1) * .0046
                nose = np.maximum.reduce([nose, cz + .0120 - mz, mz - cz - .0270])
                nose = np.maximum(nose, -sph(m, (0, cy, cz + .0280), .0028))                   # hollow point
                brass = np.minimum(brass, case); copper = np.minimum(copper, nose)
    dots = np.minimum.reduce([sph(s, (-.0058, .0315, .0058), .0017), sph(s, (.0058, .0315, .0058), .0017),
                              sph(s, (0, .0325, .1765), .0014)])
    # 0.86: the gun without its magazine, and the magazine alone, so the game can move them apart
    if P.get('part') == 'gun':
        mag = base = brass = copper = np.full(mx.shape, 1e9)
    elif P.get('part') == 'mag':
        slide = frame = dots = wood = bright = steel = np.full(mx.shape, 1e9)
    ds = np.stack([slide, frame, dots, mag, wood, np.minimum(bright, steel), base, brass, copper], -1)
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
    # 0.59: physically-minded shading. Key light (cool moon), fill, rim from behind; soft self-shadows, ambient occlusion,
    # a night-sky reflection on the metal (Fresnel), edge wear on the blued steel, wood with a varnish sheen.
    Lk, Lf, Lr = unit([-.45, .80, -.35]), unit([-.8, .1, -.3]), unit([.55, .35, .75])
    pn = p + N * .0012
    sh = np.ones(len(hi)); tt = np.full(len(hi), .003)                       # soft shadow toward the key light
    for _ in range(16):
        dd = scene(pn + Lk * tt[:, None], P)[0]
        sh = np.minimum(sh, 9 * dd / tt)
        tt += np.clip(dd, .0018, .02)
    sh = np.clip(sh, 0, 1); sh = sh * sh * (3 - 2 * sh)
    occ = np.zeros(len(hi))                                                  # ambient occlusion along the normal
    for i in range(1, 6):
        hh = .0035 * i
        occ += (hh - np.clip(scene(p + N * hh, P)[0], -.01, hh)) / hh / (1.5 ** i)
    ao = np.clip(1 - .55 * occ, 0, 1)
    wear = np.clip((scene(p - N * .0007, P)[0] + .0007) / .00035, 0, 1) ** 1.5      # near a convex edge: bare steel shows
    diff = np.clip(N @ Lk, 0, 1); dif2 = np.clip(N @ Lf, 0, 1); rim = np.clip(N @ Lr, 0, 1) ** 2
    hv = Lk - d[hi]; hv /= np.linalg.norm(hv, axis=-1, keepdims=True)
    ndh = np.clip((N * hv).sum(-1), 0, 1)
    ndv = np.clip(-(N * d[hi]).sum(-1), 0, 1)
    Rv = d[hi] - 2 * (d[hi] * N).sum(-1, keepdims=True) * N                   # mirror direction: what the steel reflects
    up = Rv[:, 1]
    horizon = np.exp(-(up / .35) ** 2)
    sky = np.array([.035, .05, .10]) + np.outer(np.clip(up, 0, 1) ** .7, [.07, .10, .18]) + np.outer(horizon * (Rv[:, 2] > -.2), [.12, .14, .19])
    gnd = np.array([.020, .022, .028]) + np.outer(np.clip(1 + up * 2.5, 0, 1), [.03, .035, .045])
    envc = np.where(up[:, None] > 0, sky, gnd)
    mg = np.clip(Rv @ Lk, 0, 1)
    envc = envc + np.outer(mg ** 7, [.22, .25, .30]) * sh[:, None] + np.outer(mg ** 70, [1.2, 1.25, 1.35]) * sh[:, None]
    # per material: base colour, diffuse weight, F0 (mirror strength), shininess of the key highlight, its strength
    BASE = np.array([[.150, .162, .200], [.135, .146, .185], [.93, .93, .90], [.120, .126, .136], [.30, .150, .060], [.42, .43, .46], [.045, .046, .050], [.72, .52, .17], [.66, .31, .16]])
    DIF = np.array([.80, .80, 1.0, .85, 1.0, .55, .9, .75, .75])
    F0 = np.array([.50, .46, .0, .22, .05, .66, .07, .50, .45])
    SHN = np.array([55., 45., 8., 22., 40., 70., 16., 45., 30.])
    KS = np.array([.50, .45, .0, .18, .34, .75, .12, .65, .45])
    base, dw, f0, shn, ks = BASE[m], DIF[m, None], F0[m], SHN[m], KS[m]
    X3 = q * 1000.
    mott = 1 + .10 * np.sin(X3[:, 2] * .9 + X3[:, 1] * .5) * np.sin(X3[:, 1] * 1.3 - X3[:, 0] * .7)      # slow sheen variation of the bluing
    fine = (rng.random(len(hi)) - .5)                                                                  # grain of the finish
    blued = (m == 0) | (m == 1)
    amb = (.16 + .22 * np.clip(N[:, 1] * .5 + .5, 0, 1)) * ao
    light = (amb[:, None] * np.array([.80, .88, 1.05]) + (1.45 * diff * sh)[:, None] * np.array([1.0, .98, .94])
             + (.38 * dif2 * (.5 + .5 * ao))[:, None] * np.array([.75, .85, 1.05]) + (.30 * rim * ao)[:, None] * np.array([.7, .8, 1.0]))
    col = base * dw * light * mott[:, None]
    fres = f0 + (1 - f0) * (1 - ndv) ** 5
    gl = (.80 + .20 * np.sin(X3[:, 2] * .35 + 1) * np.sin(X3[:, 0] * .8)) * (1 - .03 * fine * blued)
    col += envc * (fres * gl * (.35 + .65 * ao) * (1.0 - .35 * (m == 3)))[:, None] * np.where(m[:, None] == 4, np.array([1.0, .9, .8]), np.where(m[:, None] >= 7, base * 1.6, np.array([.93, .97, 1.06])))
    col += (ks * ndh ** shn * sh * (.4 + .6 * ao))[:, None] * np.array([1.0, .98, .95])
    edge = (wear * blued * .55 * (.4 + .6 * np.clip(diff + .5 * rim + .3, 0, 1)))[:, None]                # worn bright edges
    col = col * (1 - edge) + np.array([.55, .56, .58]) * (.35 + .65 * np.clip(diff * sh + .35 * rim + .25, 0, 1))[:, None] * edge
    # wood: grain, checkering, oil sheen
    wd = m == 4
    zz, yy = q[:, 2], q[:, 1]
    grain = 1 + .16 * np.sin(yy * 260 + 5 * np.sin(zz * 190) + zz * 900) + .06 * np.sin(yy * 70 + zz * 310)
    check = np.where((np.abs(np.sin((zz + yy) * 1250)) < .35) | (np.abs(np.sin((zz - yy) * 1250)) < .35), .55, 1.08)
    col[wd] *= (grain * check)[wd][:, None]
    col += (rng.random(len(hi)) - .5)[:, None] * .015
    col[m == 2] = (base[m == 2] * (.55 + .45 * ao[m == 2])[:, None])
    col = col / (1 + .35 * col)                                                                    # soft shoulder: highlights roll off instead of clipping
    col = np.clip(col * 1.25, 0, 1) ** (1 / 1.05)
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
    pose(slide=-.040, mag=0, flash=0, pitch=4, back=.006),   # 0.43: no baked flash, the game draws it at the muzzle
    pose(slide=-.038, mag=0, flash=0, pitch=8, back=.012, sy=395),
    pose(slide=-.016, mag=0, flash=0, pitch=4, back=.006),
    pose(**{**RL, 'mag': -.075}),
    pose(**{**RL, 'mag': -.030}),
    pose(slide=-.040, mag=0, flash=0),
    pose(flash=0, slide=-.040, mag=0, roll=-28, pitch=18, yaw=8, z=.34, sx=500, sy=385),   # 7: halfway into / out of the tilt
    pose(**{**RL, 'mag': -.105}),                                                          # 8: magazine clear of the grip
]
MUZZLE_Z = .2035            # a little in front of the barrel tip: where the flash starts
FRAMES += [dict(FRAMES[k], loaded=1) for k in (4, 5, 8)]   # 9-11: the loaded magazine (4, 5, 8 are empty)
FRAMES += [pose(**{**RL, 'mag': 0, 'part': 'gun'}),                              # 12: reload pose, no magazine
           pose(**{**RL, 'mag': -.002, 'part': 'mag'}),                          # 13: the empty magazine alone, at its seated place
           pose(**{**RL, 'mag': -.002, 'part': 'mag', 'loaded': 1})]             # 14: the loaded one
if '--axis' in sys.argv:            # screen travel (sprite pixels) of the magazine per metre pulled out of the grip
    P = FRAMES[12]
    a, b = (P['pos'] + P['R'] @ np.array([0, y, .02]) for y in (-.06, -.16))
    pa, pb = (np.array([FOC * t[0] / t[2], -FOC * t[1] / t[2]]) for t in (a, b))
    print((pb - pa) / .1); sys.exit()

def muzzle(P):
    """Screen position (in the sprite) of the muzzle and the unit vector the barrel points along on screen."""
    def prj(z):
        t = P['pos'] + P['R'] @ np.array([0, .0145, z])
        return np.array([CX + FOC * t[0] / t[2] - X0, CY - FOC * t[1] / t[2] - Y0])
    a, b = prj(MUZZLE_Z), prj(MUZZLE_Z + .05)
    v = b - a
    return a, v / np.linalg.norm(v)
if '--port' in sys.argv:            # where the Skorpion's cases leave: the top of the receiver
    t = FRAMES[1]['pos'] + FRAMES[1]['R'] @ np.array([0, .033, .100])
    print(CX + FOC * t[0] / t[2] - X0, CY - FOC * t[1] / t[2] - Y0); sys.exit()
if '--muzzle' in sys.argv:
    for i, P in enumerate(FRAMES):
        a, v = muzzle(P)
        print('frame %d  muzzle %.1f %.1f  dir %.3f %.3f' % (i, a[0], a[1], v[0], v[1]))
    sys.exit()
only = [int(sys.argv[3])] if len(sys.argv) > 3 and sys.argv[3].isdigit() else range(len(FRAMES))
for i in only:
    Image.fromarray((render(FRAMES[i], i) * 255 + .5).astype(np.uint8), 'RGBA').save(os.path.join(OUT, f'pistol_{i:02d}.png'))
    print('frame', i, flush=True)
