#!/usr/bin/env python3
"""Graveyard dressing (0.28): writes assets/crypt.zs and assets/props.zs (same layout as stones.zs). Needs numpy, Pillow, scipy;
imports the lighting and packing code of stone_gen.py.

crypt.zs, canvas 448 x 352 px at 128 px per metre (3.5 m x 2.75 m), ground line 6 px above the bottom:
  0 mausoleum with a pediment, pilasters and an iron-barred door, a cross on top
  1 smaller tomb house with a stepped roof, an arched door and a cross
props.zs, canvas 256 x 160 px (2.0 m x 1.25 m), ground line 6 px above the bottom:
  0 open grave (dark pit, spoil heap, shovel, plank)   1 fresh mound with a leaning wooden cross and a dead wreath
  2 flat ledger slab with dead flowers                 3 iron lantern with a candle (the game draws the glow)
  4 railing panel, bars bent and leaning               5 railing panel fallen over
Usage: python3 tools/grave_props_gen.py OUT_DIR [PREVIEW_DIR]"""
import math, os, sys
import numpy as np
from PIL import Image, ImageDraw
from scipy.ndimage import gaussian_filter, distance_transform_edt

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import stone_gen as sg
from stone_gen import S, Cv, noise, sstep, draw_part, poly, combine, render, finish, to_sprite

sg.MATS['dirt'] = dict(col=(64, 55, 48), pit=2.6, streak=0.0, moss=0.0, lich=0.0, algae=0.0)
sg.MATS['iron'] = dict(col=(52, 54, 60), pit=0.6, streak=0.3, moss=0.0, lich=0.0, algae=0.0)


def to_img(a):
    return Image.fromarray(a, 'RGBA')


def comp(base, layer):
    base.alpha_composite(layer)
    return base


def door_fill(cv, rgba, D, rng, bars=True, glow=True):
    """Paints the doorway of a tomb: black inside with a faint cold light, iron bars, a shadowed jamb."""
    H, W = cv.H, cv.W
    ys, xs = np.mgrid[0:H, 0:W].astype(np.float32)
    ys0 = np.where(D.any(1))[0]; xs0 = np.where(D.any(0))[0]
    y0, y1, x0, x1 = ys0[0], ys0[-1], xs0[0], xs0[-1]
    t = np.clip((ys - y0) / max(1, y1 - y0), 0, 1)
    inner = np.array((7, 8, 11), np.float32) * np.ones((H, W, 1), np.float32)
    if glow:
        g = np.exp(-(((xs - (x0 + x1) / 2) / ((x1 - x0) * 0.35)) ** 2 + ((ys - (y0 + (y1 - y0) * 0.65)) / ((y1 - y0) * 0.4)) ** 2))
        inner += g[..., None] * np.array((7, 15, 16), np.float32)
    inner *= (1 - 0.3 * t[..., None])
    e = distance_transform_edt(D).astype(np.float32)
    inner *= (0.55 + 0.45 * np.clip(e / (4 * S), 0, 1))[..., None]                 # jamb shadow
    out = rgba.copy()
    out[D, :3] = np.clip(inner[D], 0, 255).astype(np.uint8)
    out[D, 3] = 255
    if bars:
        im = Image.new('L', (W, H), 0); d = ImageDraw.Draw(im)
        pitch = 7.5 * S
        x = x0 + pitch * 0.6
        while x < x1:
            d.rectangle([x, y0, x + 2.0 * S, y1], fill=255); x += pitch
        for yb in (y0 + 0.22 * (y1 - y0), y0 + 0.62 * (y1 - y0)):
            d.rectangle([x0, yb, x1, yb + 2.4 * S], fill=255)
        bm = (np.asarray(im) > 127) & D
        edge = np.roll(bm, 1, 1) ^ bm
        rust = noise(H, W, 1.5 * S, rng)
        col = np.array((34, 35, 40), np.float32) * np.ones((H, W, 1), np.float32)
        col += (np.clip(rust, 0, 3)[..., None] * np.array((11, 5, 1), np.float32))
        col += (np.roll(bm, -1, 1) ^ bm)[..., None] * np.array((30, 34, 44), np.float32)        # moon catches the right edge
        out[bm, :3] = np.clip(col[bm], 0, 255).astype(np.uint8)
    return out


