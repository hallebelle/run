#!/usr/bin/env python3
"""Draws 24 original weathered grave markers and packs them as assets/stones.zs (same layout as corn.zs and fence.zs).
Needs numpy, Pillow, scipy.

0.28 rewrite: every stone is a small height field (bevelled slabs, revolved urn, modelled angel), lit like the moon would
(from the right and above, plus a thin rim light), so edges, chips, carved letters and cracks catch light instead of being
painted on. Three stone types (pale limestone, dark slate, rough granite) plus weathered wood. Each stone has a visible top
and one side face (thickness), a damp dark foot, rain streaks, black algae under the top, muted lichen and moss, chipped edges,
deep-cut lettering that is partly worn away, and it sits in a mound of earth with dead grass and leaves.
Canvas 160 x 240 px at 128 px per metre (1.25 m x 1.875 m), ground line 6 px above the bottom.
Frames: 0 arch, 1 gothic, 2 chamfer, 3 shoulder, 4 broken, 5 tall arch, 6 wide round top, 7 cross, 8 ring cross, 9 obelisk,
10 angel, 11 box tomb, 12 urn on pillar, 13 toppled stone, 14 wooden cross, 15 wooden cross (low, crooked), 16 arch (granite,
framed), 17 gothic (slate), 18 shoulder (granite), 19 cross with a broken arm, 20 small child stone, 21 sunken tilted stone,
22 pillar with ball, 23 gable top.
Usage: python3 tools/stone_gen.py OUT_DIR"""
import math, os, struct, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont
from scipy.ndimage import gaussian_filter, distance_transform_edt

S, LV, PPM = 3, 4, 128
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSerif-Bold.ttf'


class Cv:
    """Canvas sizes: w, h in pixels of the final sprite; ss arrays are S times larger."""
    def __init__(self, w, h, bot_off=6):
        self.w, self.h, self.bot = w, h, h - bot_off
        self.W, self.H, self.BOT, self.cx = w * S, h * S, (h - bot_off) * S, w * S // 2

    def new(self):
        return Image.new('L', (self.W, self.H), 0)


def noise(h, w, sig, rng):
    n = gaussian_filter(rng.standard_normal((h, w)).astype(np.float32), sig)
    return (n - n.mean()) / (n.std() + 1e-6)


def sstep(a, b, x):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


def bevel(mask, amp, bev):
    """Rounded slab height: rises like a quarter circle over `bev` canvas px from the edge to `amp` canvas px."""
    e = distance_transform_edt(mask).astype(np.float32)
    t = np.clip(e / (bev * S), 0, 1)
    A = min(amp, bev * 0.8) * S + 0.0              # a gentle bevel: a steep one turns the whole outline black
    return (A * (1 - (1 - t) ** 2) + (amp * S - A) * np.clip(e / (bev * S * 3), 0, 1)) * mask


def poly(cv, pts, amp, bev):
    im = cv.new()
    ImageDraw.Draw(im).polygon([(float(x), float(y)) for x, y in pts], fill=255)
    m = np.asarray(im) > 127
    return m, bevel(m, amp, bev)


def draw_part(cv, fn, amp, bev):
    im = cv.new()
    fn(ImageDraw.Draw(im))
    m = np.asarray(im) > 127
    return m, bevel(m, amp, bev)


def combine(parts):
    m = parts[0][0].copy(); hf = parts[0][1].copy()
    for pm, ph in parts[1:]:
        m |= pm; hf = np.maximum(hf, ph)
    return m, hf


# ---------------------------------------------------------------- lettering
def text_mask(cv, lines, cx, y0, avail, rng, worn):
    """lines: list of (text, canvas px height, gap after). Returns an engraving mask (0..1) at S times size and the last y."""
    im = cv.new(); d = ImageDraw.Draw(im)
    y = y0
    for txt, sz, gap in lines:
        if txt:
            fs = max(8, int(sz * S * 1.25))
            f = ImageFont.truetype(FONT, fs)
            wd = d.textlength(txt, font=f)
            if wd > avail * S:
                fs = int(fs * avail * S / wd); f = ImageFont.truetype(FONT, max(7, fs)); wd = d.textlength(txt, font=f)
            d.text((cx - wd / 2, y * S), txt, font=f, fill=255)
        y += sz + gap
    m = np.asarray(im, np.float32) / 255
    if worn > 0:                                          # weathering eats parts of the letters
        n = noise(cv.H, cv.W, 1.6 * S, rng) + 0.5 * noise(cv.H, cv.W, 0.6 * S, rng)
        m *= sstep(-1.5 - worn, 0.2 - worn * 0.2, n)
    return m, y


