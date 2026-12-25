#!/usr/bin/env python3
"""Draws the airdrop supply crate and its collapsed parachute (original art, no real markings) and packs them as
assets/crate.zs (same layout as stones.zs). Needs numpy, Pillow, scipy.
Frames (all 256 x 160 px at 128 px per metre = 2.0 m x 1.25 m, ground line 4 px above the bottom):
  0 crate, open, lid propped up behind, ammo boxes inside
  1 the same with a pistol lying on the ammo boxes (the first crate of a run)
  2 the collapsed parachute: a low heap of folded canopy with cords running toward the crate (drawn beside it, left edge = crate side)
The green flare burns on the crate, so the art is already lit green from the top and toward the flare; the game adds the
flickering glow, smoke and ground light. The crate stands in the middle of its frame, 0.9 m wide, 0.5 m tall.
Usage: python3 tools/crate_gen.py OUT_DIR   (also writes crate_preview.png; delete it before packaging)"""
import os, struct, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
from scipy.ndimage import gaussian_filter

W, H, LV, S, PPM = 256, 160, 4, 2, 128
BOT = H - 4
GREEN = np.array([0.10, 0.95, 0.26], np.float32)       # how much the flare light multiplies each channel
NIGHT = np.array([0.66, 0.72, 0.90], np.float32)       # cold moonlight on everything the flare does not reach
FLX, FLY = W * S // 2 + 26, (BOT - 64 - 8) * S          # the flare stick: top of the crate, a little right of centre


def noise(h, w, sig, rng):
    n = gaussian_filter(rng.standard_normal((h, w)).astype(np.float32), sig)
    return (n - n.mean()) / (n.std() + 1e-6)


def light(h, w, cx, cy, sx, sy, k=1.0):
    y, x = np.mgrid[0:h, 0:w].astype(np.float32)
    return k * np.exp(-((x - cx) ** 2 / (2 * sx * sx) + (y - cy) ** 2 / (2 * sy * sy)))


def lit(img, lk, extra=None):
    """img float RGB 0-255; lk: green light strength per pixel. Night light plus the green flare."""
    c = img * NIGHT[None, None, :] + img * GREEN[None, None, :] * lk[..., None]
    if extra is not None:
        c = c + extra
    return np.clip(c, 0, 255)


GLYPH = {
    'A': ["01110", "10001", "10001", "11111", "10001", "10001", "10001"],
    'M': ["10001", "11011", "10101", "10101", "10001", "10001", "10001"],
    'O': ["01110", "10001", "10001", "10001", "10001", "10001", "01110"],
}


def stencil(d, text, x0, y0, px, col):
    """Blocky stencil letters with the bridges left out, so they read as sprayed through a plate."""
    x = x0
    for ch in text:
        g = GLYPH[ch]
        for j, row in enumerate(g):
            for i, c in enumerate(row):
                if c == '1':
                    d.rectangle([x + i * px, y0 + j * px, x + (i + 1) * px - 2, y0 + (j + 1) * px - 2], fill=col)
        x += px * 6


def crate_front(rng, w, h):
    """Weathered olive painted planks: returns (rgb float image, ids). Paint chips show grey wood."""
    base = np.zeros((h, w, 3), np.float32)
    paint = np.array([84, 92, 56], np.float32)
    wood = np.array([128, 104, 76], np.float32)
    grain = noise(h, w, (0.8, 14), rng)
    chip = noise(h, w, 5, rng) + 0.5 * noise(h, w, 1.6, rng)
    p = (chip < 1.15)[..., None]
    base[:] = np.where(p, paint * (1 + 0.10 * grain[..., None]), wood * (1 + 0.16 * grain[..., None]))
    # dirt and rain streaks, darker toward the foot
    streak = noise(h, w, (18, 1.2), rng)
    base *= (1 - 0.10 * np.clip(streak, 0, 3))[..., None]
    base *= (0.8 + 0.2 * (1 - np.linspace(0, 1, h)[:, None] ** 2))[..., None]
    return base


