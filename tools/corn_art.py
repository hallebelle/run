#!/usr/bin/env python3
"""Corn plant drawing (0.39), shared by corn_gen.py (loose stalks) and wall_gen.py (wall textures).
Everything is drawn with PIL polygons on a supersampled canvas. Sizes are given in "art pixels" at 150 px per metre
and multiplied by sc (scale of the target) and S (supersampling). Light comes from the upper right (the moon).
Kinds: 'green' (healthy plant), 'dry' (yellowed, leaves hanging), 'dead' (brown, tattered), 'broken' (bent over)."""
import math

def mul(c, f): return tuple(max(0, min(255, int(v * f))) for v in c)
def mix(a, b, t): return tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(3))

GREEN = [(84, 112, 46), (96, 122, 52), (74, 102, 44), (104, 124, 58)]
DRYL = (176, 150, 88)
DEADL = (128, 98, 62)
STEMC = (118, 128, 66)
HUSKC = (140, 154, 88)
TASSC = (204, 188, 122)


def leaf(d, S, x, y, side, ang, L, Wd, droop, col, rng, bright=1.0, dry=0.0, tatter=0.0, N=22):
    """One long ribbon leaf: starts at (x, y), leaves toward `side` (+1 right, -1 left) at angle `ang` (radians above
    horizontal), bends down by `droop` radians over its length, ruffled edge, lit half and shaded half, pale midrib."""
    step = L / N
    waves, ph, wam = rng.uniform(1.6, 3.2), rng.uniform(0, 6.28), rng.uniform(.05, .11)
    cx, cy, nx, ny, th_l = [], [], [], [], []
    px, py = x, y
    for i in range(N + 1):
        t = i / N
        th = ang - droop * t ** 1.5
        dx, dy = side * math.cos(th), -math.sin(th)
        cx.append(px); cy.append(py); nx.append(-dy); ny.append(dx); th_l.append(th)
        px += dx * step; py += dy * step
    ws = []
    for i in range(N + 1):
        t = i / N
        prof = (.30 + .70 * math.sin(math.pi * min(1.0, t) ** .62)) * (1 - t ** 7)
        ws.append(Wd * prof * (1 + wam * math.sin(waves * 6.283 * t + ph)))
    base = mix(col, DRYL, dry) if dry < 1.01 else col
    for i in range(N):
        t = i / N
        up = .82 + .30 * math.sin(th_l[i])
        warm = mix(base, (170, 150, 84), t * .35 * (1 - dry))
        rip = .20 * math.sin(waves * 6.283 * t + ph + 1.0)
        la = mul(warm, bright * up * (1.10 + rip) * (.82 + .25 * t))
        lb = mul(warm, bright * up * (.74 - rip) * (.82 + .25 * t))
        if tatter and (i * 7 + int(ph * 10)) % 5 == 0 and t > .35:      # torn notch: skip one half
            w2 = ws[i] * .35
        else:
            w2 = ws[i]
        a0 = (cx[i] + nx[i] * ws[i], cy[i] + ny[i] * ws[i]); a1 = (cx[i + 1] + nx[i + 1] * ws[i + 1], cy[i + 1] + ny[i + 1] * ws[i + 1])
        b0 = (cx[i] - nx[i] * w2, cy[i] - ny[i] * w2); b1 = (cx[i + 1] - nx[i + 1] * ws[i + 1], cy[i + 1] - ny[i + 1] * ws[i + 1])
        c0, c1 = (cx[i], cy[i]), (cx[i + 1], cy[i + 1])
        d.polygon([c0, a0, a1, c1], fill=la)
        d.polygon([c0, b0, b1, c1], fill=lb)
    rib = mul(mix(base, (205, 205, 150), .45), bright * .95)
    d.line([(cx[i], cy[i]) for i in range(1, N - 2)], fill=rib, width=max(1, int(Wd * .13)))


