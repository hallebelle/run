#!/usr/bin/env python3
"""Draws the main menu: python3 tools/menu_gen.py assets [PREVIEW.png]
Original art; the crowd is cut from the game's own zombie walk frames. Writes assets/menu.mn:
'MN01', 640x480 RGB background (title and A hint baked in), then 4 items (play, play selected, exit, exit selected),
each u16 x, y, w, h and w*h RGBA."""
import io
from pack_assets import read_asset
import sys, struct, math
import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageChops

W, H, HOR, LX = 640, 480, 205, 420
OUT = sys.argv[1]
rng = np.random.default_rng(31)

def noise(w, h, cx, cy):
    a = Image.fromarray((rng.random((cy, cx)) * 255).astype(np.uint8)).resize((w, h), Image.BICUBIC)
    return np.asarray(a, np.float32) / 255

def mix(a, b, t): return a + (np.asarray(b, np.float32) - a) * t[..., None]

# ---- sky, fog glow and ground ----
yy, xx = np.mgrid[0:H, 0:W].astype(np.float32)
glow = np.exp(-(((xx - LX) / 210) ** 2 + ((yy - 160) / 120) ** 2))
bg = mix(np.zeros((H, W, 3), np.float32) + (10, 30, 40), (188, 226, 224), np.clip(glow * (.85 + .3 * noise(W, H, 9, 7)), 0, 1))
gy = np.clip((yy - HOR) / (H - HOR), 0, 1)
ang = np.arctan2(xx - LX, yy - HOR + 30)
ground = np.zeros((H, W, 3), np.float32) + (7, 16, 21)
rays = noise(1024, 1, 90, 1)[0][((ang + 1.6) / 3.2 * 1023).clip(0, 1023).astype(int)]
wet = np.clip((noise(W, H, 160, 150) * .6 + noise(W, H, 50, 70) * .6 - .45) * 2.2, 0, 1)
light = np.exp(-(ang / .75) ** 2) * (1 - gy) ** .7 + .08
ground = mix(ground, (120, 172, 176), np.clip(wet * light * (.35 + 1.1 * rays), 0, 1))
ground = mix(ground, (150, 190, 192), np.clip(1 - gy * 5, 0, 1) * (.3 + .7 * glow[HOR]))
bg = np.where((yy >= HOR)[..., None], ground, bg)
img = Image.fromarray(bg.clip(0, 255).astype(np.uint8))

def fogcol(d):        # d: 0 near, 1 lost in the fog
    return tuple(int(a + (b - a) * d) for a, b in zip((4, 11, 15), (128, 170, 174)))

def paste(mask, x, y, d):
    img.paste(Image.new('RGB', mask.size, fogcol(d)), (int(x), int(y)), mask)

def fogcol(d):        # d: 0 near, 1 lost in the fog
    return tuple(int(a + (b - a) * d) for a, b in zip((4, 11, 15), (128, 170, 174)))

def paste(mask, x, y, d):
    img.paste(Image.new('RGB', mask.size, fogcol(d)), (int(x), int(y)), mask)

