#!/usr/bin/env python3
"""Draws 12 original rundown fence panels (two leaning posts, two sagging rails, rotted tops, splits, moss, rusty nails) and packs them
as assets/fence.zs (same layout as the zombie and corn files). One panel is 1.6 m between post centres. 0.35: rewritten, grey, cracked,
mossy old wood (was clean tan boards). Rails are never missing or dropped: it still reads as one long fence.
Needs numpy, scipy and Pillow.  Usage: python3 tools/fence_gen.py OUT_DIR"""
import math, os, random, struct, sys
import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage as ndi

W, H, LV, S = 256, 184, 4, 3          # 150 px per metre; drawn S times larger
BOT = H - 5                            # ground line, in px
SW, SH = W * S, H * S
R = random.Random(35)
NR = np.random.default_rng(35)

def noise(sy, sx, seed_off=0):
    """Smooth noise 0..1 stretched by (sy, sx) pixels."""
    n = ndi.gaussian_filter(NR.standard_normal((SH, SW)).astype(np.float32), (sy, sx), mode='wrap')
    n = (n - n.mean()) / (n.std() + 1e-6)
    return np.clip(0.5 + 0.28 * n, 0, 1)

def grain(horizontal):
    """Layered streak noise: long fibres along the board, plus fine lines."""
    a, b = (1.0 * S, 18 * S) if horizontal else (18 * S, 1.0 * S)
    fine = noise(0.45 * S, 7 * S) if horizontal else noise(7 * S, 0.45 * S)
    mid = noise(*( (2.2 * S, 40 * S) if horizontal else (40 * S, 2.2 * S) ))
    low = noise(9 * S, 9 * S)
    return 0.45 * noise(a, b) + 0.25 * fine + 0.2 * mid + 0.1 * low

TEX = {True: grain(True), False: grain(False)}
LOW = noise(14 * S, 14 * S)                                   # dirt and damp patches
MOSSN = noise(5 * S, 5 * S)

def jag(pts, amt):
    return [(x + R.uniform(-amt, amt), y + R.uniform(-amt, amt)) for x, y in pts]

def edge(p0, p1, n, amt):
    return [(p0[0] + (p1[0] - p0[0]) * i / n, p0[1] + (p1[1] - p0[1]) * i / n) for i in range(1, n)] and \
           jag([(p0[0] + (p1[0] - p0[0]) * i / n, p0[1] + (p1[1] - p0[1]) * i / n) for i in range(1, n)], amt)

def poly_mask(pts):
    m = Image.new('L', (SW, SH), 0); ImageDraw.Draw(m).polygon(pts, fill=255)
    return np.asarray(m) > 127

def rail_shape(a, b, t):
    """Board from a to b, thickness t, ragged edges, splintered or cut ends."""
    (x0, y0), (x1, y1) = a, b
    ln = math.hypot(x1 - x0, y1 - y0) or 1
    nx, ny = -(y1 - y0) / ln, (x1 - x0) / ln; h = t / 2
    top0 = (x0 + nx * h, y0 + ny * h); top1 = (x1 + nx * h, y1 + ny * h)
    bot1 = (x1 - nx * h, y1 - ny * h); bot0 = (x0 - nx * h, y0 - ny * h)
    pts = [top0] + edge(top0, top1, 9, 0.9 * S)
    # right end: jagged splinters
    pts += [top1, (top1[0] + R.uniform(1, 6) * S, (top1[1] + bot1[1]) / 2 - R.uniform(0, 4) * S), (bot1[0] + R.uniform(-2, 3) * S, bot1[1] + R.uniform(0, 2) * S), bot1]
    pts += edge(bot1, bot0, 9, 0.9 * S)
    pts += [bot0, (bot0[0] - R.uniform(1, 5) * S, (top0[1] + bot0[1]) / 2 + R.uniform(-3, 3) * S), top0]
    return pts