def stem(d, S, pts, w0, w1, col, bright=1.0):
    n = len(pts) - 1
    for i in range(n):
        t = i / n
        w = w0 + (w1 - w0) * t
        d.line([pts[i], pts[i + 1]], fill=mul(col, bright * (.62 + .22 * t)), width=max(1, int(w)))
        d.ellipse([pts[i][0] - w / 2, pts[i][1] - w / 2, pts[i][0] + w / 2, pts[i][1] + w / 2], fill=mul(col, bright * (.62 + .22 * t)))
        hx = w * .22
        d.line([(pts[i][0] + hx, pts[i][1]), (pts[i + 1][0] + hx, pts[i + 1][1])], fill=mul(col, bright * (.95 + .3 * t)), width=max(1, int(w * .28)))
    for i in range(2, n, 3):                          # nodes: a dark ring and a slight bulge
        w = w0 + (w1 - w0) * i / n
        d.line([(pts[i][0] - w * .6, pts[i][1]), (pts[i][0] + w * .6, pts[i][1])], fill=mul(col, bright * .42), width=max(1, int(w * .22)))


def ear(d, S, x, y, side, sc, rng, bright=1.0, dry=0.0):
    """A cob in its husk: pointed pale-green husk leaves, a short shank and a tuft of brown silk."""
    L, Wd = rng.uniform(34, 46) * sc * S, rng.uniform(10, 14) * sc * S
    N = 8
    cx, cy, ang = x, y, math.radians(rng.uniform(55, 75))
    pts = []
    for i in range(N + 1):
        t = i / N
        pts.append((cx, cy))
        a = ang + (.25 * t if side > 0 else -.25 * t)
        cx += side * math.cos(a) * L / N * .55 + 0.0; cy -= math.sin(a) * L / N
    col = mix(HUSKC, (150, 130, 80), dry)
    for i in range(N):
        t = i / N
        w = Wd * math.sin(math.pi * min(1.0, t * .9 + .08)) ** .8 * .5
        p0, p1 = pts[i], pts[i + 1]
        d.polygon([(p0[0] - w, p0[1]), (p0[0] + w * .15, p0[1]), (p1[0] + w * .15, p1[1]), (p1[0] - w, p1[1])], fill=mul(col, bright * 1.12))
        d.polygon([(p0[0] + w * .15, p0[1]), (p0[0] + w, p0[1]), (p1[0] + w, p1[1]), (p1[0] + w * .15, p1[1])], fill=mul(col, bright * .70))
    for k in (-.5, 0, .5):                            # seams between the husk leaves
        d.line([(pts[1][0] + k * Wd * .3, pts[1][1]), (pts[-1][0] + k * Wd * .05, pts[-1][1])], fill=mul(col, bright * .5), width=max(1, int(S * sc * .8)))
    tx, ty = pts[-1]
    for _ in range(8):                                # silk
        a = math.radians(rng.uniform(40, 140)); l = rng.uniform(9, 18) * sc * S
        d.line([(tx, ty), (tx + math.cos(a) * l * .6 * rng.choice((-1, 1)), ty - math.sin(a) * l)], fill=mul((150, 100, 60), bright * rng.uniform(.8, 1.2)), width=max(1, int(S * sc)))


def tassel(d, S, x, y, sc, rng, bright=1.0, dry=0.0):
    """Male flower at the very top: a spike with arching side branches covered in pale specks."""
    col = mix(TASSC, (150, 125, 90), dry)
    spike = rng.uniform(20, 30) * sc * S
    d.line([(x, y), (x + rng.uniform(-3, 3) * sc * S, y - spike)], fill=mul(col, bright * .9), width=max(1, int(1.8 * sc * S)))
    nb = rng.randint(7, 11)
    for i in range(nb):
        side = 1 if i % 2 else -1
        a = math.radians(rng.uniform(25, 75))
        l = rng.uniform(14, 26) * sc * S
        yy = y - spike * rng.uniform(.25, 1.0)
        px, py, pts = x, yy, []
        for j in range(7):
            t = j / 6
            pts.append((px, py))
            ang = a + t * 1.15                       # arches over and hangs
            px += side * math.sin(ang) * l / 6; py -= math.cos(ang) * l / 6 * (1 - t * 1.4)
        d.line(pts, fill=mul(col, bright * rng.uniform(.8, 1.15)), width=max(1, int(1.4 * sc * S)))
        for j in range(1, 7):
            if rng.random() < .8:
                r = max(1, int(1.2 * sc * S))
                px2, py2 = pts[j][0] + rng.uniform(-1, 1) * r, pts[j][1] + r
                d.ellipse([px2 - r, py2 - r, px2 + r, py2 + r], fill=mul((226, 206, 136) if rng.random() < .8 else (214, 150, 86), bright))