# ---- bare trees: gnarled, tapering limbs with forks and twigs, root flare, bark, moonlit edge ----
TS = 3   # supersampling
def limb(dr, r, x, y, a, ln, wd, depth):
    n = 7; pts = [(x, y, wd)]
    for i in range(1, n + 1):
        a += r.normal(0, .13) - a * .025              # crooked, slowly turning up
        x += math.sin(a) * ln / n; y -= math.cos(a) * ln / n
        w = wd * (1 - .42 * i / n)
        pts.append((x, y, w))
        if depth > 0 and 1 < i < n and r.random() < .36:          # side branch
            limb(dr, r, x, y, a + r.choice((-1, 1)) * r.uniform(.6, 1.25), ln * r.uniform(.42, .65), w * r.uniform(.34, .52), depth - 1)
    for (x1, y1, w1), (x2, y2, w2) in zip(pts, pts[1:]):
        l = math.hypot(x2 - x1, y2 - y1) or 1; nx, ny = -(y2 - y1) / l / 2, (x2 - x1) / l / 2
        dr.polygon([(x1 + nx * w1, y1 + ny * w1), (x2 + nx * w2, y2 + ny * w2), (x2 - nx * w2, y2 - ny * w2), (x1 - nx * w1, y1 - ny * w1)], fill=255)
        dr.ellipse((x2 - w2 / 2, y2 - w2 / 2, x2 + w2 / 2, y2 + w2 / 2), fill=255)
    if depth > 0:                                     # uneven fork at the tip
        for side, k in ((-1, r.uniform(.55, .8)), (1, r.uniform(.4, .7))):
            limb(dr, r, x, y, a + side * r.uniform(.25, .75), ln * r.uniform(.55, .78), w * k + .3, depth - 1)

def tree(x, base, ln, wd, d, seed, depth):
    r = np.random.default_rng(seed)
    m = Image.new('L', (W * TS, H * TS), 0); dr = ImageDraw.Draw(m)
    x, base, ln, wd = x * TS, base * TS, ln * TS, wd * TS
    for k in (-1.0, -.45, .5, 1.05):                  # roots
        dr.polygon([(x - wd * .42, base - wd * 1.3), (x + wd * .42, base - wd * 1.3), (x + k * wd * 1.25, base + wd * .2)], fill=255)
    limb(dr, r, x, base, r.uniform(-.1, .1), ln, wd, depth)
    m = m.resize((W, H), Image.LANCZOS)
    al = np.asarray(m, np.float32) / 255
    bark = noise(W, H, 260, 45)                       # long vertical streaks
    col = np.zeros((H, W, 3), np.float32) + fogcol(d)
    col += ((bark - .5) * 34 * (1 - d))[..., None]
    side = 2 if x / TS < LX else -2                   # edge that faces the light
    rim = np.clip(al - np.roll(al, -side, 1), 0, 1) * (1 - d * .7) * (.35 + .65 * bark)
    col = mix(col, (130, 182, 184), np.clip(rim, 0, 1))
    img.paste(Image.fromarray(col.clip(0, 255).astype(np.uint8)), (0, 0), m)

for i, (x, base, ln, wd, d, depth) in enumerate([(250, 232, 72, 9, .6, 4), (575, 228, 78, 10, .55, 4), (355, 218, 48, 6, .82, 3), (505, 266, 150, 30, .12, 5), (322, 232, 92, 13, .45, 4), (16, 304, 165, 34, .05, 5)]):
    tree(x, base, ln, wd, d, 40 + i, depth)
rng.bit_generator.state = {'bit_generator': 'PCG64', 'state': {'state': 10882378737358840608054579835547470840, 'inc': 107090353359002252723118071224206516545}, 'has_uint32': 0, 'uinteger': 0}

# ---- the crowd, far to near ----
def zombie(t, fr):
    with io.BytesIO(read_asset(f'{OUT}/zombie{t}.zs')) as f:
        _, n, w, h, lv, cw, ch, foot = struct.unpack('<4s7H', f.read(18))
        f.seek(18 + fr * w * h * 2)
        px = np.frombuffer(f.read(w * h * 2), '<u2').reshape(h, w)
    return Image.fromarray(((px != 0xF81F) * 255).astype(np.uint8)), 1 - foot / ch, 1.5 / cw

crowd = []                                   # 0.76: every figure placed, to be redrawn front-lit for HARDCORE