def post_shape(x, top, w, lean):
    """Post, base at the ground, leaning, with a rotted or broken top."""
    base_y = BOT * S
    xl0, xr0 = x - w / 2, x + w / 2
    xl1, xr1 = x - w / 2 + lean, x + w / 2 + lean
    ty = top
    kind = R.random()
    if kind < .45:      # snapped, uneven top with splinters
        tp = [(xr1, ty + R.uniform(2, 7) * S), (xr1 - w * .15, ty - R.uniform(0, 5) * S), (x + lean + w * .05, ty + R.uniform(3, 9) * S),
              (x + lean - w * .2, ty - R.uniform(3, 10) * S), (xl1 + w * .1, ty + R.uniform(1, 5) * S), (xl1, ty + R.uniform(3, 8) * S)]
    elif kind < .8:     # slanted rotted cut
        tp = [(xr1, ty + R.uniform(0, 4) * S), (xl1, ty + R.uniform(8, 14) * S)]
    else:               # rounded, soft rot
        tp = [(xr1, ty + 5 * S), (x + lean + w * .3, ty - 1 * S), (x + lean - w * .3, ty - 1 * S), (xl1, ty + 5 * S)]
    left = jag([(xl1, ty + 10 * S + (base_y - ty - 10 * S) * i / 8) for i in range(8)], .7 * S)
    left = [(xl0 + (px - xl1) * 0 + (xl1 - xl0) * (1 - (py - ty) / (base_y - ty)), py) for px, py in left]
    left.reverse()
    right = jag([(xr0 + (xr1 - xr0) * (1 - i / 8), ty + 6 * S + (base_y - ty - 6 * S) * i / 8) for i in range(1, 9)], .7 * S)
    return tp + right + [(xr0 + w * .04, base_y), (xl0 - w * .03, base_y)] + left[1:]

def paint(img, mask, col, horizontal, base_boost=1.0):
    """Shade a part: grain, rim darkening, sun-bleached top edge, dark crevices."""
    t = TEX[horizontal]
    shade = 0.45 + 0.95 * t
    c = np.array(col, np.float32)[None, None, :] * shade[..., None] * base_boost
    dist = ndi.distance_transform_edt(mask)
    rim = np.clip(dist / (2.2 * S), 0, 1)
    c *= (0.58 + 0.42 * rim)[..., None]
    up = np.roll(mask, 2 * S, axis=0)                              # pixels that have wood above them
    topedge = mask & ~up
    top_hi = ndi.binary_dilation(topedge, iterations=S)
    c[top_hi & mask] *= 1.28
    dn = np.roll(mask, -2 * S, axis=0)
    bot = mask & ~dn
    c[ndi.binary_dilation(bot, iterations=S) & mask] *= 0.55
    img[mask] = np.clip(c[mask], 0, 255)
    return dist