def crypt_a(cv, rng):
    cx, by, u = cv.cx, cv.BOT, S
    parts = []
    for i, (w, h) in enumerate(((236, 7), (222, 7), (208, 7))):                      # three steps
        y = by - i * 6 * u
        parts.append(draw_part(cv, lambda d, w=w, y=y: d.rectangle([cx - w / 2 * u, y - 7 * u, cx + w / 2 * u, y], fill=255), 5, 2))
    yb = by - 18 * u
    bw, bh = 184 * u, 104 * u
    parts.append(draw_part(cv, lambda d: d.rectangle([cx - bw / 2, yb - bh, cx + bw / 2, yb], fill=255), 16, 4))
    for sd in (-1, 1):                                                               # pilasters
        parts.append(draw_part(cv, lambda d, sd=sd: d.rectangle([cx + sd * 74 * u - 8 * u, yb - bh, cx + sd * 74 * u + 8 * u, yb], fill=255), 22, 3))
        parts.append(draw_part(cv, lambda d, sd=sd: d.rectangle([cx + sd * 74 * u - 11 * u, yb - 6 * u, cx + sd * 74 * u + 11 * u, yb], fill=255), 24, 2))
        parts.append(draw_part(cv, lambda d, sd=sd: d.rectangle([cx + sd * 74 * u - 11 * u, yb - bh - 3 * u, cx + sd * 74 * u + 11 * u, yb - bh + 5 * u], fill=255), 24, 2))
    parts.append(draw_part(cv, lambda d: d.rectangle([cx - 100 * u, yb - bh - 14 * u, cx + 100 * u, yb - bh + 2 * u], fill=255), 26, 3))      # entablature
    parts.append(poly(cv, [(cx - 102 * u, yb - bh - 14 * u), (cx, yb - bh - 52 * u), (cx + 102 * u, yb - bh - 14 * u)], 20, 5))             # pediment
    parts.append(poly(cv, [(cx - 70 * u, yb - bh - 17 * u), (cx, yb - bh - 44 * u), (cx + 70 * u, yb - bh - 17 * u)], 12, 3))
    yc = yb - bh - 52 * u
    parts.append(draw_part(cv, lambda d: d.rectangle([cx - 3 * u, yc - 28 * u, cx + 3 * u, yc + 2 * u], fill=255), 8, 2))
    parts.append(draw_part(cv, lambda d: d.rectangle([cx - 11 * u, yc - 20 * u, cx + 11 * u, yc - 14 * u], fill=255), 8, 2))
    mask, hf = combine(parts)
    dw, dh = 54 * u, 78 * u
    D_im = cv.new(); dd = ImageDraw.Draw(D_im)
    dd.rectangle([cx - dw / 2, yb - dh + dw / 2, cx + dw / 2, yb], fill=255)
    dd.pieslice([cx - dw / 2, yb - dh, cx + dw / 2, yb - dh + dw], 180, 360, fill=255)
    D = (np.asarray(D_im) > 127) & mask
    hf = np.where(D, hf * 0.3, hf)
    t, _ = sg.text_mask(cv, [('REST IN PEACE', 7, 0)], cx, (yb - bh - 11 * u) / u, 150, rng, 0.3)
    arch = distance_transform_edt(~D).astype(np.float32)
    eng = np.maximum(t, ((arch > 3 * u) & (arch < 4.3 * u) & (np.arange(cv.H)[:, None] < yb - 5 * u)).astype(np.float32))
    rgba = render(cv, mask, hf, 'lime', rng, eng=eng, rough=0.8, moss=1.2)
    rgba = door_fill(cv, rgba, D, rng)
    return finish(cv, rgba, rng, 230, tilt=0, grass=2.0, mound=0.6)


