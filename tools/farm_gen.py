#!/usr/bin/env python3
"""Round hay bales, a tractor and a scarecrow -> assets/bales.zs, tractor.zs, scarecrow.zs.
Original models, ray-marched as signed distance fields (numpy + Pillow). Usage: farm_gen.py assets [preview_dir]"""
import os, struct, sys
import numpy as np
from PIL import Image

S, LV = 2, 4                       # supersample, mip levels
MOON = np.array([.55, .65, .52]); MOON /= np.linalg.norm(MOON)

def noise(p, f, seed=0):
    q = p * f
    i = np.floor(q).astype(np.int64); t = q - i; t = t * t * (3 - 2 * t)
    def h(dx, dy, dz):
        n = (i[:, 0] + dx) * 374761393 + (i[:, 1] + dy) * 668265263 + (i[:, 2] + dz) * 2147483647 + seed * 1013
        n = (n ^ (n >> 13)) * 1274126177
        return ((n ^ (n >> 16)) & 1023) / 1023.0
    x, y, z = t[:, 0], t[:, 1], t[:, 2]
    a = h(0,0,0)*(1-x)+h(1,0,0)*x; b = h(0,1,0)*(1-x)+h(1,1,0)*x
    c = h(0,0,1)*(1-x)+h(1,0,1)*x; d = h(0,1,1)*(1-x)+h(1,1,1)*x
    return (a*(1-y)+b*y)*(1-z) + (c*(1-y)+d*y)*z

# ---- distance primitives (p: N x 3; x right, y up, z toward the viewer) ----
def length(v): return np.sqrt((v * v).sum(1))
def box(p, c, h, r=0.0):
    q = np.abs(p - c) - (np.array(h) - r)
    return length(np.maximum(q, 0)) + np.minimum(q.max(1), 0) - r
def capsule(p, a, b, ra, rb=None):
    a, b = np.array(a, float), np.array(b, float); rb = ra if rb is None else rb
    ab = b - a; t = np.clip((p - a) @ ab / (ab @ ab), 0, 1)
    return length(p - a - t[:, None] * ab) - (ra + (rb - ra) * t)
def cyl(p, c, axis, r, half, rnd=0.02):
    q = p - c; u = q[:, axis]; o = [i for i in range(3) if i != axis]
    d = np.stack([np.sqrt(q[:, o[0]]**2 + q[:, o[1]]**2) - r + rnd, np.abs(u) - half + rnd], 1)
    return np.minimum(d.max(1), 0) + length(np.maximum(d, 0)) - rnd
def turn(p, yaw):
    c, s = np.cos(yaw), np.sin(yaw)
    return np.stack([c*p[:, 0] - s*p[:, 2], p[:, 1], s*p[:, 0] + c*p[:, 2]], 1)

def render(model, cw, ch, ppm, yaw, foot=0.05):
    """model(p) -> list of (distance, material id); returns RGBA image."""
    W, H = int(cw * ppm), int(ch * ppm); w, h = W * S, H * S
    xs = (np.arange(w) + .5) / (ppm * S) - cw / 2
    ys = ch - foot - (np.arange(h) + .5) / (ppm * S)
    X, Y = np.meshgrid(xs, ys); N = w * h
    o = np.stack([X.ravel(), Y.ravel(), np.full(N, 5.0)], 1)
    def dist(p, mats=False):
        parts = model(turn(p, yaw))
        d = np.stack([a for a, _ in parts]); k = d.argmin(0)
        m = np.array([b for _, b in parts])
        return (d.min(0), m[k]) if mats else d.min(0)
    t = np.zeros(N); hit = np.zeros(N, bool); live = np.arange(N)
    for _ in range(110):
        p = o[live] - np.outer(t[live], [0, 0, 1])
        d = dist(p)
        got = d < .004
        hit[live[got]] = True
        t[live] += np.maximum(d * .85, .002)
        live = live[~got & (t[live] < 10)]
        if not len(live): break
    idx = np.nonzero(hit)[0]
    p = o[idx] - np.outer(t[idx], [0, 0, 1])
    _, mat = dist(p, True)
    e = .006
    n = np.stack([dist(p + e*v) - dist(p - e*v) for v in np.eye(3)], 1)
    n /= length(n)[:, None] + 1e-9
    ao = np.clip(.35 + .65 * dist(p + n * .18) / .18, .3, 1)
    sh = np.ones(len(idx))
    for step in (.08, .2, .4, .7, 1.1):
        sh = np.minimum(sh, np.clip(dist(p + n*.01 + MOON*step) / (step*.25) + .25, .25, 1))
    lp = turn(p, yaw); ln = turn(n, yaw)
    col = shade(mat, lp, ln)
    dif = np.clip(n @ MOON, 0, 1) * sh
    sky = .5 + .5 * n[:, 1]
    rim = np.clip(1 - n[:, 2], 0, 1) ** 3 * np.clip(n @ MOON, 0, 1)
    lit = (col * (np.outer(dif, [.78, .86, 1.12]) + np.outer(.22 + .26*sky, [.62, .68, 1.0])) * ao[:, None]
           + np.outer(rim, [70, 84, 125]))
    lit *= (.6 + .4 * np.clip(p[:, 1] / .5, 0, 1))[:, None]           # dark where it meets the ground
    rgba = np.zeros((N, 4), np.uint8)
    rgba[idx, :3] = np.clip(lit, 0, 255); rgba[idx, 3] = 255
    return Image.fromarray(rgba.reshape(h, w, 4), 'RGBA').resize((W, H), Image.LANCZOS)

