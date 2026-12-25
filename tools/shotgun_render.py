#!/usr/bin/env python3
"""Renders the first-person lupara (sawn-off hammerless side-by-side; original model, no markings, no hand).

Usage: python3 tools/shotgun_render.py OUT_DIR ASSET_DIR [FRAME...]
Writes OUT_DIR/sg_NN.png and, when all frames are rendered, ASSET_DIR/shotgun.sg (same layout as pistol.ps).
Frames: 0-2 closed (2, 1, 0 shells left; they look the same), 3 half broken open with shells, 4 open with shells,
5 open with empty chambers, 6 the two shells alone (seated place), 7 one shell alone, 8 the whole gun, far enough to fit (the throw),
9 half broken open with empty chambers (closing before the throw).
"""
import sys, os, struct
import numpy as np
from PIL import Image

OUT, ASSETS = sys.argv[1], sys.argv[2]
X0, Y0, CW, CH, SS = 272, 150, 384, 394, 3          # same screen canvas as the pistol
FOC, CX, CY = 620.0, 320.0, 200.0
HINGE = np.array([0, -.030, .022])                  # the barrels swing about this (x axis)
BX, BR, CR, MUZ = .0122, .0122, .0094, .235         # barrel offset, radius, chamber radius, barrel length


def length(*a):
    return np.sqrt(sum(v * v for v in a))


def noise(x, y, z):
    """Smooth value noise, 0..1."""
    p = [np.asarray(v, np.float64) for v in np.broadcast_arrays(x, y, z)]
    i = [np.floor(v).astype(np.int64) for v in p]
    w = [(v - k) ** 2 * (3 - 2 * (v - k)) for v, k in zip(p, i)]
    out = 0
    for c in range(8):
        o = (c & 1, c >> 1 & 1, c >> 2)
        h = (i[0] + o[0]) * 374761393 + (i[1] + o[1]) * 668265263 + (i[2] + o[2]) * 1440662683
        h = (h ^ (h >> 13)) * 1274126177
        k = 1.0
        for a in range(3):
            k = k * (w[a] if o[a] else 1 - w[a])
        out = out + k * (((h ^ (h >> 16)) & 1023) / 1023.0)
    return out


def mixc(a, b, t):
    t = np.clip(t, 0, 1)[:, None]
    return a * (1 - t) + np.array(b) * t


def walnut(q, b):
    """Dark oiled walnut with flowing grain, open pores and cut checkering. Millimetres."""
    fore = b[:, 2] > .012
    x = q[:, 0] * 1000
    z = np.where(fore, b[:, 2], q[:, 2]) * 1000
    y = np.where(fore, b[:, 1], q[:, 1]) * 1000
    ang = np.where(fore, 0.0, np.radians(38) * np.clip((-z - 50) / 40, 0, 1))      # the grain follows the grip down
    u = z * np.cos(ang) + y * np.sin(ang)
    v = -z * np.sin(ang) + y * np.cos(ang)
    warp = noise(u * .035, v * .11, x * .09) * 7 + noise(u * .11, v * .3, x * .2) * 2
    ring = .5 + .5 * np.sin((v + x * .45) * 1.25 + warp * 2.1)
    base = np.tile([.125, .060, .032], (len(x), 1))
    base = mixc(base, [.225, .103, .046], (noise(u * .03, v * .16, x * .1) - .42) * 2.6)    # warm figure
    base = mixc(base, [.040, .021, .013], ring ** 4 * .7)                                  # dark grain lines
    pore = noise(u * .22, v * 1.5, x * 1.5)
    base *= (1 - .45 * np.clip((pore - .62) * 5, 0, 1))[:, None]
    # checkering panels: diamonds with a border line
    d_fore = np.maximum.reduce([np.abs(z - 84) - 33, np.abs(y + 21) - 8.5])
    d_grip = np.maximum(np.abs((z + 94) * .72 + (y + 36) * .69) - 21, np.abs((z + 94) * -.69 + (y + 36) * .72) - 11)
    d = np.where(fore, d_fore, d_grip)
    a1, a2 = (u + v * 1.7 + x * 1.7) / 4.6, (u - v * 1.7 - x * 1.7) / 4.6
    groove = np.maximum(np.abs(a1 - np.floor(a1) - .5), np.abs(a2 - np.floor(a2) - .5))
    chk = d < 0
    base[chk] *= (np.where(groove > .37, .38, 1.22 - groove * .5))[chk][:, None]
    base[np.abs(d) < .9] *= .4
    return base