def crate_image(pistol, rng):
    w, h = W * S, H * S
    cx, gy = w // 2, BOT * S
    FW, FH, TD = 230, 128, 40                       # front width, front height, depth of the top face as drawn (px at SS)
    x0, x1, yt = cx - FW // 2, cx + FW // 2, gy - FH
    out = np.zeros((h, w, 3), np.float32)
    alpha = Image.new('L', (w, h), 0)
    ad = ImageDraw.Draw(alpha)

    # --- lid, propped against the back and leaning up and right (we see its outer, unlit face)
    lid = [(x0 + 8, yt - TD + 2), (x1 - 14, yt - TD + 2), (x1 + 6, yt - TD - 62), (x0 + 26, yt - TD - 70)]
    ad.polygon(lid, fill=255)
    # --- crate body: front face, top face, short right side hinted by a darker strip
    top = [(x0, yt), (x1, yt), (x1 - 8, yt - TD), (x0 + 8, yt - TD)]
    ad.polygon(top, fill=255)
    ad.rectangle([x0, yt, x1, gy], fill=255)
    alpha_a = np.asarray(alpha, np.float32) / 255

    front = crate_front(rng, w, h)
    yy, xx = np.mgrid[0:h, 0:w].astype(np.float32)
    img = front.copy()
    # plank seams and end battens on the front
    seam = np.zeros((h, w), np.float32)
    for k in (1, 2):
        y = yt + FH * k // 3
        seam[(yy > y - 2) & (yy < y + 2)] = 1
    for xb in (x0 + 22, x1 - 22):
        seam[(xx > xb - 2) & (xx < xb + 2) & (yy > yt) & (yy < gy)] = 1
    seam = gaussian_filter(seam, 0.8)
    img *= (1 - 0.55 * seam)[..., None]
    # raised edge strips (battens) a little lighter on top
    # steel corner brackets and two latches
    im = Image.fromarray(np.clip(img, 0, 255).astype(np.uint8))
    d = ImageDraw.Draw(im)
    steel, steel_hi = (58, 60, 62), (112, 116, 120)
    for sx, sgn in ((x0, 1), (x1, -1)):
        d.rectangle([sx if sgn > 0 else sx - 30, yt, sx + 30 if sgn > 0 else sx, yt + 12], fill=steel)
        d.rectangle([sx if sgn > 0 else sx - 12, yt, sx + 12 if sgn > 0 else sx, yt + 44], fill=steel)
        d.rectangle([sx if sgn > 0 else sx - 30, gy - 12, sx + 30 if sgn > 0 else sx, gy], fill=steel)
        d.rectangle([sx if sgn > 0 else sx - 12, gy - 44, sx + 12 if sgn > 0 else sx, gy], fill=steel)
        d.line([sx + sgn * 2, yt + 1, sx + sgn * 28, yt + 1], fill=steel_hi, width=2)
        for rx, ry in ((6, 6), (22, 6), (6, 36), (6, gy - yt - 8), (22, gy - yt - 6), (6, gy - yt - 36)):
            d.ellipse([sx + sgn * rx - 2, yt + ry - 2, sx + sgn * rx + 2, yt + ry + 2], fill=(34, 34, 36))
    for lx in (cx - 62, cx + 62):                  # latches: a plate, a hasp and a pin
        d.rectangle([lx - 12, yt + 4, lx + 12, yt + 36], fill=steel)
        d.rectangle([lx - 7, yt + 24, lx + 7, yt + 40], fill=(40, 42, 44))
        d.line([lx - 12, yt + 5, lx + 12, yt + 5], fill=steel_hi, width=2)
    # stencil: AMMO in worn off-white, and a brass band
    stencil(d, 'AMMO', cx - 69, yt + 52, 6, (176, 170, 140))
    d.rectangle([cx - 100, yt + 106, cx + 100, yt + 112], fill=(168, 134, 44))
    img = np.asarray(im, np.float32)
    # wear over the stencil and the metal
    wear = (noise(h, w, 1.4, rng) > 0.95).astype(np.float32)
    img = img * (1 - 0.5 * wear[..., None]) + 0.5 * wear[..., None] * np.array([110, 96, 70], np.float32)

    # top face: weathered rim, dark opening, ammo boxes
    topm = Image.new('L', (w, h), 0); ImageDraw.Draw(topm).polygon(top, fill=255)
    tm = np.asarray(topm, np.float32) / 255
    rim = np.array([88, 84, 58], np.float32) * (1 + 0.15 * noise(h, w, (1, 6), rng))[..., None]
    img = img * (1 - tm[..., None]) + rim * tm[..., None]
    pit = [(x0 + 14, yt - 5), (x1 - 14, yt - 5), (x1 - 21, yt - TD + 7), (x0 + 21, yt - TD + 7)]
    pimg = Image.fromarray(np.clip(img, 0, 255).astype(np.uint8))
    pd = ImageDraw.Draw(pimg)
    pd.polygon(pit, fill=(16, 15, 12))
    # two rows of ammo boxes seen from above and in front: olive tin with a brass-coloured end
    for row, (ya, ys) in enumerate(((yt - 6, 17), (yt - 24, 13))):
        n = 5
        span = (x1 - x0 - 44) - row * 12
        bw = span / n
        for i in range(n):
            bx = x0 + 22 + row * 6 + i * bw
            tone = 52 + (i * 37 + row * 11) % 18
            pd.rectangle([bx + 2, ya - ys, bx + bw - 2, ya], fill=(tone, tone + 8, tone - 14))
            pd.rectangle([bx + 2, ya - ys, bx + bw - 2, ya - ys + 3], fill=(tone + 34, tone + 40, tone))
            pd.rectangle([bx + 5, ya - 6 - row * 1, bx + bw - 5, ya - 2], fill=(176, 142, 52))      # brass label
    if pistol == 2:                                      # 0.91: the lupara lying across the boxes: twin barrels, wood forend and grip
        gx, gyy = cx - 6, yt - 20
        pd.line([(gx - 6, gyy + 3), (gx + 70, gyy - 9)], fill=(34, 36, 40), width=11)                                        # barrels
        pd.line([(gx - 6, gyy), (gx + 70, gyy - 12)], fill=(140, 148, 158), width=2)
        pd.line([(gx - 4, gyy + 3), (gx + 70, gyy - 9)], fill=(12, 13, 15), width=1)                                         # the seam between them
        pd.line([(gx + 4, gyy + 9), (gx + 40, gyy + 3)], fill=(128, 72, 34), width=7)                                        # forend
        pd.polygon([(gx - 24, gyy - 1), (gx - 4, gyy - 4), (gx - 2, gyy + 12), (gx - 22, gyy + 14)], fill=(112, 104, 90))    # action
        pd.polygon([(gx - 22, gyy + 1), (gx - 40, gyy + 6), (gx - 62, gyy + 24), (gx - 50, gyy + 31), (gx - 36, gyy + 17), (gx - 22, gyy + 12)], fill=(138, 78, 36))
    elif pistol:                                         # a pistol lying across the boxes, slide to the right, a little turned
        gx, gyy = cx - 12, yt - 18
        pd.polygon([(gx - 34, gyy + 3), (gx + 38, gyy - 7), (gx + 39, gyy - 1), (gx - 33, gyy + 9)], fill=(30, 33, 38))      # slide
        pd.polygon([(gx - 34, gyy + 9), (gx + 34, gyy - 1), (gx + 35, gyy + 4), (gx - 30, gyy + 13)], fill=(22, 24, 28))     # frame
        pd.polygon([(gx - 38, gyy + 4), (gx - 22, gyy + 2), (gx - 20, gyy + 24), (gx - 34, gyy + 26)], fill=(78, 48, 26))     # grip
        pd.line([(gx - 32, gyy + 3), (gx + 37, gyy - 7)], fill=(120, 130, 140), width=2)                                     # edge light
        pd.rectangle([gx + 33, gyy - 11, gx + 37, gyy - 7], fill=(60, 62, 66))                                               # front sight
    img = np.asarray(pimg, np.float32)

    # lid (outer face) over the back: planks with the paint worn, darker (turned away from the flare)
    lm = Image.new('L', (w, h), 0); ImageDraw.Draw(lm).polygon(lid, fill=255)
    lmk = np.asarray(lm, np.float32) / 255
    lidc = crate_front(rng, w, h) * 0.72
    lseam = np.zeros((h, w), np.float32)
    for k in (1, 2, 3):
        y = (yt - TD - 70) + 17 * k
        lseam[(yy > y - 2) & (yy < y + 2)] = 1
    lidc *= (1 - 0.5 * gaussian_filter(lseam, 0.8))[..., None]
    img = np.where(lmk[..., None] > 0.5, lidc, img)
    # re-draw the body over the lid where the body is in front
    body = Image.new('L', (w, h), 0); bd = ImageDraw.Draw(body)
    bd.rectangle([x0, yt, x1, gy], fill=255); bd.polygon(top, fill=255)
    bm = np.asarray(body, np.float32) / 255
    imgb = np.asarray(pimg, np.float32)           # body pixels (front, top, pit, boxes) from the previous composite
    img = np.where(bm[..., None] > 0.5, imgb, img)

    # lighting: the flare sits on top, a little right of centre; the top is lit strongly, the front falls off downward
    lk = light(h, w, FLX, FLY, 120, 80, 0.95) + light(h, w, FLX, FLY - 6, 50, 36, 0.55)
    lk[(yy > yt) & (yy <= gy)] *= 0.65                 # front face faces down and away from the flare
    # the pit and the lid's inside are shadowed by the rim; the front lower part gets a dark foot
    foot = np.clip((yy - (gy - 28)) / 28, 0, 1)
    img = img * (1 - 0.45 * foot[..., None] * (yy <= gy)[..., None])
    img = lit(img, lk)
    # bright flare hot spot on the top rim near the stick
    hot = light(h, w, FLX, FLY + 2, 12, 6, 30.0)
    img = np.clip(img + hot[..., None] * np.array([0.2, 1.0, 0.3], np.float32), 0, 255)
    # contact shadow
    sh = Image.new('L', (w, h), 0); ImageDraw.Draw(sh).ellipse([x0 - 24, gy - 10, x1 + 24, gy + 12], fill=255)
    sh = np.asarray(sh.filter(ImageFilter.GaussianBlur(8)), np.float32) / 255
    a = np.maximum(alpha_a, 0)
    rgba = np.zeros((h, w, 4), np.float32)
    rgba[..., :3] = img
    rgba[..., 3] = a * 255
    # shadow only where the crate is not
    shade = np.clip(sh * 0.55 - a, 0, 1)
    rgba[..., :3] = rgba[..., :3] * a[..., None] + np.array([6, 9, 7], np.float32) * (1 - a[..., None])
    rgba[..., 3] = a * 255
    return Image.fromarray(np.clip(rgba, 0, 255).astype(np.uint8), 'RGBA').resize((W, H), Image.LANCZOS)