def stone_text(cv, cx, y0, avail, rng, big=True, worn=0.4, ornament=True):
    heads = ['R.I.P.', 'IN MEMORY OF', 'REST IN PEACE', 'AT REST', 'IN LOVING MEMORY']
    mid = ['BELOVED WIFE', 'BELOVED HUSBAND', 'OUR DEAR SON', 'DEVOTED MOTHER', 'AT PEACE', 'GONE HOME', 'BELOVED FATHER']
    head = heads[int(rng.integers(len(heads)))]
    y1 = int(rng.integers(1841, 1915)); y2 = y1 + int(rng.integers(19, 74))
    lines = []
    if ornament:
        lines.append(('', 9, 3))
    lines.append((head, 9 if big else 7, 4))
    if rng.random() < 0.8:
        lines.append((mid[int(rng.integers(len(mid)))], 6.5, 3))
    lines.append((f'{y1} - {y2}', 6.5, 2))
    m, y = text_mask(cv, lines, cx, y0 + (9 + 3 if ornament else 0), avail, rng, worn)
    if ornament:                                          # small cross or sprig above the lines
        im = cv.new(); d = ImageDraw.Draw(im)
        yy = y0 * S + 3 * S
        if rng.random() < 0.6:
            c = 4.5 * S
            d.rectangle([cx - 0.7 * S, yy - c, cx + 0.7 * S, yy + c * 1.5], fill=255)
            d.rectangle([cx - c * 0.8, yy - c * 0.3, cx + c * 0.8, yy + 1.4 * S - c * 0.3], fill=255)
        else:
            for sd in (-1, 1):
                pts = [(cx + sd * k * 1.3 * S, yy + math.sin(k * 0.7) * 2.2 * S - k * 0.2 * S) for k in range(0, 9)]
                d.line(pts, fill=255, width=int(0.9 * S) + 1)
            d.ellipse([cx - 1.4 * S, yy - 1.4 * S, cx + 1.4 * S, yy + 1.4 * S], fill=255)
        m = np.maximum(m, np.asarray(im, np.float32) / 255)
    return m


# ---------------------------------------------------------------- shading
MATS = {
    'lime': dict(col=(160, 156, 146), pit=1.0, streak=1.0, moss=0.8, lich=1.0, algae=1.0),
    'slate': dict(col=(82, 88, 100), pit=0.35, streak=0.45, moss=0.35, lich=0.5, algae=0.3, lam=1),
    'granite': dict(col=(130, 128, 132), pit=0.55, streak=0.6, moss=0.5, lich=0.8, algae=0.6, speck=1),
    'wood': dict(col=(104, 94, 84), pit=0.5, streak=0.8, moss=0.5, lich=0.5, algae=0.4, grain=1),
}


def extrude(mask, dy, dx, sgn):
    top = np.zeros_like(mask)
    for t in range(1, dy + 1):
        top |= np.roll(mask, -t, 0)
    top &= ~mask
    both = mask | top
    side = np.zeros_like(mask)
    for t in range(1, dx + 1):
        side |= np.roll(both, -t * sgn, 1)
    side &= ~both
    return top, side