# ---- materials: 0 straw, 1 bale end, 2 paint, 3 rubber, 4 rusty metal, 5 glass, 6 coat, 7 sack, 8 wood, 9 hat, 10 black, 11 trousers
def shade(mat, p, n):
    base = np.array([[172,142,80], [178,148,86], [132,44,34], [34,33,36], [96,66,48], [62,76,104],
                     [78,64,58], [164,142,104], [88,68,50], [112,88,54], [14,12,12], [58,62,84]], float)
    c = base[mat].copy()
    fine = noise(p, 38, 1); mid = noise(p, 9, 2); big = noise(p, 2.5, 3)
    c *= (.82 + .36 * fine)[:, None]
    m = mat == 0                                            # straw wound round the roll (axis x)
    if m.any():
        s = noise(p[m] * np.array([7.0, 34.0, 34.0]), 1, 4)
        c[m] *= (.55 + .9 * s)[:, None] * (.8 + .4 * mid[m])[:, None]
        net = np.abs((p[m, 0] * 3.1) % 1 - .5) < .03
        c[m] = np.where(net[:, None], c[m] * .62, c[m])
    m = mat == 1                                            # end face: spiral of packed straw
    if m.any():
        y, z = p[m, 1] - BALE_R[0], p[m, 2]
        r = np.sqrt(y*y + z*z); a = np.arctan2(y, z)
        ring = .5 + .5 * np.sin((r * 9.5 - a / (2*np.pi)) * 2*np.pi + 3 * mid[m])
        c[m] *= (.55 + .5 * ring + .35 * (fine[m] - .5))[:, None]
    m = mat == 2                                            # faded red paint with rust and dirt
    if m.any():
        rust = (big[m] * .6 + mid[m] * .4) > .58
        c[m] = np.where(rust[:, None], np.array([86, 50, 30]) * (.7 + .6*fine[m])[:, None], c[m])
        c[m] *= (.7 + .3 * np.clip(p[m, 1] / 1.6, 0, 1))[:, None]
    for k, f in ((6, 7.0), (11, 8.0), (7, 14.0)):           # cloth folds and patches
        m = mat == k
        if m.any():
            c[m] *= (.6 + .8 * noise(p[m] * np.array([2.0, .6, 2.0]), f, k))[:, None]
    m = mat == 8
    if m.any(): c[m] *= (.6 + .8 * noise(p[m] * np.array([6.0, .8, 6.0]), 6, 8))[:, None]
    m = mat == 5
    if m.any(): c[m] += (np.abs((p[m, 0] + p[m, 1] + p[m, 2]) * 1.7 % 1 - .5) < .07)[:, None] * 38
    return c

BALE_R = [1.1]
def bale_model(seed):
    def f(p):
        R, hw = 1.1, .8
        BALE_R[0] = R
        q = p.copy()
        q[:, 1] = R + (p[:, 1] - R) * np.where(p[:, 1] < R, 1.07, 1.0)          # settled under its own weight
        rough = (noise(p, 8, seed) - .5) * .06 + (noise(p, 31, seed + 1) - .5) * .018
        d = cyl(q, np.array([0, R, 0.]), 0, R, hw, .16) + rough
        parts = [(np.where(np.abs(p[:, 0]) > hw - .09, 9.0, d), 0), (np.where(np.abs(p[:, 0]) > hw - .09, d, 9.0), 1)]
        rng = np.random.default_rng(seed)
        for _ in range(26):                                                     # straw lying at the foot
            a = np.array([rng.uniform(-1.15, 1.15), .03, rng.uniform(-1.0, 1.0)])
            parts.append((capsule(p, a, a + [rng.uniform(-.3, .3), rng.uniform(0, .16), rng.uniform(-.2, .2)], .014), 0))
        return parts
    return f