def cracks(img, mask, horizontal, n, col=(18, 14, 11)):
    """Dark splits that follow the grain, with a thin pale lip."""
    cm = Image.new('L', (SW, SH), 0); d = ImageDraw.Draw(cm)
    ys, xs = np.nonzero(mask)
    if len(ys) == 0: return
    for _ in range(n):
        i = R.randrange(len(ys)); x, y = float(xs[i]), float(ys[i])
        L = R.uniform(14, 60) * S; pts = [(x, y)]
        for k in range(int(L / (3 * S))):
            if horizontal: x += 3 * S; y += R.uniform(-.5, .5) * S
            else: y += 3 * S; x += R.uniform(-.5, .5) * S
            pts.append((x, y))
        d.line(pts, fill=255, width=max(1, int(R.uniform(.8, 1.8) * S / 1.5)))
    c = (np.asarray(cm) > 127) & ndi.binary_erosion(mask, iterations=S // 2 + 1)
    # a few knots with dark centres
    img[c] = np.array(col, np.float32) * R.uniform(.9, 1.3)
    lip = ndi.binary_dilation(c, iterations=1) & ~c & mask
    img[lip] = np.clip(img[lip] * 1.25, 0, 255)

def knots(img, mask, n, horizontal):
    ys, xs = np.nonzero(mask)
    if len(ys) == 0: return
    km = Image.new('L', (SW, SH), 0); d = ImageDraw.Draw(km)
    for _ in range(n):
        i = R.randrange(len(ys)); x, y = xs[i], ys[i]
        rw, rh = (R.uniform(3, 5) * S, R.uniform(1.8, 3) * S) if horizontal else (R.uniform(1.8, 3) * S, R.uniform(3, 5) * S)
        d.ellipse([x - rw, y - rh, x + rw, y + rh], fill=255)
    k = (np.asarray(km) > 127) & ndi.binary_erosion(mask, iterations=2 * S)
    img[k] *= 0.45
    ring = ndi.binary_dilation(k, iterations=S) & ~k & mask
    img[ring] *= 0.7

def moss(img, mask, bottom_bias, horizontal):
    """Green-grey moss and lichen on the upper edges and low on the posts, plus damp dark staining."""
    ys = np.arange(SH, dtype=np.float32)[:, None] * np.ones((1, SW), np.float32)
    w = np.zeros((SH, SW), np.float32)
    if bottom_bias: w += np.clip((ys - (BOT - 48) * S) / (48 * S), 0, 1)          # climbs from the ground
    up = np.roll(mask, 3 * S, axis=0); topz = ndi.binary_dilation(mask & ~up, iterations=3 * S)
    w += 0.9 * topz
    amt = np.clip((MOSSN - 0.5) * 6 * w + w * .25 * (LOW - .4), 0, 1) * mask
    mc = np.array((64, 78, 40), np.float32) * (0.7 + 0.8 * TEX[horizontal])[..., None]
    img[:] = img * (1 - 0.8 * amt[..., None]) + mc * 0.8 * amt[..., None]
    if bottom_bias:                                                                # rotten wet foot
        damp = np.clip((ys - (BOT - 26) * S) / (26 * S), 0, 1)[..., None] * mask[..., None]
        img[:] = img * (1 - 0.55 * damp) + np.array((22, 18, 14), np.float32) * 0.55 * damp

def nail(img, x, y):
    yy, xx = np.ogrid[:SH, :SW]
    m = (xx - x) ** 2 + (yy - y) ** 2 <= (1.8 * S) ** 2
    img[m] = (30, 24, 20)
    h = (xx - x + .7 * S) ** 2 + (yy - y + .7 * S) ** 2 <= (.7 * S) ** 2
    img[h & m] = (120, 112, 100)
    streak = (np.abs(xx - x) <= 0.9 * S) & (yy > y) & (yy < y + R.uniform(8, 18) * S)       # rust run
    fall = np.clip(1 - (yy - y) / (14 * S), 0, 1)
    img[:] = np.where(streak[..., None] & MASKALL[..., None], img * (1 - .55 * fall[..., None]) + np.array((95, 52, 28), np.float32) * .55 * fall[..., None], img)

MASKALL = None

def panel():
    global MASKALL
    img = np.zeros((SH, SW, 3), np.float32); alpha = np.zeros((SH, SW), bool)
    # the colour is silver-grey with brown, no clean tan: each part gets its own age
    def wood(): 
        k = R.uniform(.8, 1.1)
        grey = np.array((118, 112, 102), np.float32); brown = np.array((96, 78, 60), np.float32)
        return tuple(grey * (1 - (m := R.uniform(0, .6))) * k + brown * m * k)
    lx, rx = 9 * S, (W - 9) * S
    tl, tr = (BOT - R.uniform(128, 162)) * S, (BOT - R.uniform(128, 162)) * S
    ll, lr = R.uniform(-6, 6) * S, R.uniform(-6, 6) * S
    pw = lambda: R.uniform(13, 18) * S
    parts = []
    # rails first (behind), then posts in front, then a brace
    rails = []
    for ry in (BOT - 118, BOT - 62):
        a = (lx + ll, (ry + R.uniform(-5, 5)) * S); b = (rx + lr, (ry + R.uniform(-5, 5)) * S)
        roll = R.random()
        if roll < .5:   # sags hard at one end, still nailed to its post
            if R.random() < .5: a = (a[0], a[1] + R.uniform(6, 15) * S)
            else: b = (b[0], b[1] + R.uniform(6, 15) * S)
        a = (a[0] - R.uniform(2, 7) * S, a[1]); b = (b[0] + R.uniform(2, 7) * S, b[1])      # rails stick out past the posts
        rails.append((rail_shape(a, b, R.uniform(15, 21) * S), wood(), True, a, b))
    brace = None
    if R.random() < .15:
        brace = (rail_shape((lx + 6 * S, (BOT - 30) * S), (rx - 6 * S, (BOT - 128) * S), 12 * S), wood(), True)
    posts = [(post_shape(lx, tl, pw(), ll), wood(), False, lx), (post_shape(rx, tr, pw(), lr), wood(), False, rx)]
    layers = rails + ([brace] if brace else []) + posts
    allmask = np.zeros((SH, SW), bool)
    for L in layers: allmask |= poly_mask(L[0])
    MASKALL = allmask
    for L in layers:
        pts, col, horiz = L[0], L[1], L[2]
        m = poly_mask(pts)
        # cast shadow under the part onto what is behind it, then paint the part itself
        sh = np.roll(np.roll(m, 3 * S, axis=0), 2 * S, axis=1) & alpha & ~m
        img[sh] *= 0.55
        paint(img, m, col, horiz)
        knots(img, m, R.randint(1, 3), horiz)
        cracks(img, m, horiz, R.randint(3, 6))
        moss(img, m, not horiz, horiz)
        alpha |= m
    nail_pts = []
    for L in rails:
        a, b = L[3], L[4]
        nail_pts += [(lx + ll * 0 + R.uniform(-2, 2) * S, a[1] + (b[1] - a[1]) * ((lx - a[0]) / max(1, b[0] - a[0]))),
                     (rx + R.uniform(-2, 2) * S, a[1] + (b[1] - a[1]) * ((rx - a[0]) / max(1, b[0] - a[0])))]
    for x, y in nail_pts: nail(img, x, y)
    # film of dirt and soot over everything, uneven
    img *= (0.88 + 0.2 * LOW)[..., None]
    out = np.zeros((SH, SW, 4), np.uint8)
    out[..., :3] = np.clip(img, 0, 255).astype(np.uint8); out[..., 3] = alpha * 255
    return Image.fromarray(out, 'RGBA')

def pack565(im):
    out = bytearray()
    for r, g, b, a in im.get_flattened_data() if hasattr(im, 'get_flattened_data') else im.getdata():
        if a < 128: v = 0xF81F
        else:
            v = (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3)
            if v == 0xF81F: v ^= 1
        out += struct.pack('<H', v)
    return out

if __name__ == '__main__':
    frames = []
    for _ in range(12):
        big = panel()
        # premultiply-safe downsample: shrink colour with its alpha so edges do not pick up black
        a = np.asarray(big).astype(np.float32); al = a[..., 3:] / 255
        col = Image.fromarray((a[..., :3] * al).astype(np.uint8), 'RGB').resize((W, H), Image.LANCZOS)
        alp = Image.fromarray(a[..., 3].astype(np.uint8), 'L').resize((W, H), Image.LANCZOS)
        c = np.asarray(col).astype(np.float32); aa = np.asarray(alp).astype(np.float32)[..., None] / 255
        rgb = np.clip(c / np.maximum(aa, 1e-3), 0, 255).astype(np.uint8)
        frames.append(Image.fromarray(np.dstack([rgb, np.asarray(alp)]), 'RGBA'))
    os.makedirs(sys.argv[1], exist_ok=True)
    with open(os.path.join(sys.argv[1], 'fence.zs'), 'wb') as f:
        # canvas 1.707 m x 1.227 m, bottom edge 0.033 m below the ground line
        f.write(b'ZS01' + struct.pack('<7H', 12, W, H, LV, int(W / .15), int(H / .15), 33))
        for l in range(LV):
            for im in frames:
                f.write(pack565(im.resize((W >> l, H >> l), Image.BOX) if l else im))
    sheet = Image.new('RGBA', (W * 4, H * 3), (60, 60, 80, 255))
    for i, im in enumerate(frames): sheet.alpha_composite(im, ((i % 4) * W, (i // 4) * H))
    sheet.convert('RGB').save(os.path.join(sys.argv[1], 'fence_preview.png'))