def render(cv, mask, hf, mat, rng, eng=None, rough=1.0, moss=1.0, fx=None):
    """Lights a height field and returns an RGBA uint8 image (S times size). `eng` is an engraving mask (0..1)."""
    M = MATS[mat]
    H, W = cv.H, cv.W
    e0 = distance_transform_edt(mask).astype(np.float32)
    nr = noise(H, W, 1.1 * S, rng) + 0.5 * noise(H, W, 0.45 * S, rng)
    yy = np.arange(H, dtype=np.float32)[:, None]
    hgt = (cv.BOT - yy) / S                                 # canvas px above the ground
    chip = (e0 + rough * 1.0 * S * nr) > 0.9 * S
    chip |= hgt < 5                                         # the foot stays whole, the earth covers it
    mask = mask & chip
    n1 = noise(H, W, 1.4 * S, rng); n2 = noise(H, W, 4.5 * S, rng); pits = noise(H, W, 0.7 * S, rng)
    bump = (0.16 * n1 + 0.12 * n2 + 0.16 * np.clip(pits, -3, 0.2)) * S * M['pit']
    if M.get('lam'):
        bump = bump + 0.10 * S * noise(H, W, (0.8 * S, 9 * S), rng)
    if M.get('grain'):
        bump = bump + 0.5 * S * noise(H, W, (14 * S, 0.45 * S), rng)
    h = hf + bump * (hf > 0)
    # cracks (also cut into the height field so they catch light)
    crack = Image.new('L', (W, H), 0); cd = ImageDraw.Draw(crack)
    ys_ = np.where(mask.any(1))[0]
    ytop = int(ys_[0]) if len(ys_) else 0
    for _ in range(int(rng.integers(1, 4))):
        x = rng.uniform(W * 0.36, W * 0.64); y = rng.uniform(ytop + 10 * S, cv.BOT - 16 * S); a = rng.uniform(0.9, 2.3)
        for _ in range(int(rng.integers(8, 20))):
            a += rng.uniform(-0.8, 0.8); ln = rng.uniform(2, 5) * S
            x2, y2 = x + ln * math.cos(a), y + ln * math.sin(a)
            cd.line([x, y, x2, y2], fill=255, width=max(1, int(S * 0.7))); x, y = x2, y2
            if rng.random() < 0.12:                         # a branch
                cd.line([x, y, x + ln * 2 * math.cos(a + 0.9), y + ln * 2 * math.sin(a + 0.9)], fill=255, width=1)
    cr = gaussian_filter(np.asarray(crack, np.float32) / 255, 0.55 * S)
    h = h - 1.8 * S * np.clip(cr * 2.2, 0, 1)
    eb = np.zeros_like(h)
    if eng is not None:
        eb = gaussian_filter(eng, 0.45 * S)
        h = h - 2.3 * S * eb
    if fx is not None:
        h = fx(h)
    gy, gx = np.gradient(h)
    gy, gx = gy * 0.62, gx * 0.62                      # softer slopes: steep ones turn the whole outline black
    nz = 1.0 / np.sqrt(gx * gx + gy * gy + 1)
    nx, ny = -gx * nz, -gy * nz
    L = np.array((0.52, -0.5, 0.69), np.float32); L /= np.linalg.norm(L)
    R = np.array((0.85, -0.35, -0.40), np.float32); R /= np.linalg.norm(R)
    diff = np.clip(nx * L[0] + ny * L[1] + nz * L[2], 0, 1)
    rim = np.clip(nx * R[0] + ny * R[1] + nz * R[2], 0, 1) ** 1.6
    shade = 0.50 + 0.72 * diff
    # albedo
    alb = np.ones((H, W, 3), np.float32) * np.array(M['col'], np.float32)
    alb *= (1 + 0.09 * n1 + 0.06 * n2)[..., None]
    if M.get('speck'):
        sp = noise(H, W, 0.55 * S, rng)
        alb *= np.where(sp > 1.7, 0.55, np.where(sp < -1.9, 1.3, 1.0))[..., None]
        alb += np.where(sp > 2.2, 1, 0)[..., None] * np.array((18, 6, 8), np.float32)
    streak = gaussian_filter(rng.standard_normal((H, W)).astype(np.float32), (16 * S, 0.9 * S))
    streak = (streak - streak.mean()) / (streak.std() + 1e-6)
    alb *= (1 - 0.11 * M['streak'] * np.clip(streak, 0, 3))[..., None]
    damp = np.exp(-hgt / rng.uniform(13, 30))
    alb *= (1 - 0.40 * damp)[..., None]
    alb[..., 1] *= (1 + 0.06 * damp)
    near_top = np.exp(-np.clip(yy - ytop, 0, None) / (28 * S))
    ag = sstep(0.3, 1.2, noise(H, W, 3 * S, rng) + 0.6 * noise(H, W, 1.1 * S, rng)) * near_top * M['algae']
    alb = alb * (1 - 0.55 * ag[..., None]) + np.array((30, 33, 30), np.float32) * 0.55 * ag[..., None]
    lich = sstep(1.15, 1.8, noise(H, W, 2.6 * S, rng)) * M['lich']
    crust = 0.55 + 0.45 * np.clip(noise(H, W, 0.5 * S, rng), -1, 1)
    alb = alb * (1 - 0.6 * (lich * crust)[..., None]) + np.array((154, 152, 118), np.float32) * 0.6 * (lich * crust)[..., None]
    och = sstep(1.5, 2.1, noise(H, W, 2.2 * S, rng)) * M['lich']
    alb = alb * (1 - 0.5 * och[..., None]) + np.array((150, 122, 66), np.float32) * 0.5 * och[..., None]
    mn = noise(H, W, 2.2 * S, rng) + 0.6 * noise(H, W, 0.9 * S, rng)
    foot = np.clip(1 - hgt / rng.uniform(14, 30), 0, 1) ** 0.9
    topm = np.exp(-np.clip(yy - ytop, 0, None) / (3.5 * S)) * (e0 < 7 * S)
    mc = np.clip(foot * 0.95 + 0.5 * mn - 0.38 + topm * (0.5 * mn + 0.15), 0, 1) * M['moss'] * moss
    mcol = np.array((62, 74, 46), np.float32) * (0.72 + 0.34 * np.clip(noise(H, W, 1.0 * S, rng) * 0.5 + 0.5, 0, 1))[..., None]
    alb = alb * (1 - 0.8 * mc[..., None]) + mcol * 0.8 * mc[..., None]
    alb *= (1 - 0.6 * np.clip(cr * 2.2, 0, 1))[..., None]
    alb *= (1 - 0.30 * eb)[..., None]
    col = alb * shade[..., None] + rim[..., None] * np.array((78, 88, 112), np.float32) * (0.5 + 0.5 * (1 - damp))[..., None]
    # thickness: a lit top and one dark side
    sgn = 1 if rng.random() < 0.7 else -1
    top, side = extrude(mask, int(3.0 * S), int(2.6 * S), sgn)
    topc = alb * (0.78 + 0.22 * noise(H, W, 1.0 * S, rng)[..., None])
    mt = np.clip(mc * 1.2, 0, 1)[..., None]
    topc = topc * (1 - 0.5 * mt) + mcol * 0.5 * mt
    sidec = alb * 0.50 * (0.8 + 0.2 * noise(H, W, 0.8 * S, rng)[..., None])
    out = np.zeros((H, W, 4), np.float32)
    out[side, :3] = sidec[side]
    out[top, :3] = topc[top]
    out[mask, :3] = col[mask]
    out[..., 3] = (mask | top | side) * 255
    return np.clip(out, 0, 255).astype(np.uint8)