def crypt_b(cv, rng):
    cx, by, u = cv.cx, cv.BOT, S
    parts = []
    for i, w in enumerate((180, 168)):
        y = by - i * 6 * u
        parts.append(draw_part(cv, lambda d, w=w, y=y: d.rectangle([cx - w / 2 * u, y - 7 * u, cx + w / 2 * u, y], fill=255), 5, 2))
    yb = by - 12 * u
    bw, bh = 140 * u, 84 * u
    parts.append(draw_part(cv, lambda d: d.rectangle([cx - bw / 2, yb - bh, cx + bw / 2, yb], fill=255), 16, 4))
    for sd in (-1, 1):
        parts.append(draw_part(cv, lambda d, sd=sd: d.rectangle([cx + sd * (bw / 2 - 5 * u) - 7 * u, yb - bh, cx + sd * (bw / 2 - 5 * u) + 7 * u, yb], fill=255), 21, 3))
    for i, (w, h) in enumerate(((160, 10), (130, 12), (100, 12), (70, 12))):         # stepped roof
        y = yb - bh - u * sum(x[1] for x in ((160, 10), (130, 12), (100, 12), (70, 12))[:i])
        parts.append(draw_part(cv, lambda d, w=w, h=h, y=y: d.rectangle([cx - w / 2 * u, y - h * u, cx + w / 2 * u, y + 2 * u], fill=255), 14 + i * 3, 2.5))
    yt = yb - bh - 46 * u
    parts.append(draw_part(cv, lambda d: d.rectangle([cx - 3 * u, yt - 30 * u, cx + 3 * u, yt + 1 * u], fill=255), 8, 2))
    parts.append(draw_part(cv, lambda d: d.rectangle([cx - 11 * u, yt - 22 * u, cx + 11 * u, yt - 16 * u], fill=255), 8, 2))
    mask, hf = combine(parts)
    dw, dh = 40 * u, 58 * u
    D_im = cv.new(); dd = ImageDraw.Draw(D_im)
    dd.rectangle([cx - dw / 2, yb - dh + dw / 2, cx + dw / 2, yb], fill=255)
    dd.pieslice([cx - dw / 2, yb - dh, cx + dw / 2, yb - dh + dw], 180, 360, fill=255)
    D = (np.asarray(D_im) > 127) & mask
    hf = np.where(D, hf * 0.3, hf)
    arch = distance_transform_edt(~D).astype(np.float32)
    eng = ((arch > 3 * u) & (arch < 4.3 * u) & (np.arange(cv.H)[:, None] < yb - 5 * u)).astype(np.float32)
    rgba = render(cv, mask, hf, 'granite', rng, eng=eng, rough=1.0, moss=1.3)
    rgba = door_fill(cv, rgba, D, rng, bars=True, glow=False)
    return finish(cv, rgba, rng, 180, tilt=0, grass=1.6, mound=0.6)


# ---------------------------------------------------------------- props
def lit_dirt(cv, hf, rng, soft=1.0):
    mask = hf > 1.5 * S
    return render(cv, mask, hf, 'dirt', rng, rough=2.0, moss=0.0), mask