def wheel(p, x, r, z, hw):
    c = np.array([x, r, z])
    q = p - c; rad = np.sqrt(q[:, 0]**2 + q[:, 1]**2); a = np.arctan2(q[:, 1], q[:, 0])
    tread = .03 * (np.sin(a * 18 + np.abs(q[:, 2]) * 22) > .1) * (rad > r - .1)
    tyre = np.maximum(cyl(p, c, 2, r - .03, hw, .09) - tread, -(cyl(p, c, 2, r * .56, hw + .2, .01)))
    side = np.sign(z)
    return [(tyre, 3), (cyl(p, c + [0, 0, side * hw * .25], 2, r * .57, hw * .3, .04), 4),
            (cyl(p, c + [0, 0, side * hw * .6], 2, r * .18, hw * .25, .03), 10)]

def tractor_model(p):                                        # old farm tractor, nose toward +x
    parts = []
    for side in (-1, 1):
        parts += wheel(p, -.85, .92, side * .82, .24)        # big rear wheels
        parts += wheel(p, 1.35, .50, side * .66, .14)        # small front wheels
        fen = np.maximum(cyl(p, np.array([-.85, .92, side * .82]), 2, 1.1, .27, .03),
                         -cyl(p, np.array([-.85, .92, side * .82]), 2, 1.01, .5, .01))
        parts.append((np.maximum(fen, 1.3 - p[:, 1]), 2))
    parts += [(box(p, [.2, .82, 0], [1.35, .2, .3], .05), 4),               # chassis
              (box(p, [.78, 1.24, 0], [.78, .28, .36], .15), 2),            # hood
              (box(p, [1.6, 1.15, 0], [.06, .32, .31], .03), 10),           # grille
              (box(p, [.05, 1.18, 0], [.14, .34, .45], .04), 2),            # dash
              (capsule(p, [.75, 1.45, .2], [.75, 2.35, .2], .055), 4),      # exhaust
              (cyl(p, np.array([.75, 2.05, .2]), 1, .09, .22), 4),
              (box(p, [-.75, 1.22, 0], [.5, .09, .52], .03), 4),            # floor
              (box(p, [-.95, 1.5, 0], [.14, .2, .2], .08), 10),             # seat
              (capsule(p, [-.05, 1.45, 0], [-.3, 1.82, 0], .03), 10),
              (cyl(p, np.array([-.32, 1.85, 0]), 1, .2, .025), 10),
              (box(p, [1.55, .55, 0], [.08, .07, .62], .02), 4),            # front axle
              (box(p, [-.62, 2.78, 0], [.78, .08, .66], .07), 2)]           # cab roof
    for side in (-1, 1):
        for x0, x1 in ((.1, -.02), (-1.3, -1.22)):                          # cab posts
            parts.append((capsule(p, [x0, 1.25, side * .56], [x1, 2.72, side * .56], .04), 4))
        parts.append((capsule(p, [.06, 1.9, side * .56], [-1.26, 1.9, side * .56], .025), 4))
        parts.append((cyl(p, np.array([1.62, 1.33, side * .2]), 0, .085, .04), 5))     # lamps
    parts.append((box(p, [-1.27, 2.3, 0], [.012, .38, .5], .005), 5))       # rear window
    return parts