# ---------------------------------------------------------------- ground contact
def finish(cv, rgba, rng, span, tilt=0.0, grass=1.0, mound=1.0):
    """Rotates the stone about its foot, then heaps earth, dead grass and leaves round the foot."""
    im = Image.fromarray(rgba, 'RGBA')
    if tilt:
        im = im.rotate(tilt, center=(cv.cx, cv.BOT), resample=Image.BICUBIC)
    arr = np.asarray(im).copy()
    H, W = cv.H, cv.W
    ys, xs = np.mgrid[0:H, 0:W].astype(np.float32)
    halfw = span / 2 + rng.uniform(9, 17)
    rise = rng.uniform(4, 8) * mound
    dx = np.abs(xs[0] - cv.cx) / (halfw * S)
    prof = rise * S * np.clip(1 - dx ** 2, 0, 1) ** 0.8
    wob = gaussian_filter(rng.standard_normal(W).astype(np.float32), 2.2 * S) * 3.5 * S
    top = cv.BOT - prof - wob * (dx < 1)
    dirt = (ys >= top[None, :]) & (ys < cv.BOT + 4 * S) & (dx < 1.0 + 0.05 * wob / S)[None, :]
    dn = noise(H, W, 1.2 * S, rng)
    lit = np.clip((ys - top[None, :]) / (3 * S), 0, 1)
    dcol = np.array((50, 43, 38), np.float32) * (0.72 + 0.22 * dn)[..., None] * (1.28 - 0.35 * lit)[..., None]
    pb = noise(H, W, 0.5 * S, rng)
    dcol = np.where((pb > 1.9)[..., None], np.array((78, 76, 80), np.float32), dcol)       # pebbles
    shadow = np.exp(-np.clip(cv.BOT - ys, 0, None) / (2.5 * S)) * (ys < cv.BOT)
    rgb = np.where(dirt[..., None], dcol, arr[..., :3] * (1 - 0.35 * shadow[..., None]))
    arr[..., :3] = np.clip(rgb, 0, 255).astype(np.uint8)
    arr[dirt, 3] = 255
    im = Image.fromarray(arr, 'RGBA')
    d = ImageDraw.Draw(im)
    pal = [(46, 62, 38), (60, 74, 42), (88, 80, 54), (72, 64, 46), (52, 56, 36)]
    for _ in range(int(rng.integers(26, 44) * grass)):      # dead and live grass at the foot
        gx = cv.cx + rng.normal(0, span * 0.5 * S)
        gh = rng.uniform(5, 15) * S; a = rng.uniform(-0.6, 0.6)
        c = pal[int(rng.integers(len(pal)))]; c = tuple(int(v * rng.uniform(0.75, 1.15)) for v in c) + (255,)
        y0 = cv.BOT + 2.5 * S
        d.line([gx, y0, gx + gh * math.sin(a) * 0.7, y0 - gh * 0.5, gx + gh * math.sin(a), y0 - gh], fill=c, width=max(1, S // 2 + 1))
    for _ in range(int(rng.integers(3, 9) * grass)):        # dead leaves
        lx = cv.cx + rng.normal(0, span * 0.55 * S); ly = cv.BOT + rng.uniform(-1, 3) * S; lr = rng.uniform(1.4, 2.8) * S
        c = tuple(int(v * rng.uniform(0.7, 1.1)) for v in (88, 70, 52)) + (255,)
        d.ellipse([lx - lr, ly - lr * 0.45, lx + lr, ly + lr * 0.45], fill=c)
    return im


def to_sprite(cv, im):
    """Downsamples with premultiplied alpha so the transparent pixels do not leave a dark fringe."""
    a = np.asarray(im, np.float32)
    al = a[..., 3:4] / 255
    pm = np.concatenate([a[..., :3] * al, a[..., 3:4]], 2)
    chans = [np.asarray(Image.fromarray(pm[..., c]).resize((cv.w, cv.h), Image.LANCZOS), np.float32) for c in range(4)]
    out = np.stack(chans, 2)
    alo = np.clip(out[..., 3:4], 1, 255) / 255
    rgb = np.clip(out[..., :3] / alo, 0, 255)
    return Image.fromarray(np.concatenate([rgb, np.clip(out[..., 3:4], 0, 255)], 2).astype(np.uint8), 'RGBA')


# ---------------------------------------------------------------- shapes
def slab_parts(cv, rng, top, w, h, plinth):
    cx, by, u = cv.cx, cv.BOT, S
    parts = []
    if plinth:
        pw = w * 1.24
        parts.append(draw_part(cv, lambda d: d.rectangle([cx - pw / 2 * u, by - plinth * u, cx + pw / 2 * u, by], fill=255), 9, 3))
    y0 = by - plinth * u
    w, h = w * u, h * u

    def body(d):
        if top in ('round', 'wide'):
            r = w / 2
            d.rectangle([cx - r, y0 - h + r, cx + r, y0], fill=255)
            d.pieslice([cx - r, y0 - h, cx + r, y0 - h + 2 * r], 180, 360, fill=255)
        elif top == 'gothic':
            t0 = y0 - h
            pts = [(cx - w / 2, y0), (cx - w / 2, t0 + h * 0.42)]
            pts += [(cx - w / 2 + w / 2 * (i / 12), t0 + h * 0.42 * (1 - (1 - (1 - i / 12) ** 2))) for i in range(1, 13)]
            pts += [(cx + w / 2 * (i / 12), t0 + h * 0.42 * ((i / 12) ** 2.0)) for i in range(1, 13)]
            pts += [(cx + w / 2, y0)]
            d.polygon(pts, fill=255)
        elif top == 'chamfer':
            c = w * rng.uniform(0.18, 0.3)
            d.polygon([(cx - w / 2, y0), (cx - w / 2, y0 - h + c), (cx - w / 2 + c, y0 - h), (cx + w / 2 - c, y0 - h),
                       (cx + w / 2, y0 - h + c), (cx + w / 2, y0)], fill=255)
        elif top == 'shoulder':
            sh = h * rng.uniform(0.12, 0.2); nw = w * rng.uniform(0.5, 0.64)
            d.polygon([(cx - w / 2, y0), (cx - w / 2, y0 - h + sh * 1.8), (cx - nw / 2, y0 - h + sh), (cx - nw / 2, y0 - h + sh * 0.35),
                       (cx - nw / 4, y0 - h), (cx + nw / 4, y0 - h), (cx + nw / 2, y0 - h + sh * 0.35), (cx + nw / 2, y0 - h + sh),
                       (cx + w / 2, y0 - h + sh * 1.8), (cx + w / 2, y0)], fill=255)
        elif top == 'broken':
            pts = [(cx - w / 2, y0), (cx - w / 2, y0 - h * rng.uniform(0.7, 0.95))]
            n = 7
            hh = [rng.uniform(0.5, 1.0) for _ in range(n)]
            for i in range(n):
                pts.append((cx - w / 2 + w * (i + 0.5) / n, y0 - h * hh[i]))
            pts += [(cx + w / 2, y0 - h * rng.uniform(0.3, 0.65)), (cx + w / 2, y0)]
            d.polygon(pts, fill=255)
        elif top == 'gable':
            d.polygon([(cx - w / 2, y0), (cx - w / 2, y0 - h * 0.8), (cx, y0 - h), (cx + w / 2, y0 - h * 0.8), (cx + w / 2, y0)], fill=255)
        elif top == 'ball':
            d.rectangle([cx - w / 2, y0 - h * 0.86, cx + w / 2, y0], fill=255)
            d.rectangle([cx - w * 0.6, y0 - h * 0.9, cx + w * 0.6, y0 - h * 0.84], fill=255)
            r = w * 0.34
            d.ellipse([cx - r, y0 - h * 0.9 - r * 1.8, cx + r, y0 - h * 0.9 + r * 0.2], fill=255)
        else:
            d.rectangle([cx - w / 2, y0 - h, cx + w / 2, y0], fill=255)
    parts.append(draw_part(cv, body, rng.uniform(11, 15), 4.5))
    ytop = y0 - h
    return parts, ytop


def cross_parts(cv, rng, ring=False, broken=False):
    cx, by, u = cv.cx, cv.BOT, S
    bw, bh = rng.uniform(48, 62) * u, rng.uniform(16, 24) * u
    parts = [draw_part(cv, lambda d: d.rectangle([cx - bw / 2, by - bh, cx + bw / 2, by], fill=255), 11, 3.5),
             draw_part(cv, lambda d: d.rectangle([cx - bw * 0.34, by - bh - 9 * u, cx + bw * 0.34, by - bh + 1], fill=255), 9, 3)]
    ch = rng.uniform(100, 130) * u; sw = rng.uniform(11, 15) * u
    y_base = by - bh - 9 * u
    ay = y_base - ch * rng.uniform(0.62, 0.74); aw = rng.uniform(34, 44) * u

    def shaft(d):
        d.rectangle([cx - sw / 2, y_base - ch, cx + sw / 2, y_base], fill=255)

    def arms(d):
        x1 = cx + aw
        if broken:
            x1 = cx + aw * 0.45
        d.rectangle([cx - aw, ay - sw / 2, x1, ay + sw / 2], fill=255)
    parts.append(draw_part(cv, shaft, 8, 3.2)); parts.append(draw_part(cv, arms, 8, 3.2))
    if ring:
        rr = aw * 0.78
        parts.append(draw_part(cv, lambda d: d.ellipse([cx - rr, ay - rr, cx + rr, ay + rr], outline=255, width=int(sw * 0.55)), 7, 2.4))
    return parts, y_base - ch, (cx, ay, sw, bh, by)


def obelisk_parts(cv, rng):
    cx, by, u = cv.cx, cv.BOT, S
    parts = []
    b1w, b1h = rng.uniform(70, 80) * u, 11 * u
    b2w, b2h = rng.uniform(54, 62) * u, rng.uniform(26, 32) * u
    parts.append(draw_part(cv, lambda d: d.rectangle([cx - b1w / 2, by - b1h, cx + b1w / 2, by], fill=255), 8, 3))
    y1 = by - b1h
    parts.append(draw_part(cv, lambda d: d.rectangle([cx - b2w / 2, y1 - b2h, cx + b2w / 2, y1], fill=255), 12, 3.5))
    y2 = y1 - b2h
    w0, w1, hh = b2w * 0.72, b2w * 0.36, rng.uniform(110, 130) * u
    parts.append(draw_part(cv, lambda d: d.polygon([(cx - w0 / 2, y2), (cx - w1 / 2, y2 - hh), (cx, y2 - hh - 17 * u), (cx + w1 / 2, y2 - hh), (cx + w0 / 2, y2)], fill=255), 12, 6))
    return parts, y2 - hh - 17 * u, (cx, y1 - b2h, b2w, b2h)


def angel_parts(cv, rng):
    cx, by, u = cv.cx, cv.BOT, S
    parts = []
    parts.append(draw_part(cv, lambda d: d.rectangle([cx - 36 * u, by - 9 * u, cx + 36 * u, by], fill=255), 9, 3))
    parts.append(draw_part(cv, lambda d: d.rectangle([cx - 28 * u, by - 40 * u, cx + 28 * u, by - 8 * u], fill=255), 12, 3.5))
    y0 = by - 40 * u; ys = y0 - 108 * u
    for sd in (-1, 1):                                            # wings (behind the body, thin)
        pts = [(cx + sd * 8 * u, ys + 8 * u), (cx + sd * 20 * u, ys - 22 * u), (cx + sd * 40 * u, ys - 40 * u), (cx + sd * 46 * u, ys - 14 * u),
               (cx + sd * 44 * u, ys + 26 * u), (cx + sd * 38 * u, ys + 60 * u)]
        for k in range(7):                                        # scalloped feathers along the lower edge
            f = k / 6
            pts.append((cx + sd * (36 - 20 * f) * u, ys + (68 + 4 * (-1) ** k - 6 * f) * u + 14 * f * u))
        pts.append((cx + sd * 12 * u, ys + 44 * u))
        parts.append(poly(cv, pts, 5, 2.5))
    parts.append(poly(cv, [(cx - 11 * u, ys), (cx - 25 * u, y0), (cx + 25 * u, y0), (cx + 11 * u, ys)], 15, 8))
    parts.append(draw_part(cv, lambda d: d.ellipse([cx - 7 * u, ys - 18 * u, cx + 10 * u, ys - 0.5 * u], fill=255), 8, 6))
    parts.append(poly(cv, [(cx - 12 * u, ys + 2 * u), (cx - 15 * u, ys + 30 * u), (cx - 3 * u, ys + 34 * u), (cx - 4 * u, ys + 4 * u)], 19, 3.5))
    parts.append(poly(cv, [(cx + 12 * u, ys + 2 * u), (cx + 15 * u, ys + 30 * u), (cx + 3 * u, ys + 34 * u), (cx + 4 * u, ys + 4 * u)], 19, 3.5))
    parts.append(draw_part(cv, lambda d: d.ellipse([cx - 7 * u, ys + 26 * u, cx + 7 * u, ys + 42 * u], fill=255), 22, 5))
    return parts, ys - 20 * u, ys, y0


def tomb_parts(cv, rng):
    cx, by, u = cv.cx, cv.BOT, S
    bw, bh = 104 * u, 50 * u
    parts = [draw_part(cv, lambda d: d.rectangle([cx - bw * 0.54, by - 7 * u, cx + bw * 0.54, by], fill=255), 8, 2.5),
             draw_part(cv, lambda d: d.rectangle([cx - bw / 2, by - 7 * u - bh, cx + bw / 2, by - 6 * u], fill=255), 18, 3.5),
             draw_part(cv, lambda d: d.rectangle([cx - bw * 0.56, by - 7 * u - bh - 11 * u, cx + bw * 0.56, by - 7 * u - bh + 2 * u], fill=255), 24, 3)]
    return parts, by - 7 * u - bh - 11 * u, (cx, by - 7 * u - bh + 2 * u, bw, bh)


def urn_parts(cv, rng):
    cx, by, u = cv.cx, cv.BOT, S
    ph = 62 * u
    parts = [draw_part(cv, lambda d: d.rectangle([cx - 28 * u, by - 8 * u, cx + 28 * u, by], fill=255), 8, 2.5),
             draw_part(cv, lambda d: d.rectangle([cx - 21 * u, by - ph, cx + 21 * u, by - 7 * u], fill=255), 12, 3.5),
             draw_part(cv, lambda d: d.rectangle([cx - 27 * u, by - ph - 7 * u, cx + 27 * u, by - ph + 1], fill=255), 14, 2.5)]
    ytop0 = by - ph - 7 * u
    prof = [(0, 3), (0.05, 8), (0.08, 14), (0.14, 14), (0.2, 9.5), (0.32, 15), (0.5, 21), (0.68, 20), (0.88, 10), (0.95, 8), (1.0, 7)]
    uh = 70 * u
    hf = np.zeros((cv.H, cv.W), np.float32); mk = np.zeros((cv.H, cv.W), bool)
    xs = np.arange(cv.W, dtype=np.float32) - cv.cx
    for yi in range(int(uh)):
        t = yi / uh
        r = np.interp(1 - t, [q[0] for q in prof], [q[1] for q in prof]) * u
        y = int(ytop0 - yi)
        if y < 0:
            continue
        hf[y] = np.sqrt(np.clip(r * r - xs ** 2, 0, None)) * 0.9; mk[y] = np.abs(xs) < r
    parts.append((mk, hf))
    for sd in (-1, 1):                                            # two handles
        parts.append(draw_part(cv, lambda d: d.ellipse([cx + sd * 20 * u - 5 * u, ytop0 - 48 * u, cx + sd * 20 * u + 5 * u + sd * 6 * u, ytop0 - 22 * u], outline=255, width=int(2.6 * u)), 5, 1.4))
    return parts, ytop0 - uh, (cx, by - ph, 42 * u, ph)


def wood_parts(cv, rng, low=False):
    cx, by, u = cv.cx, cv.BOT, S
    ch = (rng.uniform(70, 86) if low else rng.uniform(112, 138)) * u
    sw = rng.uniform(8, 10.5) * u
    aw = rng.uniform(26, 33) * u
    ay = by - ch * rng.uniform(0.62, 0.72)

    def jag(d, x0, y0, x1, y1):                                   # a plank with a slightly ragged outline
        pts = [(x0, y0), (x1, y0), (x1 + rng.normal(0, 0.6 * u), (y0 + y1) / 2), (x1, y1), (x0, y1), (x0 + rng.normal(0, 0.6 * u), (y0 + y1) / 2)]
        d.polygon(pts, fill=255)
    parts = [draw_part(cv, lambda d: jag(d, cx - sw / 2, by - ch, cx + sw / 2, by), 3.5, 1.2),
             draw_part(cv, lambda d: jag(d, cx - aw, ay - sw * 0.55, cx + aw * rng.uniform(0.7, 1.0), ay + sw * 0.55), 3.5, 1.2)]
    return parts, by - ch, (cx, ay, sw)


# ---------------------------------------------------------------- the 24 stones
SPECS = [
    ('slab', 'lime', dict(top='round', w=70, h=104, plinth=11, frame=1)),
    ('slab', 'granite', dict(top='gothic', w=64, h=118, plinth=0, frame=0)),
    ('slab', 'slate', dict(top='chamfer', w=74, h=98, plinth=10, frame=0)),
    ('slab', 'lime', dict(top='shoulder', w=72, h=104, plinth=0, frame=1, tilt=6)),
    ('slab', 'lime', dict(top='broken', w=70, h=104, plinth=0, frame=0, text=0.6, tilt=-3)),
    ('slab', 'slate', dict(top='round', w=50, h=146, plinth=0, frame=0)),
    ('slab', 'granite', dict(top='wide', w=96, h=66, plinth=0, frame=1)),
    ('cross', 'lime', dict()),
    ('cross', 'granite', dict(ring=True)),
    ('obelisk', 'lime', dict()),
    ('angel', 'lime', dict()),
    ('tomb', 'lime', dict()),
    ('urn', 'granite', dict()),
    ('slab', 'lime', dict(top='round', w=70, h=100, plinth=0, frame=0, tilt=-31, sink=9)),
    ('wood', 'wood', dict(tilt=8)),
    ('wood', 'wood', dict(low=True, tilt=-13)),
    ('slab', 'granite', dict(top='round', w=76, h=112, plinth=12, frame=1)),
    ('slab', 'slate', dict(top='gothic', w=60, h=126, plinth=9, frame=0, tilt=-4)),
    ('slab', 'granite', dict(top='shoulder', w=74, h=98, plinth=0, frame=0, tilt=4)),
    ('cross', 'lime', dict(broken=True)),
    ('slab', 'lime', dict(top='round', w=44, h=58, plinth=0, frame=0, small=True)),
    ('slab', 'granite', dict(top='chamfer', w=70, h=86, plinth=0, frame=0, tilt=13, sink=14)),
    ('slab', 'slate', dict(top='ball', w=44, h=120, plinth=0, frame=0)),
    ('slab', 'lime', dict(top='gable', w=68, h=102, plinth=11, frame=1)),
]


def stone(cv, idx):
    kind, mat, p = SPECS[idx]
    rng = np.random.default_rng(5000 + idx * 31)
    cx, by = cv.cx, cv.BOT
    eng = None; span = 70; tilt = p.get('tilt', rng.uniform(-3, 3)); rough = 1.0
    if kind == 'slab':
        parts, ytop = slab_parts(cv, rng, p['top'], p['w'], p['h'], p['plinth'])
        mask, hf = combine(parts)
        pl = p['plinth']
        span = p['w'] * (1.24 if pl else 1.0)
        y0 = ytop / S + (24 if p['top'] in ('round', 'wide', 'gothic') else 14)
        if p['top'] == 'broken':
            y0 = ytop / S + 40
        avail = p['w'] * 0.84 - (0 if p['top'] != 'gothic' else 8)
        text_h = by / S - pl - 14 - y0
        if p['top'] == 'ball':
            y0 = ytop / S + 0.2 * p['h'] + 4
            avail = p['w'] * 0.82
        if p.get('small'):
            eng, _ = text_mask(cv, [('R.I.P.', 6.5, 2), ('1881', 5.5, 0)], cx, y0 - 8, avail, rng, 0.5)
        elif text_h > 22:
            eng = stone_text(cv, cx, y0, avail, rng, big=p['w'] >= 62, worn=p.get('text', 0.35 if mat != 'slate' else 0.1), ornament=text_h > 38)
        if p.get('frame') and p['top'] not in ('broken', 'ball'):          # an incised border following the outline
            e = distance_transform_edt(parts[-1][0]).astype(np.float32)
            g = (np.abs(e - 6.2 * S) < 0.65 * S) & (np.arange(cv.H)[:, None] < by - (pl + 4) * S)
            eng = g.astype(np.float32) if eng is None else np.maximum(eng, g.astype(np.float32))
        if p['top'] == 'broken':
            rough = 2.2
        if mat == 'slate':
            rough = 1.6
    elif kind == 'cross':
        parts, ytop, (ccx, ay, sw, bh, _) = cross_parts(cv, rng, ring=p.get('ring', False), broken=p.get('broken', False))
        mask, hf = combine(parts)
        span = 60
        im = cv.new(); d = ImageDraw.Draw(im)                                 # a groove along the shaft and a plaque on the base
        d.line([ccx, ytop + 16 * S, ccx, by - bh - 12 * S], fill=255, width=max(1, S))
        eng = np.asarray(im, np.float32) / 255
        t, _ = text_mask(cv, [('IN MEMORY', 5, 1.5), ('1894', 5, 0)], cx, (by - bh) / S + 3.5, 40, rng, 0.45)
        eng = np.maximum(eng, t)
    elif kind == 'obelisk':
        parts, ytop, (ccx, yb, bw, bh) = obelisk_parts(cv, rng)
        mask, hf = combine(parts); span = 76
        eng, _ = text_mask(cv, [('R.I.P.', 8, 3), ('1856 - 1912', 6, 0)], cx, yb / S + 4, 46, rng, 0.3)
        rough = 1.2
    elif kind == 'angel':
        parts, ytop, ys, y0 = angel_parts(cv, rng)
        mask, hf = combine(parts); span = 92
        t, _ = text_mask(cv, [('IN LOVING', 6, 2), ('MEMORY', 6, 0)], cx, (by - 36 * S) / S + 3, 46, rng, 0.45)
        im = cv.new(); d = ImageDraw.Draw(im)
        for k in range(-4, 5):                                                 # drapery folds
            xo = k * 5.0 * S
            d.line([cx + xo * 0.4, ys + 42 * S, cx + xo * 0.9 + k * 0.5 * S, y0 - 2 * S], fill=255, width=max(1, int(S * 0.8)))
        for sd in (-1, 1):                                                     # feathers
            for k in range(5):
                d.line([cx + sd * 10 * S, ys + 10 * S, cx + sd * (42 - k * 2) * S, ys + (-30 + k * 22) * S], fill=255, width=max(1, S // 2 + 1))
        eng = np.maximum(t, np.asarray(im, np.float32) / 255 * 0.7)
        rough = 0.6
    elif kind == 'tomb':
        parts, ytop, (ccx, ypan, bw, bh) = tomb_parts(cv, rng)
        mask, hf = combine(parts); span = 124
        e = distance_transform_edt(parts[1][0]).astype(np.float32)
        g = (np.abs(e - 8 * S) < 0.8 * S) & (np.arange(cv.H)[:, None] < by - 12 * S) & (np.arange(cv.H)[:, None] > ypan + 2 * S)
        t, _ = text_mask(cv, [('R.I.P.', 10, 4), ('IN LOVING MEMORY', 6, 3), ('1849 - 1907', 6, 0)], cx, ypan / S + 14, bw / S * 0.7, rng, 0.45)
        eng = np.maximum(g.astype(np.float32), t); rough = 1.3
    elif kind == 'urn':
        parts, ytop, (ccx, yb, bw, bh) = urn_parts(cv, rng)
        mask, hf = combine(parts); span = 58
        t, _ = text_mask(cv, [('R.I.P.', 7, 2), ('1902', 6, 0)], cx, yb / S + 14, 30, rng, 0.3)
        eng = t
    else:                                                                       # wood
        parts, ytop, (ccx, ay, sw) = wood_parts(cv, rng, p.get('low', False))
        mask, hf = combine(parts); span = 44; rough = 1.4
        im = cv.new(); d = ImageDraw.Draw(im)
        for _ in range(3):                                                      # nails and splits
            xx = cx + rng.uniform(-sw * 0.25, sw * 0.25); yy = ay + rng.uniform(-sw * 0.3, sw * 0.3)
            d.ellipse([xx - S, yy - S, xx + S, yy + S], fill=255)
        eng = np.asarray(im, np.float32) / 255
    sink = p.get('sink', 0)
    rgba = render(cv, mask, hf, mat, rng, eng=eng, rough=rough, moss=1.0 if kind != 'wood' else 0.6)
    if sink:                                                                    # half sunk: the lower part is gone
        rgba[int(cv.BOT - sink * S):, :, 3] = 0
    im = finish(cv, rgba, rng, span, tilt=tilt, grass=1.0, mound=1.0 + (0.8 if sink else 0))
    return to_sprite(cv, im)


def pack565(im):
    a = np.asarray(im, np.uint8)
    r, g, b, al = a[..., 0].astype(np.uint16), a[..., 1].astype(np.uint16), a[..., 2].astype(np.uint16), a[..., 3]
    v = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)
    v = np.where(v == 0xF81F, v ^ 1, v)
    v = np.where(al < 128, 0xF81F, v).astype('<u2')
    return v.tobytes()


def write_sheet(path, frames, cv):
    with open(path, 'wb') as f:
        f.write(b'ZS01' + struct.pack('<7H', len(frames), cv.w, cv.h, LV, int(cv.w * 1000 / PPM), int(cv.h * 1000 / PPM), int((cv.h - cv.bot) * 1000 / PPM)))
        for l in range(LV):
            for im in frames:
                f.write(pack565(im.resize((cv.w >> l, cv.h >> l), Image.BOX) if l else im))


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    cv = Cv(160, 240)
    frames = [stone(cv, i) for i in range(len(SPECS))]
    write_sheet(os.path.join(out, 'stones.zs'), frames, cv)
    sheet = Image.new('RGBA', (cv.w * 8, cv.h * 3), (46, 48, 70, 255))
    for i, im in enumerate(frames):
        sheet.alpha_composite(im, ((i % 8) * cv.w, (i // 8) * cv.h))
    sheet.convert('RGB').save(os.path.join(out, 'stones_preview.png'))
    print('stones.zs', os.path.getsize(os.path.join(out, 'stones.zs')) // 1024, 'KB')


if __name__ == '__main__':
    main()