def place(x, feet, tall, d):
    t, fr = int(rng.integers(8)), int(rng.integers(16))
    m, fr_foot, _ = zombie(t, fr)
    s = tall / (m.height * .8)
    m = m.resize((max(1, int(m.width * s)), max(1, int(m.height * s))), Image.LANCZOS)
    flip = rng.random() < .5
    if flip: m = m.transpose(Image.FLIP_LEFT_RIGHT)
    top = feet - m.height * fr_foot
    if feet > HOR + 12:                      # long shadow thrown toward the viewer, away from the light
        sh = Image.new('L', (W, H), 0)
        k = (x - LX) / (feet - HOR + 30)
        ln = tall * 1.5
        ImageDraw.Draw(sh).polygon([(x - tall * .09, feet), (x + tall * .09, feet), (x + k * ln + tall * .2, feet + ln), (x + k * ln - tall * .2, feet + ln)], fill=190)
        img.paste((2, 7, 10), (0, 0), sh.filter(ImageFilter.GaussianBlur(3)))
    crowd.append((t, fr, flip, x - m.width / 2, top, m.size, feet))
    rim = m.filter(ImageFilter.MaxFilter(3))
    paste(rim, x - m.width / 2, top, min(1, d + .35))
    paste(m, x - m.width / 2, top, d)

for i in range(46): place(rng.uniform(0, W), HOR + rng.uniform(2, 9), rng.uniform(22, 32), .78)
for i in range(15): place(rng.uniform(240, 640), HOR + rng.uniform(14, 28), rng.uniform(48, 62), .45)
for x, feet, tall in [(292, 262, 92), (556, 258, 88), (352, 285, 118), (470, 294, 126), (608, 305, 130), (412, 322, 158)]:
    place(x, feet, tall, .08 if feet > 275 else .2)

# ---- crosses, stones and rubble in front ----
dr = ImageDraw.Draw(img)
for x, y, s, cross in [(262, 318, 16, 0), (330, 290, 10, 1), (522, 342, 24, 0), (586, 392, 38, 1), (30, 372, 28, 0), (236, 410, 30, 1), (450, 268, 9, 0), (625, 280, 13, 1)]:
    if cross:
        dr.rectangle((x - s * .17, y - s * 1.6, x + s * .17, y), fill=(4, 10, 13))
        dr.rectangle((x - s * .62, y - s * 1.2, x + s * .62, y - s * .88), fill=(4, 10, 13))
        dr.line((x - s * .17, y - s * 1.6, x + s * .17, y - s * 1.6), fill=(110, 160, 164), width=2)
    else:
        dr.rounded_rectangle((x - s * .5, y - s * 1.3, x + s * .5, y), int(s * .45), fill=(5, 13, 17))
        dr.arc((x - s * .5, y - s * 1.3, x + s * .5, y - s * .3), 190, 350, fill=(105, 155, 160), width=2)
for i in range(520):
    y = HOR + 30 + rng.random() ** .8 * (H - HOR - 30); x = rng.uniform(0, W); s = 1 + (y - HOR) / 40 * rng.random()
    p = [(x - s, y), (x - s * .2, y - s * .5), (x + s, y - s * .1), (x + s * .3, y + s * .4)]
    dr.polygon(p, fill=(3, 9, 12))
    if abs(x - LX) < 200: dr.line(p[:3], fill=(62, 104, 112))

# ---- grade: dark left side for the menu, vignette, grain ----
a = np.asarray(img, np.float32)
left = np.clip((330 - xx) / 300, 0, 1) * .66
a *= (1 - left)[..., None]
a *= (1 - .5 * np.clip(((xx - W / 2) / 420) ** 2 + ((yy - H / 2) / 300) ** 2 - .25, 0, 1))[..., None]
a += rng.normal(0, 3, (H, W))[..., None]
img = Image.fromarray(a.clip(0, 255).astype(np.uint8)).convert('RGBA')