def scarecrow_model(seed):
    rng = np.random.default_rng(seed)
    lean = rng.uniform(.04, .09) * (1 if seed & 1 else -1)
    droop = rng.uniform(.12, .3)
    straw = []
    def tuft(at, d, n, ln):
        for _ in range(n):
            v = np.array(d, float) + rng.uniform(-.55, .55, 3); v /= np.linalg.norm(v)
            straw.append((np.array(at, float), np.array(at, float) + v * ln * rng.uniform(.6, 1.2)))
    for s in (-1, 1):
        tuft([s * 1.02, 3.22 - droop, 0], [s, -.6, 0], 14, .3)
        tuft([s * .14, 2.0, 0], [0, -1, 0], 8, .3)
    tuft([0, 3.52, .08], [0, -.7, .7], 14, .24)
    tuft([0, 2.3, .14], [0, -1, .4], 10, .3)
    def f(p):
        q = p.copy(); q[:, 0] -= (p[:, 1] - 2.0) * lean
        wr = (noise(q, 9, seed) - .5) * .09
        hem = .09 * np.sin(q[:, 0] * 23 + seed) + .06 * np.sin(q[:, 0] * 41)
        coat = np.maximum(capsule(q, [0, 3.2, 0], [0, 2.35, 0], .24, .36) + wr, 2.3 + hem - q[:, 1])
        parts = [(capsule(p, [0, 0, -.08], [lean * 1.4, 3.35, -.08], .075, .06), 8),       # pole
                 (capsule(q, [-1.05, 3.22 - droop, -.06], [0, 3.27, -.06], .045), 8),
                 (capsule(q, [0, 3.27, -.06], [1.05, 3.22 - droop, -.06], .045), 8),
                 (coat, 6)]
        for s in (-1, 1):
            parts.append((capsule(q, [s * .16, 3.17, 0], [s * .62, 3.18 - droop * .4, 0], .17, .13) + wr, 6))
            parts.append((capsule(q, [s * .62, 3.18 - droop * .4, 0], [s * 1.0, 3.2 - droop, 0], .13, .105) + wr, 6))
            parts.append((capsule(q, [s * .13, 2.45, 0], [s * .2, 1.6 + .12 * s, .03], .13, .1) + wr, 11))
        head = q - [0, 3.66, .03]
        parts.append((capsule(q, [0, 3.62, .03], [.03, 3.78, .03], .23, .2) + wr * .6, 7))
        for s in (-1, 1):                                                                  # stitched eyes
            parts.append((capsule(q, [s*.09 - .05, 3.75, .25], [s*.09 + .05, 3.66, .25], .022), 10))
            parts.append((capsule(q, [s*.09 + .05, 3.75, .25], [s*.09 - .05, 3.66, .25], .022), 10))
        parts.append((capsule(q, [-.11, 3.54, .23], [.11, 3.55, .23], .016), 10))
        parts.append((capsule(q, [-.1, 3.43, .03], [.1, 3.43, .03], .1), 8))              # neck tie
        brim = cyl(q, np.array([.02, 3.9, .03]), 1, .46, .025) + wr * .3
        parts.append((brim, 9))
        parts.append((capsule(q, [.02, 3.92, .03], [.09, 4.13, .03], .21, .11) + wr * .5, 9))
        for a, b in straw:
            parts.append((capsule(q, a, b, .016, .006), 0))
        return parts
    return f

def pack(im):
    out = bytearray()
    for r, g, b, a in im.getdata():
        v = 0xF81F
        if a >= 110:
            v = (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3)
            if v == 0xF81F: v ^= 1
        out += struct.pack('<H', v)
    return out

def save(path, frames, ppm, foot):
    W, H = frames[0].size
    with open(path, 'wb') as f:
        f.write(b'ZS01' + struct.pack('<7H', len(frames), W, H, LV, W * 1000 // ppm, H * 1000 // ppm, int(1000 * foot)))
        for l in range(LV):
            for im in frames:
                f.write(pack(im.resize((W >> l, H >> l), Image.BOX) if l else im))

if __name__ == '__main__':
    out = sys.argv[1]
    sheets = [('bales', 80, .05, [render(bale_model(5), 3.2, 2.4, 80, .72), render(bale_model(9), 3.2, 2.4, 80, -1.15)]),
              ('tractor', 80, .05, [render(tractor_model, 4.8, 3.2, 80, .55), render(tractor_model, 4.8, 3.2, 80, -.25)]),
              ('scarecrow', 72, .05, [render(scarecrow_model(3), 3.0, 4.4, 72, .12), render(scarecrow_model(8), 3.0, 4.4, 72, -.2)])]
    for name, ppm, foot, fr in sheets:
        save(os.path.join(out, name + '.zs'), fr, ppm, foot)
        if len(sys.argv) > 2:
            W, H = fr[0].size
            pv = Image.new('RGB', (W * len(fr), H), (80, 82, 110))
            for i, im in enumerate(fr): pv.paste(im, (i * W, 0), im)
            pv.save(os.path.join(sys.argv[2], name + '.png'))