def parachute_image(rng):
    """A collapsed canopy lying in folds: pale and faded orange gores, ridges, a few cords running to the left edge."""
    w, h = W * S, H * S
    gy = BOT * S
    x0, x1 = 28, w - 24
    x = np.arange(w, dtype=np.float32)
    t = np.clip((x - x0) / (x1 - x0), 0, 1)
    prof = np.clip(np.sin(np.pi * t), 0, 1) ** 0.8
    ridge = np.abs(noise(1, w, 9, rng))[0]
    hh = (62 * prof * (0.55 + 0.35 * ridge) + 6 * np.sin(x * 0.11 + 2) * prof) * 1.0
    hh[(x < x0) | (x > x1)] = 0
    yy, xx = np.mgrid[0:h, 0:w].astype(np.float32)
    inside = (yy > (gy - hh[None, :])) & (yy <= gy)
    # fold shading: ridges run diagonally, gores alternate
    warp = noise(h, w, 14, rng) * 9
    fold = np.sin((xx + warp * 2 + yy * 0.5) * 0.19) * 0.5 + 0.5
    gore = (np.floor((xx + warp * 2) / 30) % 2).astype(np.float32)
    pale = np.array([150, 144, 116], np.float32)
    rust = np.array([158, 86, 44], np.float32)
    col = pale[None, None, :] * (1 - gore[..., None]) + rust[None, None, :] * gore[..., None]
    col = col * (0.55 + 0.6 * fold[..., None]) * (1 + 0.1 * noise(h, w, 1.2, rng))[..., None]
    # dirt toward the ground, and top-lit by the moon
    col *= (0.7 + 0.3 * np.clip((gy - yy) / 70, 0, 1))[..., None]
    lk = light(h, w, 0, gy - 30, 150, 50, 0.7)             # the flare's light reaches in from the crate side
    img = lit(col, lk)
    im = Image.fromarray(np.clip(img, 0, 255).astype(np.uint8))
    d = ImageDraw.Draw(im)
    a = Image.new('L', (w, h), 0)
    ad = ImageDraw.Draw(a)
    ma = inside.astype(np.uint8) * 255
    a = Image.fromarray(ma).filter(ImageFilter.GaussianBlur(1.2))
    # cords: thin dark lines from the heap's edge toward the crate (left edge of the frame)
    cord = Image.new('L', (w, h), 0)
    cd = ImageDraw.Draw(cord)
    for k, (yo, yl) in enumerate(((18, 4), (30, 2), (44, 6), (8, 1))):
        ys = gy - yo
        pts = [(x0 + 12 + k * 4, ys)]
        for i in range(1, 8):
            px = x0 + 12 + k * 4 - i * 4.4
            pts.append((px, ys + (gy - ys) * (i / 8) ** 1.6 * 0.7 + np.sin(i * 1.3 + k) * 1.6 + yl * 0))
        cd.line(pts, fill=255, width=2)
    cordm = np.asarray(cord, np.float32) / 255
    am = np.asarray(a, np.float32) / 255
    rgb = np.asarray(im, np.float32)
    rgb = rgb * (1 - cordm[..., None]) + np.array([34, 36, 30], np.float32) * cordm[..., None]
    al = np.maximum(am, cordm)
    sh = Image.new('L', (w, h), 0); ImageDraw.Draw(sh).ellipse([x0 - 10, gy - 6, x1 + 10, gy + 10], fill=255)
    sh = np.asarray(sh.filter(ImageFilter.GaussianBlur(7)), np.float32) / 255
    shade = np.clip(sh * 0.5 - al, 0, 1)
    rgba = np.zeros((h, w, 4), np.float32)
    rgba[..., :3] = rgb * al[..., None] + np.array([6, 9, 7], np.float32) * (1 - al[..., None])
    rgba[..., 3] = al * 255
    return Image.fromarray(np.clip(rgba, 0, 255).astype(np.uint8), 'RGBA').resize((W, H), Image.LANCZOS)