def plant(d, S, x, ybase, hpx, sc, rng, kind='green', bright=1.0, lean=None, ears=True, tassels=True, nleaf=9):
    """A whole plant standing at (x, ybase), hpx pixels tall (already multiplied by S)."""
    green = rng.choice(GREEN)
    if kind == 'green': lcol, scol, dry_base = green, STEMC, 0.0
    elif kind == 'dry': lcol, scol, dry_base = green, (150, 138, 78), .65
    else: lcol, scol, dry_base = DEADL, (132, 108, 70), 1.0
    lean = rng.uniform(-9, 9) * sc * S if lean is None else lean
    N = 14
    brk = rng.choice((-1, 1)) if kind == 'broken' else 0
    tb = rng.uniform(.5, .66)
    pts, px, py = [], x, ybase
    for i in range(N + 1):
        t = i / N
        pts.append((px, py))
        if brk and t > tb: phi = math.radians(90 - brk * 150 * ((t - tb) / (1 - tb)) ** .8)
        else: phi = math.radians(90) - math.atan2(lean * 2 * t, hpx) * 1.0
        px += math.cos(phi) * hpx / N; py -= math.sin(phi) * hpx / N
    def at(t):
        f = t * N; i = min(N - 1, int(f)); u = f - i
        return (pts[i][0] + (pts[i + 1][0] - pts[i][0]) * u, pts[i][1] + (pts[i + 1][1] - pts[i][1]) * u)
    stem(d, S, pts, 8.5 * sc * S, 4.5 * sc * S, scol, bright)
    side = rng.choice((-1, 1))
    for i in range(nleaf):
        t = .07 + i * (.82 / nleaf)
        lx, ly = at(t)
        side = -side
        lowd = (t < .30) * (.55 if kind == 'green' else 0)
        L = rng.uniform(72, 108) * sc * S * (.80 + .38 * math.sin(math.pi * min(1, t * 1.1)))
        ang = (.30 + .75 * t) + rng.uniform(-.12, .12)
        droop = rng.uniform(1.1, 1.9) * (1.25 - .55 * t) + (.5 if kind in ('dry', 'dead') else 0)
        col = mul(lcol, rng.uniform(.82, 1.14))
        leaf(d, S, lx, ly, side, ang, L, rng.uniform(5.5, 8.5) * sc * S, droop, col, rng, bright, min(1.0, dry_base + lowd), tatter=1 if kind == 'dead' else 0)
    if ears and kind != 'dead' and rng.random() < .75:
        ex, ey = at(rng.uniform(.42, .58))
        ear(d, S, ex, ey, rng.choice((-1, 1)), sc, rng, bright, .5 if kind == 'dry' else 0)
    if tassels and kind in ('green', 'dry'):
        tx, ty = at(1.0)
        tassel(d, S, tx, ty, sc, rng, bright, .4 if kind == 'dry' else 0)
    elif kind == 'dead':                                           # a few bare, dry tassel threads
        tx, ty = at(1.0)
        for _ in range(5):
            d.line([(tx, ty), (tx + rng.uniform(-14, 14) * sc * S, ty - rng.uniform(6, 20) * sc * S)], fill=mul((150, 124, 84), bright), width=max(1, int(sc * S)))