def steel(col, m, q, b):
    """Brushed streaks on the barrels, engraving and screws on the action."""
    br = m == 0
    ang = np.arctan2(b[:, 1], np.abs(b[:, 0]) - BX)
    streak = noise(ang * 16, b[:, 2] * 45, b[:, 0] > 0) - .5
    stain = noise(b[:, 0] * 190, b[:, 1] * 190, b[:, 2] * 55) - .5
    col[br] *= (1 + .20 * streak + .16 * stain)[br][:, None]
    band = br & ((np.abs(b[:, 2] - .019) < .0007) | (np.abs(b[:, 2] - .024) < .0005))
    col[band] *= .45
    side = (m == 1) & (np.abs(q[:, 0]) > .0195)
    z, y = q[:, 2] * 1000, q[:, 1] * 1000
    d = np.maximum(np.abs(z + 24) - 21, np.abs(y + 15) - 14)                   # engraved panel
    sw = noise(z * .17, y * .17, q[:, 0] > 0) * 5
    cut = side & (((d < -2) & (np.abs(sw - np.floor(sw) - .5) < .09)) | (np.abs(d) < .7) | (np.abs(d + 2) < .4))
    col[cut] *= .58
    for sz, sy, r, a in ((10., -24., 3.6, .5), (-30., -30., 3.0, -.8), (-48., -6., 2.6, 1.2)):
        rr = np.hypot(z - sz, y - sy)
        on = (m == 1) & (np.abs(q[:, 0]) > .017) & (rr < r + .8)
        col[on & (rr < r)] *= 1.18
        col[on & (rr >= r - .2)] *= .35
        col[on & (rr < r) & (np.abs((z - sz) * np.sin(a) - (y - sy) * np.cos(a)) < .6)] *= .28
    return col


def cylz(p, x, y, z0, z1, r):
    d = np.hypot(p[..., 0] - x, p[..., 1] - y) - r
    a = np.abs(p[..., 2] - (z0 + z1) / 2) - (z1 - z0) / 2
    return np.minimum(np.maximum(d, a), 0) + length(np.maximum(d, 0), np.maximum(a, 0))


def poly(a, b, pts):
    d = np.full(a.shape, 1e9); inside = np.zeros(a.shape, bool)
    for (x1, y1), (x2, y2) in zip(pts, pts[1:] + pts[:1]):
        ex, ey, wx, wy = x2 - x1, y2 - y1, a - x1, b - y1
        h = np.clip((wx * ex + wy * ey) / (ex * ex + ey * ey), 0, 1)
        d = np.minimum(d, (wx - ex * h) ** 2 + (wy - ey * h) ** 2)
        if ey:
            inside ^= ((y1 > b) != (y2 > b)) & (a < x1 + ex * (b - y1) / ey)
    return np.where(inside, -1, 1) * np.sqrt(d)


def ext(p, pts, half, r=.002, x=0.0):
    """Side profile in (z, y), extruded to +-half around x, rounded edges."""
    u = poly(p[..., 2], p[..., 1], pts) + r
    v = np.abs(p[..., 0] - x) - half + r
    return np.minimum(np.maximum(u, v), 0) + length(np.maximum(u, 0), np.maximum(v, 0)) - r