# ---- horror lettering: ragged tapered strokes with drips, black inside, white outer layer ----
G = {  # strokes on a box 0..1 wide, 0..1 high
    'A': [[(0, 1), (.45, 0), (.6, .02), (1, 1)], [(.2, .63), (.82, .58)]],
    'B': [[(.08, 0), (.05, 1)], [(.08, .03), (.8, .1), (.82, .35), (.1, .47), (.9, .62), (.88, .9), (.05, .98)]],
    'C': [[(1, .1), (.55, 0), (.08, .25), (.05, .72), (.5, 1), (1, .88)]],
    'E': [[(.1, 0), (.07, 1)], [(.08, .04), (1, 0)], [(.08, .5), (.75, .47)], [(.07, .96), (1, 1)]],
    'F': [[(.1, 0), (.07, 1)], [(.08, .04), (1, 0)], [(.08, .5), (.75, .47)]],
    'I': [[(.5, 0), (.48, 1)]],
    'L': [[(.1, 0), (.07, .97), (1, .93)]],
    'M': [[(0, 1), (.1, 0), (.5, .6), (.9, 0), (1, 1)]],
    'N': [[(.05, 1), (.08, 0), (.92, 1), (.96, 0)]],
    'O': [[(.5, 0), (.1, .2), (.04, .72), (.45, 1), (.9, .8), (.96, .28), (.5, 0)]],
    'P': [[(.1, 0), (.06, 1)], [(.08, .03), (.85, .08), (.92, .4), (.08, .56)]],
    'S': [[(.95, .08), (.5, 0), (.1, .2), (.2, .45), (.8, .55), (.92, .8), (.5, 1), (.05, .9)]],
    'R': [[(.1, 0), (.06, 1)], [(.08, .03), (.85, .08), (.9, .38), (.1, .53), (1, 1)]],
    'T': [[(0, .06), (1, 0)], [(.52, .04), (.48, 1)]],
    'K': [[(.1, 0), (.06, 1)], [(.9, .02), (.1, .55), (.92, 1)]],
    'H': [[(.09, 0), (.06, 1)], [(.9, .02), (.93, 1)], [(.08, .52), (.9, .47)]],
    'D': [[(.1, 0), (.06, 1)], [(.09, .03), (.65, .1), (.94, .45), (.75, .86), (.06, .98)]],
    'U': [[(.06, 0), (.08, .75), (.4, 1), (.75, .94), (.92, .7), (.95, 0)]],
    'X': [[(.04, 0), (.96, 1)], [(.95, 0), (.05, 1)]],
    'Y': [[(0, 0), (.5, .5), (1, 0)], [(.5, .48), (.46, 1)]],
    'Z': [[(.04, .05), (.95, 0), (.06, .96), (1, 1)]],
}