def open_grave(cv, rng):
    H, W, u = cv.H, cv.W, S
    cx, by = cv.cx, cv.BOT
    ys, xs = np.mgrid[0:H, 0:W].astype(np.float32)
    yf, yn = by - 74 * u, by - 22 * u
    t = np.clip((ys - yf) / (yn - yf), 0, 1)
    halfw = (50 + 9 * t) * u
    hx = cx - 22 * u
    inside = (ys >= yf) & (ys <= yn) & (np.abs(xs - hx) < halfw)
    edge = distance_transform_edt(inside).astype(np.float32)
    lipw = 7 * u
    outer = (ys >= yf - 5 * u) & (ys <= yn + 6 * u) & (np.abs(xs - hx) < halfw + lipw)
    n = noise(H, W, 1.3 * S, rng)
    ring = outer & ~inside
    # pit: far wall (earth) in the upper part, black below
    wall = np.clip(1 - (ys - yf) / (24 * u), 0, 1)
    pit = np.array((7, 7, 9), np.float32) + wall[..., None] * np.array((26, 21, 18), np.float32) * (0.7 + 0.3 * n[..., None])
    lipcol = np.array((66, 57, 50), np.float32) * (0.78 + 0.28 * n[..., None])
    lipcol *= (1 + 0.28 * np.clip((yn - ys) / (yn - yf), 0, 1))[..., None] * 0.0 + 1.0
    nearlip = (ys > yn - 2 * u)
    lipcol = np.where(nearlip[..., None], lipcol * 1.25, lipcol)
    out = np.zeros((H, W, 4), np.uint8)
    out[ring, :3] = np.clip(lipcol[ring], 0, 255).astype(np.uint8)
    out[inside, :3] = np.clip(pit[inside], 0, 255).astype(np.uint8)
    out[outer, 3] = 255
    # spoil heap on the right
    hf = np.zeros((H, W), np.float32)
    for dx_, dy_, sx, sy, a in ((70, 24, 36, 26, 30), (92, 14, 28, 20, 22), (50, 12, 26, 16, 16), (108, 10, 18, 14, 12)):
        gx, gy = cx + dx_ * u, by - dy_ * u
        hf += a * u * np.exp(-(((xs - gx) / (sx * u * 0.7)) ** 2 + ((ys - gy) / (sy * u * 0.7)) ** 2))
    hf *= (ys < by + 2 * u)
    heap, hm = lit_dirt(cv, hf, rng)
    heap[~hm, 3] = 0
    o = to_img(out); h = to_img(heap)
    o.alpha_composite(h)
    d = ImageDraw.Draw(o)
    sx0 = cx + 84 * u                                                                    # shovel stuck in the heap
    d.line([sx0, by - 20 * u, sx0 + 14 * u, by - 88 * u], fill=(86, 70, 52, 255), width=int(3.2 * u))
    d.line([sx0 + 14 * u, by - 88 * u, sx0 + 14.5 * u, by - 92 * u], fill=(50, 42, 34, 255), width=int(5 * u))
    d.polygon([(sx0 - 7 * u, by - 20 * u), (sx0 + 7 * u, by - 20 * u), (sx0 + 4 * u, by - 3 * u), (sx0, by + 1 * u), (sx0 - 4 * u, by - 3 * u)], fill=(78, 80, 88, 255))
    d.line([sx0 + 6.5 * u, by - 20 * u, sx0 + 3.5 * u, by - 3 * u], fill=(124, 128, 140, 255), width=int(1.2 * u))
    px0 = cx - 100 * u                                                                   # a plank beside the pit
    d.polygon([(px0, by - 6 * u), (px0 + 50 * u, by - 16 * u), (px0 + 52 * u, by - 11 * u), (px0 + 3 * u, by + 0 * u)], fill=(78, 68, 58, 255))
    d.polygon([(px0, by - 6 * u), (px0 + 50 * u, by - 16 * u), (px0 + 50 * u, by - 17.5 * u), (px0 - 1 * u, by - 7.5 * u)], fill=(112, 100, 86, 255))
    return finish2(cv, o, rng)