def scene(p, P):
    q = (p - P['pos']) @ P['R']
    none = np.full(q.shape[:-1], 1e9)
    a = np.radians(P.get('brk', 0))                  # barrel coordinates: undo the break
    d = q - HINGE
    c, s = np.cos(a), np.sin(a)
    b = np.stack([d[..., 0], d[..., 1] * c + d[..., 2] * s, -d[..., 1] * s + d[..., 2] * c], -1) + HINGE
    x, y, z = q[..., 0], q[..., 1], q[..., 2]
    # barrels, rib, bead, under-rib and forend
    tubes = np.minimum(cylz(b, -BX, 0, .001, MUZ, BR), cylz(b, BX, 0, .001, MUZ, BR))
    rib = ext(b, [(.001, .002), (MUZ - .002, .002), (MUZ - .002, .0095), (.001, .0122)], .0062, .001)
    under = ext(b, [(.001, -.002), (MUZ - .004, -.002), (MUZ - .004, -.011), (.001, -.012)], .006, .001)
    barrel = np.minimum.reduce([tubes, rib, under])
    bore = np.minimum(np.minimum(cylz(b, -BX, 0, -.01, .072, CR), cylz(b, BX, 0, -.01, .072, CR)),
                      np.minimum(cylz(b, -BX, 0, MUZ - .04, MUZ + .02, CR), cylz(b, BX, 0, MUZ - .04, MUZ + .02, CR)))
    lip = np.minimum(cylz(b, -BX, 0, -.001, .0035, CR + .0014), cylz(b, BX, 0, -.001, .0035, CR + .0014))
    barrel = np.maximum(np.maximum(barrel, -bore), -lip)
    bead = length(b[..., 0], b[..., 1] - .0118, b[..., 2] - MUZ + .008) - .0026
    fore = ext(b, [(.030, -.008), (.128, -.008), (.134, -.017), (.122, -.029), (.070, -.033), (.030, -.031)], .0232, .009)
    fore = np.maximum(fore, -tubes + .0004)
    iron = ext(b, [(.022, -.022), (.034, -.022), (.034, -.034), (.022, -.036)], .016, .002)
    # action body, standing breech, strap
    recv = ext(q, [(-.052, .006), (-.004, .009), (-.002, -.014), (.040, -.018), (.040, -.033), (.022, -.042), (-.058, -.038), (-.062, -.010)], .0238, .006)
    for sx in (-BX, BX):
        ball = length(x - sx, y + .001, z + .010) - .0124
        recv = np.minimum(recv, np.maximum(ball, z + .0012))
    recv = np.maximum(recv, -(length(x, y - .016, (z + .006) * .9) - .0085))
    tang = ext(q, [(-.092, -.004), (-.050, .006), (-.050, -.012), (-.092, -.014)], .0085, .002)
    lever = np.minimum(ext(q, [(-.070, .006), (-.050, .0105), (-.014, .012), (-.012, .007), (-.050, .004), (-.072, .001)], .0046, .0015),
                       np.maximum(length(x * .8, z + .068) - .0068, np.abs(y - .006) - .0035))
    # grip, guard, triggers
    grip = ext(q, [(-.054, .000), (-.080, -.006), (-.112, -.022), (-.142, -.054), (-.170, -.104), (-.160, -.118), (-.132, -.116),
                   (-.114, -.080), (-.092, -.052), (-.066, -.040), (-.050, -.036)], .0165, .012)
    cap = ext(q, [(-.174, -.104), (-.158, -.124), (-.129, -.120), (-.132, -.110), (-.160, -.112), (-.168, -.100)], .0165, .004)
    guard = np.maximum(ext(q, [(-.068, -.036), (.004, -.038), (-.004, -.060), (-.020, -.070), (-.050, -.068), (-.066, -.050)], .0055, .002),
                       -poly(q[..., 2], q[..., 1], [(-.060, -.040), (-.006, -.042), (-.012, -.056), (-.024, -.063), (-.046, -.062), (-.058, -.048)]))
    trig = np.minimum(ext(q, [(-.022, -.038), (-.016, -.038), (-.022, -.050), (-.018, -.058), (-.023, -.058), (-.028, -.048)], .002, .001, -.004),
                      ext(q, [(-.042, -.038), (-.036, -.038), (-.042, -.050), (-.038, -.058), (-.043, -.058), (-.048, -.048)], .002, .001, .004))
    brass = hull = none
    if P.get('shells'):
        e = b - np.array([0, 0, P.get('out', 0)])
        for sx in ((-BX, BX) if P.get('part') != 'one' else (-BX,)):
            br = np.minimum(cylz(e, sx, 0, -.0022, .0012, CR + .0012), cylz(e, sx, 0, -.0022, .015, CR - .0003))
            br = np.maximum(br, -np.maximum(np.abs(np.hypot(e[..., 0] - sx, e[..., 1]) - .0034) - .0006, e[..., 2] + .0012))   # primer ring
            brass = np.minimum(brass, br)
            hull = np.minimum(hull, cylz(e, sx, 0, .015, .062, CR - .0004))
    ds = [barrel, recv, bead, np.minimum(fore, grip), np.minimum.reduce([tang, lever, guard, trig, cap, iron]), brass, hull]
    if P.get('part') in ('shells', 'one'):
        ds = [none] * 5 + [brass, hull]
    ds = np.stack(ds, -1)
    return ds.min(-1), ds.argmin(-1), q, b