def pack565(im):
    out = bytearray()
    for r, g, b, a in (im.get_flattened_data() if hasattr(im, 'get_flattened_data') else im.getdata()):
        if a < 128:
            v = 0xF81F
        else:
            v = (r >> 3) << 11 | (g >> 2) << 5 | (b >> 3)
            if v == 0xF81F:
                v ^= 1
        out += struct.pack('<H', v)
    return out


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    frames = [crate_image(False, np.random.default_rng(404)), crate_image(True, np.random.default_rng(404)),
              parachute_image(np.random.default_rng(405)),
              crate_image(2, np.random.default_rng(404))]
    with open(os.path.join(out, 'crate.zs'), 'wb') as f:
        f.write(b'ZS01' + struct.pack('<7H', len(frames), W, H, LV, int(W * 1000 / PPM), int(H * 1000 / PPM), int((H - BOT) * 1000 / PPM)))
        for l in range(LV):
            for im in frames:
                f.write(pack565(im.resize((W >> l, H >> l), Image.BOX) if l else im))
    sheet = Image.new('RGBA', (W * 4, H), (30, 34, 50, 255))
    for i, im in enumerate(frames):
        sheet.alpha_composite(im, (i * W, 0))
    sheet = sheet.resize((W * 8, H * 2), Image.LANCZOS)
    sheet.convert('RGB').save(os.path.join(out, 'crate_preview.png'))
    print('crate.zs', os.path.getsize(os.path.join(out, 'crate.zs')) // 1024, 'KB')


if __name__ == '__main__':
    main()