def finish2(cv, im, rng, grass=1.4):
    """Dead grass and leaves along the lower edge of a flat object, no mound."""
    d = ImageDraw.Draw(im)
    pal = [(46, 62, 38), (60, 74, 42), (88, 80, 54), (72, 64, 46), (52, 56, 36)]
    arr = np.asarray(im)[..., 3] > 0
    ys, xs = np.where(arr)
    for _ in range(int(60 * grass)):
        i = rng.integers(len(ys))
        gx, gy = xs[i] + rng.normal(0, 2 * S), ys[i]
        if gy < cv.BOT - 24 * S:
            continue
        gh = rng.uniform(5, 14) * S; a = rng.uniform(-0.6, 0.6)
        c = pal[int(rng.integers(len(pal)))]; c = tuple(int(v * rng.uniform(0.75, 1.15)) for v in c) + (255,)
        d.line([gx, gy + 1.5 * S, gx + gh * math.sin(a), gy + 1.5 * S - gh], fill=c, width=max(1, S // 2 + 1))
    return im


def fresh_mound(cv, rng):
    H, W, u = cv.H, cv.W, S
    cx, by = cv.cx, cv.BOT
    ys, xs = np.mgrid[0:H, 0:W].astype(np.float32)
    hf = 26 * u * np.exp(-(((xs - cx) / (88 * u * 0.7)) ** 2 + ((ys - (by - 10 * u)) / (24 * u * 0.7)) ** 2) * 1.0)
    hf *= (ys < by + 2 * u)
    mound, mm = lit_dirt(cv, hf, rng)
    mound[~mm, 3] = 0
    im = to_img(mound)
    d = ImageDraw.Draw(im)
    # leaning wooden cross at the head of the mound
    cs = Cv(cv.w, cv.h)
    parts, ytop, (ccx, ay, sw) = sg.wood_parts(cs, rng, False)
    m, h = combine(parts)
    cross = render(cs, m, h, 'wood', rng, rough=1.4, moss=0.3)
    cross = to_img(cross).rotate(9, center=(cv.cx + 44 * u, by - 12 * u), resample=Image.BICUBIC)
    cross = cross.transform(cross.size, Image.AFFINE, (1, 0, -44 * u, 0, 1, 0), Image.BICUBIC)
    im.alpha_composite(cross)
    d = ImageDraw.Draw(im)
    # dead wreath: a ring of dry leaves and a few brown blooms lying on the mound
    wx, wy = cx - 20 * u, by - 22 * u
    for k in range(70):
        a = rng.uniform(0, 2 * math.pi); r = rng.normal(1.0, 0.09)
        x, y = wx + math.cos(a) * 24 * u * r, wy + math.sin(a) * 8 * u * r
        c = [(58, 52, 40), (72, 60, 44), (44, 48, 34), (84, 64, 52)][int(rng.integers(4))]
        d.ellipse([x - 2.6 * u, y - 1.3 * u, x + 2.6 * u, y + 1.3 * u], fill=tuple(int(v * rng.uniform(.8, 1.15)) for v in c) + (255,))
    for k in range(7):
        a = rng.uniform(0, 2 * math.pi)
        x, y = wx + math.cos(a) * 24 * u, wy + math.sin(a) * 8 * u
        d.ellipse([x - 2.6 * u, y - 1.8 * u, x + 2.6 * u, y + 1.8 * u], fill=(92, 56, 56, 255))
    for k in range(6):                                                                   # scattered petals
        x, y = cx + rng.normal(0, 40 * u), by - 12 * u + rng.normal(0, 7 * u)
        d.ellipse([x - 1.6 * u, y - 0.9 * u, x + 1.6 * u, y + 0.9 * u], fill=(98, 80, 84, 255))
    return finish2(cv, im, rng)


def ledger(cv, rng):
    H, W, u = cv.H, cv.W, S
    cx, by = cv.cx, cv.BOT
    ys, xs = np.mgrid[0:H, 0:W].astype(np.float32)
    yt, yb2 = by - 44 * u, by - 12 * u
    tt = np.clip((ys - yt) / (yb2 - yt), 0, 1)
    halfw = (74 + 14 * tt) * u
    topf = (ys >= yt) & (ys <= yb2) & (np.abs(xs - cx) < halfw)
    front = (ys > yb2) & (ys <= yb2 + 9 * u) & (np.abs(xs - cx) < 88 * u)
    mask = topf | front
    hf = np.where(topf, 6 * u, 0) + np.where(front, 4 * u, 0)
    t, _ = sg.text_mask(cv, [('IN LOVING MEMORY', 5, 0)], cx, (yt + 8 * u) / u, 100, rng, 0.5)
    e = distance_transform_edt(topf).astype(np.float32)
    eng = np.maximum(t * 0.0, (np.abs(e - 5 * u) < 0.7 * u).astype(np.float32) * topf)
    rgba = render(cv, mask, hf, 'lime', rng, eng=eng, rough=1.6, moss=1.5)
    rgba[front, :3] = (rgba[front, :3] * 0.45).astype(np.uint8)
    im = to_img(rgba)
    d = ImageDraw.Draw(im)
    # a bunch of dead flowers lying across the slab
    for k in range(13):
        x0 = cx - 30 * u + rng.normal(0, 3 * u); y0 = yb2 - 8 * u + rng.normal(0, 2 * u)
        x1 = x0 + rng.uniform(26, 42) * u; y1 = y0 - rng.uniform(-2, 8) * u
        d.line([x0, y0, x1, y1], fill=(54, 58, 38, 255), width=max(1, int(1.1 * u)))
        c = [(96, 76, 80), (110, 96, 78), (84, 60, 64), (70, 64, 54)][int(rng.integers(4))]
        d.ellipse([x1 - 2.6 * u, y1 - 1.9 * u, x1 + 2.6 * u, y1 + 1.9 * u], fill=c + (255,))
    d.polygon([(cx - 36 * u, yb2 - 5 * u), (cx - 28 * u, yb2 - 7 * u), (cx - 28 * u, yb2 - 1 * u), (cx - 36 * u, yb2 + 0 * u)], fill=(64, 52, 40, 255))   # twine
    return finish2(cv, im, rng)


def lantern(cv, rng):
    H, W, u = cv.H, cv.W, S
    cx, by = cv.cx, cv.BOT
    im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    x = cx
    iron = (36, 38, 44, 255); hi = (84, 90, 104, 255)
    d.polygon([(x - 9 * u, by), (x + 9 * u, by), (x + 8 * u, by - 3 * u), (x - 8 * u, by - 3 * u)], fill=iron)
    d.polygon([(x - 8 * u, by - 3 * u), (x + 8 * u, by - 3 * u), (x + 9 * u, by - 22 * u), (x - 9 * u, by - 22 * u)], fill=(228, 176, 96, 255))   # glass lit from inside
    d.rectangle([x - 9 * u, by - 22 * u, x + 9 * u, by - 20 * u], fill=iron)
    d.polygon([(x - 11 * u, by - 22 * u), (x + 11 * u, by - 22 * u), (x + 5 * u, by - 30 * u), (x - 5 * u, by - 30 * u)], fill=iron)
    d.ellipse([x - 3 * u, by - 36 * u, x + 3 * u, by - 29 * u], outline=iron[:3] + (255,), width=int(1.6 * u))
    d.line([x - 9 * u, by - 22 * u, x - 8 * u, by - 3 * u], fill=iron, width=int(1.8 * u))
    d.line([x + 9 * u, by - 22 * u, x + 8 * u, by - 3 * u], fill=hi, width=int(1.2 * u))
    d.line([x, by - 22 * u, x, by - 3 * u], fill=iron, width=int(1.4 * u))
    d.rectangle([x - 1.6 * u, by - 15 * u, x + 1.6 * u, by - 3 * u], fill=(250, 232, 190, 255))                                                 # candle
    d.ellipse([x - 2.2 * u, by - 20 * u, x + 2.2 * u, by - 14 * u], fill=(255, 246, 214, 255))
    return finish(cv, np.asarray(im).copy(), rng, 30, tilt=0, grass=0.8, mound=0.5)


def rail_panel(cv, rng, fallen):
    H, W, u = cv.H, cv.W, S
    cx, by = cv.cx, cv.BOT
    m = Image.new('L', (W, H), 0); d = ImageDraw.Draw(m)
    n = 13
    for i in range(n):
        if rng.random() < 0.16:
            continue
        x = cx + (i - n / 2) * 9.6 * u
        h = rng.uniform(86, 100) * u
        if fallen:
            a = math.radians(rng.uniform(72, 82)); x1 = x + math.cos(a) * h * -1; y1 = by - 4 * u - math.sin(a) * h * 0.22
            d.line([x, by - 4 * u, x1, y1], fill=255, width=int(2.4 * u))
        else:
            lean = rng.uniform(-3, 3) if rng.random() < 0.6 else rng.uniform(-14, 14)
            x1 = x + math.tan(math.radians(lean)) * h
            d.line([x, by, x1, by - h], fill=255, width=int(2.4 * u))
            d.polygon([(x1 - 2.4 * u, by - h), (x1 + 2.4 * u, by - h), (x1, by - h - 9 * u)], fill=255)
    if not fallen:
        for yr in (by - 22 * u, by - 70 * u):
            d.line([cx - 64 * u, yr, cx + 64 * u, yr + rng.uniform(-3, 3) * u], fill=255, width=int(2.8 * u))
    else:
        d.line([cx - 66 * u, by - 3 * u, cx + 64 * u, by - 8 * u], fill=255, width=int(3 * u))
    mk = np.asarray(m) > 127
    big = gaussian_filter(mk.astype(np.float32), 0.6 * u)
    mk = big > 0.45
    xs = np.arange(W, dtype=np.float32)[None, :]
    sh = np.zeros((H, W), np.float32)
    right = mk & ~np.roll(mk, 2 * u, 1) == False
    rust = noise(H, W, 2 * S, rng)
    col = np.array((30, 32, 38), np.float32) * np.ones((H, W, 1), np.float32)
    col += np.clip(rust, 0, 3)[..., None] * np.array((14, 6, 1), np.float32)
    lit = mk & ~np.roll(mk, -2, 1)
    col += lit[..., None] * np.array((52, 56, 68), np.float32)
    col *= (0.7 + 0.3 * np.clip(1 - (by - np.arange(H, dtype=np.float32)[:, None]) / (110 * u), 0, 1))[..., None]
    a = np.dstack([np.clip(col, 0, 255).astype(np.uint8), (mk * 255).astype(np.uint8)])
    return finish2(cv, to_img(a), rng, grass=0.6)


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    out = sys.argv[1]
    prev = sys.argv[2] if len(sys.argv) > 2 else out
    os.makedirs(out, exist_ok=True); os.makedirs(prev, exist_ok=True)
    cc = Cv(448, 352)
    crypts = [to_sprite(cc, crypt_a(cc, np.random.default_rng(77))), to_sprite(cc, crypt_b(cc, np.random.default_rng(78)))]
    sg.write_sheet(os.path.join(out, 'crypt.zs'), crypts, cc)
    cp = Cv(256, 160)
    props = [to_sprite(cp, open_grave(cp, np.random.default_rng(81))), to_sprite(cp, fresh_mound(cp, np.random.default_rng(82))),
             to_sprite(cp, ledger(cp, np.random.default_rng(83))), to_sprite(cp, lantern(cp, np.random.default_rng(84))),
             to_sprite(cp, rail_panel(cp, np.random.default_rng(85), False)), to_sprite(cp, rail_panel(cp, np.random.default_rng(86), True))]
    sg.write_sheet(os.path.join(out, 'props.zs'), props, cp)
    sheet = Image.new('RGBA', (cp.w * 3, cp.h * 2), (46, 48, 70, 255))
    for i, im in enumerate(props):
        sheet.alpha_composite(im, ((i % 3) * cp.w, (i // 3) * cp.h))
    sheet.convert('RGB').save(os.path.join(prev, 'props_preview.png'))
    sh2 = Image.new('RGBA', (cc.w * 2, cc.h), (46, 48, 70, 255))
    for i, im in enumerate(crypts):
        sh2.alpha_composite(im, (i * cc.w, 0))
    sh2.convert('RGB').save(os.path.join(prev, 'crypt_preview.png'))
    for n in ('crypt.zs', 'props.zs'):
        print(n, os.path.getsize(os.path.join(out, n)) // 1024, 'KB')


if __name__ == '__main__':
    main()