def pose(yaw=2, pitch=3, roll=-4, sx=486, sy=372, z=.34, **kw):
    a, b, c = np.radians([yaw, pitch, roll])
    Ry = np.array([[np.cos(a), 0, -np.sin(a)], [0, 1, 0], [np.sin(a), 0, np.cos(a)]])
    Rx = np.array([[1, 0, 0], [0, np.cos(b), np.sin(b)], [0, -np.sin(b), np.cos(b)]])
    Rz = np.array([[np.cos(c), -np.sin(c), 0], [np.sin(c), np.cos(c), 0], [0, 0, 1]])
    pos = np.array([(sx - CX) / FOC * z, -(sy - CY) / FOC * z, z])
    return dict(R=Ry @ Rx @ Rz, pos=pos, **kw)


RL = dict(yaw=5, pitch=19, roll=-24, sx=520, sy=352, z=.40, down=3)
FRAMES = [
    pose(down=0), pose(down=1), pose(down=3),
    pose(yaw=4, pitch=10, roll=-14, sx=500, sy=360, down=3, brk=20, shells=1),
    pose(**RL, brk=40, shells=1), pose(**RL, brk=40),
    pose(**RL, brk=40, shells=1, part='shells'), pose(**RL, brk=40, shells=1, part='one'),
    pose(yaw=68, pitch=8, roll=-8, sx=478, sy=345, z=.80, down=3),
    pose(yaw=4, pitch=10, roll=-14, sx=500, sy=360, down=3, brk=20),       # 9: half open, empty
]


def prj(P, v):
    t = P['pos'] + P['R'] @ np.array(v)
    return np.array([CX + FOC * t[0] / t[2] - X0, CY - FOC * t[1] / t[2] - Y0])


def muzzle(P):
    a, b = prj(P, [0, 0, MUZ + .004]), prj(P, [0, 0, MUZ + .05])
    return a, (b - a) / np.linalg.norm(b - a)