def word(text, cap, seed, drips=.55, outline=3.2, halo=None, fill=(6, 4, 5)):
    r = np.random.default_rng(seed); S = 4; c = cap * S
    th = c * .17; pad = int(c * .45)
    adv = [c * (.2 if ch == 'I' else .45 if ch == ' ' else .8 if ch == 'M' else .62) for ch in text]
    gap = c * .24
    m = Image.new('L', (int(sum(adv) + gap * len(text) + 2 * pad), int(c * 1.55 + 2 * pad)), 0)
    d = ImageDraw.Draw(m); x = pad
    for ch, w in zip(text, adv):
        dy = r.uniform(-.035, .035) * c
        for st in G.get(ch, []):
            pts = [(x + u * w, pad + v * c + dy) for u, v in st]
            left, right = [], []
            for (x1, y1), (x2, y2) in zip(pts, pts[1:]):
                ln = math.hypot(x2 - x1, y2 - y1) or 1; nx, ny = -(y2 - y1) / ln, (x2 - x1) / ln
                n = max(3, int(ln / (c * .09))); a_, b_ = [], []
                for i in range(n + 1):
                    t = i / n; px, py = x1 + (x2 - x1) * t, y1 + (y2 - y1) * t
                    h1, h2 = (th * r.uniform(.36, .66) for _ in range(2))
                    a_.append((px + nx * h1, py + ny * h1)); b_.append((px - nx * h2, py - ny * h2))
                d.polygon(a_ + b_[::-1], fill=255)
                for px, py in ((x1, y1), (x2, y2)): d.ellipse((px - th * .4, py - th * .4, px + th * .4, py + th * .4), fill=255)
            for (ex, ey), (bx, by) in ((pts[0], pts[1]), (pts[-1], pts[-2])):     # torn, pointed stroke ends
                if pts[0] == pts[-1]: break
                ln = math.hypot(ex - bx, ey - by) or 1; ux, uy = (ex - bx) / ln, (ey - by) / ln
                d.polygon([(ex - uy * th * .45, ey + ux * th * .45), (ex + ux * th * r.uniform(.6, 1.2), ey + uy * th * r.uniform(.6, 1.2)), (ex + uy * th * .45, ey - ux * th * .45)], fill=255)
        x += w + gap
    a_ = np.asarray(m)
    cols = np.flatnonzero(a_.any(0))
    for cx in r.choice(cols, int(len(text) * drips * 2), replace=False) if drips else []:
        low = np.flatnonzero(a_[:, cx] > 127).max()
        ln = c * r.uniform(.1, .42); wd = th * r.uniform(.14, .24)
        d.polygon([(cx - wd * 1.4, low - 3 * S), (cx + wd * 1.4, low - 3 * S), (cx + wd * .45, low + ln), (cx - wd * .45, low + ln)], fill=255)
        d.ellipse((cx - wd * .8, low + ln - wd, cx + wd * .8, low + ln + wd), fill=255)
    size = (m.width // S, m.height // S)
    edge = m.filter(ImageFilter.GaussianBlur(outline * S * .55)).point(lambda v: min(255, max(0, (v - 12) * 16)))
    edge = ImageChops.lighter(edge, m)
    out = Image.new('RGBA', size, (0, 0, 0, 0))
    def layer(col, mask):
        l = Image.new('RGBA', size, col + (0,)); l.putalpha(mask); out.alpha_composite(l)
    if halo:
        layer(halo, edge.resize(size, Image.LANCZOS).filter(ImageFilter.GaussianBlur(7)).point(lambda v: min(255, v * 2)))
    else:
        layer((0, 0, 0), edge.resize(size, Image.LANCZOS).filter(ImageFilter.GaussianBlur(4)))
    layer((240, 242, 238), edge.resize(size, Image.LANCZOS))
    layer(fill, m.resize(size, Image.LANCZOS))
    box = out.getbbox()
    return out.crop(box)

# 0.75: the background while HARDCORE is selected: nearly black, title and hint unchanged.
# 0.76: the flashlight is the player's, so it lights the fronts of the zombies and the ground; nothing glows behind them
def colours(t, fr):                                # one walk frame in its own colours, RGBA
    with io.BytesIO(read_asset(f'{OUT}/zombie{t}.zs')) as f:
        _, n, w, h, lv, cw, ch, foot = struct.unpack('<4s7H', f.read(18))
        f.seek(18 + fr * w * h * 2)
        px = np.frombuffer(f.read(w * h * 2), '<u2').reshape(h, w)
    on = px != 0xF81F
    rgb = np.stack([(px >> 11) * 255 // 31, (px >> 5 & 63) * 255 // 63, (px & 31) * 255 // 31], -1) * on[..., None]
    return Image.fromarray(np.dstack([rgb, on * 255]).astype(np.uint8), 'RGBA')

RISE = .5                                          # 0.78: flashlight height as a share of eye height below the eyes
FAN = .7                                           # 0.78: how much a shadow widens with its length
DIM = .8                                           # 0.77: flashlight strength on the menu (was 1)

def hard_bg(bg):                                   # bg: H x W x 3, the normal background
    yy, xx = np.mgrid[0:480, 0:640].astype(np.float32)
    def step(a, b, v):
        t = np.clip((v - a) / (b - a), 0, 1); return t * t * (3 - 2 * t)
    r = np.hypot((xx - 395) / 1.15, yy - 265)
    beam = (1 - step(55, 175, r)) + .2 * (1 - step(150, 270, r)) + .2 * np.exp(-(r / 70) ** 2)
    a = bg.astype(np.float32)
    out = np.minimum(a * .09, np.array([9, 12, 16], np.float32))             # night: the glow is gone
    grit = np.random.default_rng(7)
    def grain(cx, cy):
        g = Image.fromarray((grit.random((cy, cx)) * 255).astype(np.uint8)).resize((640, 480), Image.BICUBIC)
        return np.asarray(g, np.float32) / 255
    soil = np.clip(.15 + 1.1 * grain(160, 150) * grain(48, 60) + .5 * grain(320, 240), 0, 1.3)
    ground = soil * beam * step(HOR - 2, HOR + 55, yy)
    out += ground[..., None] * np.array([102, 90, 68], np.float32) * DIM
    # 0.78: the flashlight is in the middle, held below the eyes, so shadows run straight back. A thing RISE x (difference in
    # foot rows) higher on a farther figure is where a nearer one's outline falls; on the ground it is the same rule row by row
    full, foot = [], []
    for t, fr, flip, x, top, size, feet in crowd:
        m = colours(t, fr).getchannel('A').resize(size, Image.LANCZOS)
        if flip: m = m.transpose(Image.FLIP_LEFT_RIGHT)
        layer = Image.new('L', (640, 480), 0); layer.paste(m, (int(x), int(top)))
        full.append(np.asarray(layer) > 110)
        foot.append(int(np.flatnonzero(full[-1].any(1)).max()) if full[-1].any() else int(feet))
    def spread(a, g):                              # widen an outline about its own middle: a close light fans its shadows out
        cols = np.flatnonzero(a.reshape(-1, 640).any(0))
        if not len(cols): return a
        cx = (cols[0] + cols[-1]) / 2
        return a[..., np.clip(np.round(cx + (np.arange(640) - cx) / g), 0, 639).astype(int)]
    cast = np.zeros((480, 640), bool)
    for m, fy in zip(full, foot):
        for y in range(HOR + 1, min(fy, 479)):
            y1 = int(y + RISE * (fy - y))
            cast[y] |= spread(m[y1], 1 + FAN * (fy - y1) / 60)
    out *= 1 - .86 * cast[..., None]
    img = Image.fromarray(out.clip(0, 255).astype(np.uint8))
    lit = beam[..., None] * np.array([1.16, 1.08, .94], np.float32) * DIM
    for i, (t, fr, flip, x, top, size, feet) in enumerate(crowd):
        sp = colours(t, fr).resize(size, Image.LANCZOS)                       # keyed pixels are black, so edges stay dark
        if flip: sp = sp.transpose(Image.FLIP_LEFT_RIGHT)
        layer = Image.new('RGBA', (640, 480), (0, 0, 0, 0))
        layer.paste(sp, (int(x), int(top)))
        z = np.asarray(layer, np.float32)
        near = float(step(HOR, HOR + 100, feet))                              # the farther, the less light reaches
        col = z[..., :3] * lit * (.12 + 1.5 * near)
        shade = np.zeros((480, 640), bool)                                    # outlines of the figures in front of this one
        for m, fy in zip(full, foot):
            up = int(round(RISE * (fy - foot[i])))
            if fy > foot[i] + 3 and up < 480: shade[:480 - up] |= spread(m[up:], 1 + FAN * (up + 20) / 60)
        col = col * (1 - .82 * shade[..., None]) + z[..., :3] * .1
        img.paste(Image.fromarray(col.clip(0, 255).astype(np.uint8)), (0, 0), layer.getchannel('A'))
    out = np.asarray(img, np.float32)
    title = Image.new('L', (640, 480), 0)
    for text, x, y, seed in [('ZOMBIE', 40, 36, 3), ('RUN', 40, 116, 8)]:
        m = word(text, 58, seed, .6, 4.0, fill=(188, 12, 14) if text == 'ZOMBIE' else (6, 4, 5)).getchannel('A')
        title.paste(m, (x, y), m)
    keep = np.asarray(title, np.float32) / 255
    ImageDraw.Draw(title).rectangle((496, 432, 636, 466), fill=255)     # the A CONFIRM hint: kept bright by its light pixels
    hint = (np.asarray(title, np.float32) / 255 - keep) * step(70, 150, a.max(axis=2))
    keep = np.clip(keep + hint, 0, 1)[..., None]
    return (out * (1 - keep) + a * keep).clip(0, 255).astype(np.uint8)

for text, cap, x, y, seed in [('ZOMBIE', 58, 40, 36, 3), ('RUN', 58, 40, 116, 8)]:
    img.alpha_composite(word(text, cap, seed, .6, 4.0, fill=(188, 12, 14) if text == 'ZOMBIE' else (6, 4, 5)), (x, y))
dr = ImageDraw.Draw(img)
ring = Image.new('L', (112, 112), 0); ImageDraw.Draw(ring).ellipse((4, 4, 107, 107), outline=255, width=12)   # 4x, smooth edge
img.paste((110, 200, 110), (499, 435), ring.resize((28, 28), Image.LANCZOS))
a_ = word('A', 12, 2, 0, 1.6); a_ = a_.crop(a_.getchannel('A').point(lambda v: 255 if v > 128 else 0).getbbox())   # centre the letter itself, not its shadow
img.alpha_composite(a_, (513 - a_.width // 2, 449 - a_.height // 2))
c_ = word('CONFIRM', 15, 5, 0, 2.0); img.alpha_composite(c_, (534, 449 - c_.height // 2))

items = []
for text, y, seed in [('PLAY', 238, 12), ('EXIT', 376, 21)]:
    for sel in (False, True):
        s = word(text, 40 if sel else 33, seed, .5 if sel else .25, 3.6 if sel else 2.4, (190, 20, 16) if sel else None)
        if not sel: s.putalpha(s.getchannel('A').point(lambda v: v * 190 // 255))
        items.append((48 if sel else 56, y + 3 - (7 if sel else 0), s))

for text, y, seed in [('NORMAL', 262, 31), ('HARDCORE', 312, 44)]:   # 0.71: the page after PLAY (items 4-7); 0.74: smaller lettering
    for sel in (False, True):
        s = word(text, 32 if sel else 27, seed, .5 if sel else .25, 2.8 if sel else 1.9, (190, 20, 16) if sel else None)
        if not sel: s.putalpha(s.getchannel('A').point(lambda v: v * 190 // 255))
        items.append((50 if sel else 56, y - (6 if sel else 0), s))
items.append((56, 434, word('B  BACK', 17, 9, 0, 2.0)))           # item 8: hint on the mode page
for sel in (False, True):                                     # 0.83: items 9-10, between PLAY and EXIT
    s = word('OPTIONS', 40 if sel else 33, 57, .5 if sel else .25, 3.6 if sel else 2.4, (190, 20, 16) if sel else None)
    if not sel: s.putalpha(s.getchannel('A').point(lambda v: v * 190 // 255))
    items.append((48 if sel else 56, 309 - (7 if sel else 0), s))

with open(f'{OUT}/menu.mn', 'wb') as f:
    f.write(b'MN03' + img.convert('RGB').tobytes())
    for x, y, s in items:
        f.write(struct.pack('<4H', x, y, *s.size) + s.tobytes())
    f.write(hard_bg(np.asarray(img.convert('RGB'))).tobytes())       # 0.75: after the items
if len(sys.argv) > 2:
    p = img.copy(); p.alpha_composite(items[1][2], items[1][:2]); p.alpha_composite(items[2][2], items[2][:2]); p.save(sys.argv[2])