def render(P, seed):
    rng = np.random.default_rng(seed)
    w, h = CW * SS, CH * SS
    X, Y = np.meshgrid((X0 + (np.arange(w) + .5) / SS - CX) / FOC, -(Y0 + (np.arange(h) + .5) / SS - CY) / FOC)
    d = np.stack([X, Y, np.ones_like(X)], -1).reshape(-1, 3)
    d /= np.linalg.norm(d, axis=-1, keepdims=True)
    n = len(d)
    t = np.full(n, .08); hit = np.zeros(n, bool); mat = np.zeros(n, int); idx = np.arange(n)
    for _ in range(110):
        if not len(idx): break
        dist, m = scene(d[idx] * t[idx, None], P)[:2]
        t[idx] += dist * .85
        done = dist < .00018
        hit[idx[done]] = True; mat[idx[done]] = m[done]
        idx = idx[~done & (t[idx] < 1.1)]
    hi = np.nonzero(hit)[0]
    p = d[hi] * t[hi, None]; m = mat[hi]
    N = np.stack([scene(p + o, P)[0] - scene(p - o, P)[0] for o in np.eye(3) * .0004], -1)
    N /= np.maximum(np.linalg.norm(N, axis=-1, keepdims=True), 1e-9)
    q, b = scene(p, P)[2:]
    unit = lambda v: np.array(v) / np.linalg.norm(v)
    Lk, Lf = unit([-.45, .80, -.35]), unit([-.8, .1, -.3])
    sh = np.ones(len(hi)); tt = np.full(len(hi), .003)
    for _ in range(16):
        dd = scene(p + N * .0012 + Lk * tt[:, None], P)[0]
        sh = np.minimum(sh, 9 * dd / tt); tt += np.clip(dd, .0018, .02)
    sh = np.clip(sh, 0, 1)
    occ = sum((.0035 * i - np.clip(scene(p + N * .0035 * i, P)[0], -.01, .0035 * i)) / (.0035 * i) / 1.5 ** i for i in range(1, 6))
    ao = np.clip(1 - .55 * occ, 0, 1)
    wear = np.clip((scene(p - N * .0007, P)[0] + .0007) / .00035, 0, 1) ** 1.5
    diff, fill = np.clip(N @ Lk, 0, 1), np.clip(N @ Lf, 0, 1)
    hv = Lk - d[hi]; hv /= np.linalg.norm(hv, axis=-1, keepdims=True)
    ndh = np.clip((N * hv).sum(-1), 0, 1); ndv = np.clip(-(N * d[hi]).sum(-1), 0, 1)
    Rv = d[hi] - 2 * (d[hi] * N).sum(-1, keepdims=True) * N
    up = Rv[:, 1]; mg = np.clip(Rv @ Lk, 0, 1)
    env = np.array([.03, .04, .06]) + np.outer(np.clip(up, 0, 1) ** .7, [.09, .12, .19]) + np.outer(np.exp(-(up / .35) ** 2), [.11, .12, .17]) + np.outer(mg ** 7 * sh, [.22, .24, .28])
    #                 barrel            action            bead            wood (walnut())  steel            brass            red hull
    BASE = np.array([[.46, .475, .50], [.31, .30, .285], [.8, .65, .3], [.2, .1, .05], [.25, .245, .25], [.80, .60, .22], [.66, .07, .045]])
    DIF = np.array([.46, .62, .9, 1.0, .65, .80, 1.0]); F0 = np.array([.72, .58, .4, .045, .50, .55, .06])
    SHN = np.array([70., 40., 40., 34., 55., 40., 20.]); KS = np.array([.95, .65, .5, .30, .65, .75, .25])
    base = BASE[m].copy()
    Q = q * 1000.
    bl = np.sin(Q[:, 2] * .21 + np.sin(Q[:, 1] * .17) * 2) * np.sin(Q[:, 1] * .29 - Q[:, 0] * .23)         # mottled case hardening and patina
    base[m == 1] *= 1 + np.outer(bl[m == 1], [.10, .04, -.08])
    base[m == 3] = walnut(q[m == 3], b[m == 3])
    amb = (.20 + .24 * np.clip(N[:, 1] * .5 + .5, 0, 1)) * ao
    light = amb[:, None] * np.array([.85, .9, 1.02]) + (1.4 * diff * sh)[:, None] * np.array([1.0, .97, .92]) + (.4 * fill * (.5 + .5 * ao))[:, None] * np.array([.8, .87, 1.0])
    col = base * DIF[m, None] * light
    fres = F0[m] + (1 - F0[m]) * (1 - ndv) ** 5
    tint = np.where((m >= 5)[:, None], base * 1.6, np.array([.95, .97, 1.03]))
    strip = np.exp(-((up - .55) / .16) ** 2) * .55 + np.exp(-((up + .05) / .07) ** 2) * .22 + mg ** 14 * sh * .5
    env = env + np.where((m <= 1)[:, None], np.outer(strip * np.where(m == 0, 1.0, .4), [.82, .86, .95]), 0)
    col += env * (fres * (.35 + .65 * ao))[:, None] * tint
    col += (KS[m] * ndh ** SHN[m] * sh * (.4 + .6 * ao))[:, None] * np.array([1.0, .96, .90])
    edge = (wear * ((m == 0) | (m == 1)) * .5 * (.4 + .6 * np.clip(diff + .3, 0, 1)))[:, None]
    col = col * (1 - edge) + np.array([.56, .54, .50]) * (.35 + .65 * np.clip(diff * sh + .25, 0, 1))[:, None] * edge
    col = steel(col, m, q, b)
    inside = (np.minimum(np.hypot(b[:, 0] - BX, b[:, 1]), np.hypot(b[:, 0] + BX, b[:, 1])) < CR + .0012) & (m == 0)
    col[inside] *= np.clip(.55 - b[inside, 2:3] * 9, .06, .55)                                             # dark chambers and bores
    col += (rng.random(len(hi)) - .5)[:, None] * .022
    col = np.clip(col / (1 + .35 * col) * 1.28, 0, 1)
    img = np.zeros((n, 4)); img[hi, :3] = col; img[hi, 3] = 1
    img[hi, :3] *= 1
    img = img.reshape(CH, SS, CW, SS, 4).mean((1, 3))
    a = img[..., 3:]
    return np.dstack([np.clip(np.where(a > 1e-4, img[..., :3] / np.maximum(a, 1e-4), 0), 0, 1), a])


os.makedirs(OUT, exist_ok=True)
only = [int(v) for v in sys.argv[3:]] or range(len(FRAMES))
for i in only:
    Image.fromarray((render(FRAMES[i], i) * 255 + .5).astype(np.uint8), 'RGBA').save(f'{OUT}/sg_{i:02d}.png')
    print('frame', i, flush=True)
for i, P in enumerate(FRAMES):
    a, v = muzzle(P)
    print('    {%.1ff, %.1ff, %.3ff, %.3ff},' % (a[0], a[1], v[0], v[1]))
mid = [-.0, -.012, .02]
def breech(P, x):
    a = np.radians(P.get('brk', 0)); c, s = np.cos(a), np.sin(a)
    d = np.array([x, 0, 0]) - HINGE
    return prj(P, HINGE + [d[0], d[1] * c - d[2] * s, d[1] * s + d[2] * c])


for i in (3, 4):
    print('breech', i, breech(FRAMES[i], -BX), breech(FRAMES[i], BX))
print('toss pivot', prj(FRAMES[8], mid), 'rest', prj(FRAMES[2], mid), 'scale', (FRAMES[8]['pos'] + FRAMES[8]['R'] @ mid)[2] / (FRAMES[2]['pos'] + FRAMES[2]['R'] @ mid)[2])
if len(only) == len(FRAMES):
    KEY, out = 0xF81F, []
    for i in only:
        a = np.asarray(Image.open(f'{OUT}/sg_{i:02d}.png'), np.float32) / 255
        r, g, bb = [(a[..., k] * s + .5).astype(np.uint16) for k, s in ((0, 31), (1, 63), (2, 31))]
        px = (r << 11) | (g << 5) | bb
        px = np.where(px == KEY, KEY ^ 1, px)
        out.append(np.where(a[..., 3] >= .5, px, KEY).astype('<u2'))
    with open(f'{ASSETS}/shotgun.sg', 'wb') as f:
        f.write(b'PS01' + struct.pack('<3H', len(out), CW, CH))
        for fr in out: f.write(fr.tobytes())
