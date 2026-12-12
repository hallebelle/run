/* Step 9: open-field ground (mip-mapped grass) and cloud sky from assets/field.sc, on top of the 1911 pistol sprite, 60 fps timing,
   stress test (Y) and zombie sprites (16-bit, row spans). */
#include <SDL.h>
#include <time.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifndef DEFAULT_FLIP
#define DEFAULT_FLIP 0
#endif
#define W 640
#define H 480
#define HOR 200          /* horizon line, also the aim height */
#define F 400.0f         /* focal length in pixels */
#define EYE 1.6f         /* camera height, metres */
#define FAR_Z 45.0f
#define ZN 14
#define SPEED 4.0f       /* run speed, m/s */
#define MAG 8
#define MAX_SPARE 32
#define FRAME_US 16667   /* 60 fps */

typedef struct { float x, z, flash, fall, phase; int hp, type; } Zombie;

/* Pre-rendered sprites (see tools/). Each has 4 mip levels; frames 0-7 walk, 8-11 fall. */
#define SPR_TYPES 3
#define SPR_LEVELS 4
#define SPR_FRAMES 12
typedef struct {
    int w[SPR_LEVELS], h[SPR_LEVELS];
    float cw, ch, foot;                          /* canvas width, height and foot offset, metres */
    Uint16 *px[SPR_LEVELS][SPR_FRAMES];          /* RGB565, 0xF81F = transparent */
    Uint16 *span[SPR_LEVELS][SPR_FRAMES];        /* per row: first visible column, one past the last */
} Sprite;
static Sprite spr[SPR_TYPES];
static int spr_ok = 0;
static Sprite corn;              /* assets/corn.zs, 12 stalk variants */
static int corn_ok = 0, veg = 2; /* X cycles: 2 full, 1 half, 0 off */

/* Pistol frames (assets/pistol.ps): 0 idle, 1 fire, 2 recoil, 3 slide returning, 4 reload mag out, 5 reload mag in, 6 empty (slide back). */
#define PIS_FRAMES 7
static struct { int w, h; Uint16 *px[PIS_FRAMES], *span[PIS_FRAMES]; } pis;
static int pis_ok = 0;
typedef struct {
    Zombie zed[ZN];
    float camx, dist, time, hurt, cool, reload, kick, boxx, boxz, over;
    int hearts, mag, spare;
} Game;

static Game g;
static long long split[3];      /* microseconds this second: ground and sky, sprites, pistol and HUD */
static unsigned char tex[64][64];
static Uint32 pal[H - HOR][16];
static SDL_Surface *buf;
static int flip = DEFAULT_FLIP, best = 0, stress = 0;
static int SKY[3] = {42, 42, 62};          /* fog colour; assets/field.sc sets it (same value for the day phase) */

static long long now_us(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000000LL + t.tv_nsec / 1000;
}

static float rnd(float a, float b) { return a + (b - a) * (rand() / (float)RAND_MAX); }
static Uint32 rgb(int r, int gr, int b) { return SDL_MapRGB(buf->format, r, gr, b); }

/* Thick fog: clear for the first 1.5 m, then thickening exponentially. */
static float fogf(float z) { return z < 1.5f ? 0 : 1 - expf((1.5f - z) / 8.0f); }

static Uint32 fogged(int r, int gr, int b, float z) {
    float f = fogf(z);
    return rgb(r + (SKY[0] - r) * f, gr + (SKY[1] - gr) * f, b + (SKY[2] - b) * f);
}

/* Every draw call rotates its own coordinates, so no separate rotate pass is needed. */
static void rect(int x, int y, int w, int h, Uint32 c) {
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > W) w = W - x;
    if (y + h > H) h = H - y;
    if (w <= 0 || h <= 0) return;
    SDL_Rect r = { flip ? W - x - w : x, flip ? H - y - h : y, w, h };
    SDL_FillRect(buf, &r, c);
}

static void sky(void) {
    for (int y = 0; y <= HOR; y += 8) {
        float t = y / (float)HOR;
        rect(0, y, W, y + 8 > HOR ? HOR + 1 - y : 8, rgb(70 + 50 * t, 78 + 50 * t, 88 + 44 * t));
    }
}

/* Half horizontal resolution: one texture lookup per two pixels. */
static void ground(float camx) {
    for (int y = HOR + 1; y < H; y++) {
        float z = EYE * F / (y - HOR);
        const Uint32 *c = pal[y - HOR];
        float step = z / F * 32.0f;
        int du = (int)(step * 65536);
        unsigned u = (unsigned)(int)((camx * 16.0f - 160 * step + 4096) * 65536);
        int v = (int)((g.dist + z) * 16.0f) & 63;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        int i = flip ? W - 2 : 0, d = flip ? -2 : 2;
        for (int x = 0; x < W / 2; x++, u += du, i += d) p[i] = p[i + 1] = c[tex[v][(u >> 16) & 63]];
    }
}

/* ---- Open-field scene: assets/field.sc (made by tools/scene_gen.py) ----
   Ground: grass texture kept as a rip-map (width and height halved separately), each screen row picks the level
   that matches how much ground one pixel covers, so far rows are smooth instead of shimmering. Texels are palette
   indices; the palette is fogged once per screen row. Sky: cloud density image (wraps sideways, drifts slowly),
   one 64-entry palette per row between a thin-cloud and a dense-cloud colour. */
#define GW 256
#define GH 512
#define GLU 4
#define GLV 7
#define TPM 32                 /* texels per metre at level 0 */
#define NG 64
#define SKW 512
#define SKCOL 64
#define SKY_DRIFT 2.0f         /* sky image columns (2 px each) per second */
static int scene_ok = 0, nfog = 0;
static unsigned char *scene_blob, *gtex[GLV][GLU], *skyimg;
static unsigned char gcol[NG][3], skyclr[HOR + 1][2][3];
static Uint32 gpal[H - HOR][NG], skypal[HOR + 1][SKCOL];
static unsigned char rlu[H - HOR], rlv[H - HOR];
static float rz[H - HOR];

static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

static int load_scene(const char *name) {
    FILE *f = fopen(name, "rb");
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (size < 24 || size > 64L << 20) { fclose(f); return 0; }
    scene_blob = malloc(size);
    if (!scene_blob || fread(scene_blob, 1, size, f) != (size_t)size) { fclose(f); free(scene_blob); scene_blob = NULL; return 0; }
    fclose(f);
    unsigned short hd[10];
    memcpy(hd, scene_blob + 4, sizeof hd);
    if (memcmp(scene_blob, "SC01", 4) || hd[0] != GW || hd[1] != GH || hd[2] != TPM || hd[3] != NG || hd[4] != GLU ||
        hd[5] != GLV || hd[6] != SKW || hd[7] != HOR + 1 || hd[8] != SKCOL || hd[9] < 1) goto bad;
    long need = 24 + NG * 3 + (long)SKW * (HOR + 1) + 3 + (HOR + 1) * 6;
    for (int lv = 0; lv < GLV; lv++) for (int lu = 0; lu < GLU; lu++) need += (long)(GW >> lu) * (GH >> lv);
    if (size < need) goto bad;
    unsigned char *p = scene_blob + 24;
    memcpy(gcol, p, NG * 3); p += NG * 3;
    for (int lv = 0; lv < GLV; lv++)
        for (int lu = 0; lu < GLU; lu++) { gtex[lv][lu] = p; p += (GW >> lu) * (GH >> lv); }
    skyimg = p; p += SKW * (HOR + 1);
    for (int i = 0; i < 3; i++) SKY[i] = p[i];               /* phase 0: fog colour, then the sky row colours */
    p += 3;
    memcpy(skyclr, p, (HOR + 1) * 6);
    for (int i = 0; i < (long)SKW * (HOR + 1); i++) if (skyimg[i] >= SKCOL) goto bad;
    for (const unsigned char *q = gtex[0][0]; q < skyimg; q++) if (*q >= NG) goto bad;   /* every level, so no stray index can read outside a palette */
    return 1;
bad:
    free(scene_blob); scene_blob = NULL;
    return 0;
}

/* Rebuilds everything that depends on the fog colour. Row tables first, then the fogged palettes. */
static void build_scene(void) {
    nfog = (int)(EYE * F / FAR_Z);                            /* ground rows 1..nfog are fully fogged */
    for (int r = nfog + 1; r < H - HOR; r++) {
        float z = EYE * F / r;
        float hf = z / F * 2 * TPM, vf = z * z / (EYE * F) * TPM;   /* texels covered by one pixel pair / one row at level 0 */
        rz[r] = z;
        rlu[r] = clampi((int)floorf(log2f(hf) + 0.5f), 0, GLU - 1);
        rlv[r] = clampi((int)floorf(log2f(vf) + 0.5f), 0, GLV - 1);
    }
    for (int r = 1; r < H - HOR; r++)
        for (int i = 0; i < NG; i++) gpal[r][i] = fogged(gcol[i][0], gcol[i][1], gcol[i][2], EYE * F / r);
    for (int y = 0; y <= HOR; y++)
        for (int d = 0; d < SKCOL; d++) {
            int c[3];
            for (int k = 0; k < 3; k++) c[k] = skyclr[y][0][k] + (skyclr[y][1][k] - skyclr[y][0][k]) * d / (SKCOL - 1);
            skypal[y][d] = rgb(c[0], c[1], c[2]);
        }
}

static Uint32 moon[HOR + 1][W / 2];       /* light added around the moon, built at start */
static void build_moon(void) {
    for (int y = 0; y <= HOR; y++)
        for (int x = 0; x < W / 2; x++) {
            float dx = x * 2 - 405, dy = y - 28, d2 = dx * dx * 0.6f + dy * dy;
            float a = 0.75f * expf(-d2 / 2500) + 0.25f * expf(-d2 / 14000);
            moon[y][x] = (Uint32)(105 * a) << 16 | (Uint32)(110 * a) << 8 | (Uint32)(125 * a);
        }
}

static void sky_scene(float t) {
    int base = (SKW / 2 - 160 + (int)(t * SKY_DRIFT)) & (SKW - 1);
    for (int y = 0; y <= HOR; y++) {
        const Uint32 *c = skypal[y];
        const unsigned char *s = skyimg + y * SKW;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        int i = flip ? W - 2 : 0, d = flip ? -2 : 2;
        for (int x = 0; x < W / 2; x++, i += d) {
            int v = s[(base + x) & (SKW - 1)];
            Uint32 m = v < SKCOL / 2 ? moon[y][x] : (moon[y][x] >> 1) & 0x7F7F7F;   /* clouds dim it */
            p[i] = p[i + 1] = c[v] + m;
        }
    }
}

static void ground_scene(float camx) {
    rect(0, HOR + 1, W, nfog, rgb(SKY[0], SKY[1], SKY[2]));
    for (int r = nfog + 1; r < H - HOR; r++) {
        int y = HOR + r, lu = rlu[r], lv = rlv[r];
        float z = rz[r], tpu = (float)(TPM >> lu), tpv = TPM / (float)(1 << lv);
        float step = z / F * 2 * tpu;                         /* texels per pixel pair across the row */
        int du = (int)(step * 65536), mask = (GW >> lu) - 1;
        unsigned u = (unsigned)(int)((camx * tpu - 160 * step) * 65536);
        int v = (int)((g.dist + z) * tpv) & ((GH >> lv) - 1);
        const unsigned char *row = gtex[lv][lu] + v * (GW >> lu);
        const Uint32 *c = gpal[r];
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        int i = flip ? W - 2 : 0, d = flip ? -2 : 2;
        for (int x = 0; x < W / 2; x++, u += du, i += d) p[i] = p[i + 1] = c[row[(u >> 16) & mask]];
    }
}

static int load_sheet(const char *name, Sprite *sp) {
    SDL_PixelFormat *pf = buf->format;
    /* The 565 expansion and fog blend below assume the usual 32-bit layout: red 16, green 8, blue 0. */
    if (pf->BitsPerPixel != 32 || pf->Rshift != 16 || pf->Gshift != 8 || pf->Bshift != 0 ||
        pf->Rmask != 0xFF0000 || pf->Gmask != 0xFF00 || pf->Bmask != 0xFF) return 0;
        FILE *f = fopen(name, "rb");
        if (!f) return 0;
        unsigned short hd[7]; char magic[4];
        if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "ZS01", 4) || fread(hd, 2, 7, f) != 7 ||
            hd[0] != SPR_FRAMES || hd[3] != SPR_LEVELS) { fclose(f); return 0; }
        sp->cw = hd[4] / 1000.0f; sp->ch = hd[5] / 1000.0f; sp->foot = hd[6] / 1000.0f;
        for (int l = 0; l < SPR_LEVELS; l++) {
            int w = sp->w[l] = hd[1] >> l, h = sp->h[l] = hd[2] >> l;
            for (int fr = 0; fr < SPR_FRAMES; fr++) {
                Uint16 *px = malloc(w * h * 2), *sg = malloc(h * 4);
                if (!px || !sg || fread(px, 2, w * h, f) != (size_t)(w * h)) { fclose(f); return 0; }
                for (int y = 0; y < h; y++) {
                    const Uint16 *row = px + y * w;
                    int lo = 0, hi = w;
                    while (lo < hi && row[lo] == 0xF81F) lo++;
                    while (hi > lo && row[hi - 1] == 0xF81F) hi--;
                    sg[y * 2] = lo; sg[y * 2 + 1] = hi;
                }
                sp->px[l][fr] = px; sp->span[l][fr] = sg;
            }
        }
        fclose(f);
    return 1;
}

static int load_sprites(void) {
    for (int t = 0; t < SPR_TYPES; t++) {
        char name[64];
        snprintf(name, sizeof name, "assets/zombie%d.zs", t);
        if (!load_sheet(name, &spr[t])) return 0;
    }
    return 1;
}

static int load_pistol(void) {
    FILE *f = fopen("assets/pistol.ps", "rb");
    if (!f) return 0;
    unsigned short hd[3]; char magic[4];
    if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "PS01", 4) || fread(hd, 2, 3, f) != 3 ||
        hd[0] != PIS_FRAMES || hd[1] < 1 || hd[1] > W || hd[2] < 1 || hd[2] > H) { fclose(f); return 0; }
    pis.w = hd[1]; pis.h = hd[2];
    for (int fr = 0; fr < PIS_FRAMES; fr++) {
        Uint16 *px = malloc(pis.w * pis.h * 2), *sg = malloc(pis.h * 4);
        if (!px || !sg || fread(px, 2, pis.w * pis.h, f) != (size_t)(pis.w * pis.h)) { fclose(f); return 0; }
        for (int y = 0; y < pis.h; y++) {
            const Uint16 *row = px + y * pis.w;
            int lo = 0, hi = pis.w;
            while (lo < hi && row[lo] == 0xF81F) lo++;
            while (hi > lo && row[hi - 1] == 0xF81F) hi--;
            sg[y * 2] = lo; sg[y * 2 + 1] = hi;
        }
        pis.px[fr] = px; pis.span[fr] = sg;
    }
    fclose(f);
    return 1;
}

#define X565(c) ((((Uint32)(c) & 0xF800) << 8) | (((Uint32)(c) & 0x07E0) << 5) | (((Uint32)(c) & 0x1F) << 3))

static unsigned char zb[H][W / 2];  /* corn wall depth per pixel pair, metres * 8; 255 = no wall */
static unsigned char zq(float z) { return z * 8 > 254 ? 254 : (unsigned char)(z * 8); }

/* Night grading is applied once to the loaded pixels, so it costs nothing per frame. */
static void tint(Uint16 *p, int n, int r, int gr, int b) {
    for (int i = 0; i < n; i++) {
        unsigned c = p[i];
        if (c == 0xF81F) continue;
        c = ((c >> 11) * r >> 8) << 11 | (((c >> 5) & 63) * gr >> 8) << 5 | ((c & 31) * b >> 8);
        p[i] = c == 0xF81F ? c ^ 1 : c;
    }
}
static void tint_sheet(Sprite *sp, int r, int gr, int b) {
    for (int l = 0; l < SPR_LEVELS; l++)
        for (int fr = 0; fr < SPR_FRAMES; fr++) tint(sp->px[l][fr], sp->w[l] * sp->h[l], r, gr, b);
}

/* Scaled sprite draw: picks the smallest mip level that is still big enough, samples nearest,
   visits only the visible span of each row, blends toward the fog colour by fa/256, and writes
   rotated if the picture is flipped. */
static void sprite(const Sprite *sp, int frame, int cx, int foot, float s, int fa, Uint32 fogc, unsigned char depth) {
    static int xmap[1024];
    int dw = (int)(sp->cw * s + .5f), dh = (int)(sp->ch * s + .5f);
    if (dw < 2 || dh < 2 || dw > 1000) return;
    int x0 = cx - dw / 2, y0 = foot + (int)(sp->foot * s) - dh;
    int xa = x0 < 0 ? -x0 : 0, xb = x0 + dw > W ? W - x0 : dw;
    int ya = y0 < 0 ? -y0 : 0, yb = y0 + dh > H ? H - y0 : dh;
    if (xa >= xb || ya >= yb) return;
    int l = 0;
    while (l + 1 < SPR_LEVELS && sp->h[l + 1] >= dh) l++;
    const Uint16 *src = sp->px[l][frame], *spans = sp->span[l][frame];
    int sw = sp->w[l], sh = sp->h[l];
    int xs = (sw << 16) / dw, ys = (sh << 16) / dh;
    for (int x = xa; x < xb; x++) xmap[x] = (int)(((long long)x * xs) >> 16);
    unsigned inv = 256 - fa, frb = (fogc & 0xFF00FF) * fa, fg = (fogc & 0xFF00) * fa;
    int step = flip ? -1 : 1;
    for (int y = ya; y < yb; y++) {
        int sy = (int)(((long long)y * ys) >> 16);
        int a = spans[sy * 2], b = spans[sy * 2 + 1];
        if (a >= b) continue;                                  /* nothing visible in this row */
        /* destination columns that can land inside [a, b), with a column of margin each side */
        int lo = (int)((((long long)a << 16) + xs - 1) / xs) - 1, hi = (int)((((long long)b << 16) - 1) / xs) + 2;
        if (lo < xa) lo = xa;
        if (hi > xb) hi = xb;
        if (lo >= hi) continue;
        const Uint16 *row = src + sy * sw;
        int yy = y0 + y, xx = x0 + lo;
        Uint32 *d = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - yy : yy) * buf->pitch) + (flip ? W - 1 - xx : xx);
        if (fa == 0) {
            for (int x = lo; x < hi; x++, d += step) { unsigned c = row[xmap[x]]; if (c != 0xF81F && zb[yy][(x0 + x) >> 1] >= depth) *d = X565(c); }
        } else {
            for (int x = lo; x < hi; x++, d += step) {
                unsigned c = row[xmap[x]];
                if (c == 0xF81F || zb[yy][(x0 + x) >> 1] < depth) continue;
                Uint32 p = X565(c);
                Uint32 rb = (((p & 0xFF00FF) * inv + frb) >> 8) & 0xFF00FF;
                Uint32 gg = (((p & 0xFF00) * inv + fg) >> 8) & 0xFF00;
                *d = rb | gg;
            }
        }
    }
}

#define R(dx, up, w, h, c) rect(cx + (int)((dx) * s), foot - (int)((up) * s), (int)((w) * s), (int)((h) * s), c)
static int eye_x[SPR_TYPES][8], eye_y[SPR_TYPES][8];   /* head position in level 0 pixels */
static void find_eyes(void) {
    for (int t = 0; t < SPR_TYPES; t++)
        for (int fr = 0; fr < 8; fr++) {
            const Uint16 *sg = spr[t].span[0][fr];
            int h = spr[t].h[0], top = 0, sum = 0, n = 0;
            while (top < h - 24 && sg[top * 2] >= sg[top * 2 + 1]) top++;
            for (int y = top + 4; y < top + 22; y++)
                if (sg[y * 2] < sg[y * 2 + 1]) sum += (sg[y * 2] + sg[y * 2 + 1]) / 2, n++;
            eye_x[t][fr] = n ? sum / n : spr[t].w[0] / 2;
            eye_y[t][fr] = top + 17;
        }
}

static void zombie(const Zombie *q, float camx) {
    if (spr_ok) {
        static const float rate[SPR_TYPES] = {5.0f, 4.0f, 7.0f};   /* walk frames per second */
        float s = F / q->z, f = fogf(q->z);
        int fr = q->hp > 0 ? (int)(g.time * rate[q->type] + q->phase) & 7
                           : 8 + (q->fall * 4 / 0.6f > 3 ? 3 : (int)(q->fall * 4 / 0.6f));
        int fa = (int)((f > 1 ? 1 : f) * 256), cx = W / 2 + (int)((q->x - camx) * s);
        Uint32 fogc = rgb(SKY[0], SKY[1], SKY[2]);
        if (q->flash > 0) { fogc = rgb(150, 30, 25); fa = 150; }
        const Sprite *sp = &spr[q->type];
        int foot = HOR + (int)(EYE * s);
        sprite(sp, fr, cx, foot, s, fa, fogc, zq(q->z));
        if (q->hp > 0 && q->z > 3 && q->z < 28) {             /* pale eyes that carry through the fog */
            float m = sp->ch * s / sp->h[0];                  /* screen pixels per sprite pixel */
            int ex = cx + (int)((eye_x[q->type][fr] - sp->w[0] / 2) * m);
            int ey = foot + (int)(sp->foot * s) - (int)((sp->h[0] - eye_y[q->type][fr]) * m);
            int size = q->z < 9 ? 3 : 2, gap = (int)(0.035f * s) + 1, lum = 235 - (int)(q->z * 4);
            Uint32 c = rgb(lum, lum + 15, lum);
            for (int side = -1; side <= 1; side += 2) {
                int x = ex + side * gap - size / 2;
                if (x >= 0 && x < W && ey >= 0 && ey < H && zb[ey][x >> 1] >= zq(q->z)) rect(x, ey, size, 2, c);
            }
        }
        return;
    }
    float s = F / q->z, k = 1 - q->fall * 1.6f;      /* k shrinks the body as it falls */
    if (k < 0.12f) k = 0.12f;
    int cx = W / 2 + (int)((q->x - camx) * s);
    int foot = HOR + (int)(EYE * s);
    Uint32 skin = fogged(105, 115, 90, q->z), shirt = fogged(45, 48, 55, q->z), leg = fogged(28, 28, 32, q->z);
    if (q->flash > 0) skin = shirt = rgb(150, 30, 25);
    R(-0.22f, 0.85f * k, 0.17f, 0.85f * k, leg);
    R(0.05f, 0.85f * k, 0.17f, 0.85f * k, leg);
    cx += (int)(sinf(g.time * 4 + q->x * 3) * 0.06f * s);
    R(-0.27f, 1.50f * k, 0.54f, 0.68f * k, shirt);
    R(-0.40f, 1.45f * k, 0.12f, 0.68f * k, skin);
    R(0.28f, 1.45f * k, 0.12f, 0.68f * k, skin);
    R(-0.14f, 1.80f * k, 0.28f, 0.29f * k, skin);
}

static void ammobox(float camx) {
    float s = F / g.boxz;
    int cx = W / 2 + (int)((g.boxx - camx) * s), foot = HOR + (int)(EYE * s);
    R(-0.3f, 0.35f, 0.6f, 0.35f, fogged(190, 150, 40, g.boxz));
    R(-0.3f, 0.24f, 0.6f, 0.08f, fogged(60, 45, 20, g.boxz));
}
#undef R

/* Corn walls: flat textured planes running along the path, drawn column by column, nearest first.
   Paths are centred every LANE metres; each wall between two paths has two faces. Nothing moves sideways. */
#define LANE 5.0f
#define WHALF 0.65f      /* half thickness of a wall */
#define WTALL 3.1f
#define WFAR 24.0f
#define TW 1024
#define TH 200
static unsigned char *wtex[2][3];
static Uint32 wpal[34][32];          /* 0..31 fog levels, 32 and 33 darkened for very close corn */
static int wall_ok = 0;

static unsigned hashu(unsigned a) { a ^= a >> 16; a *= 0x7feb352dU; a ^= a >> 15; a *= 0x846ca68bU; return a ^ (a >> 16); }

/* A break in wall k (between paths k and k+1) at world distance u. */
static int wall_gap(int k, float u) { return hashu((unsigned)(int)(u / 2.5f) * 977 + k + 64) % 100 < 14; }

static int load_walls(void) {
    unsigned char hd[4 + 96];
    FILE *f = fopen("assets/wall.cw", "rb");
    if (!f) return 0;
    if (fread(hd, 1, sizeof hd, f) != sizeof hd || memcmp(hd, "CW01", 4)) { fclose(f); return 0; }
    for (int v = 0; v < 2; v++)
        for (int l = 0; l < 3; l++) {
            size_t n = (size_t)(TW >> l) * (TH >> l);
            wtex[v][l] = malloc(n);
            if (!wtex[v][l] || fread(wtex[v][l], 1, n, f) != n) { fclose(f); return 0; }
            for (size_t i = 0; i < n; i++) wtex[v][l][i] &= 31;
        }
    fclose(f);
    for (int lv = 0; lv < 32; lv++)
        for (int i = 1; i < 32; i++) {
            const unsigned char *c = hd + 4 + i * 3;
            wpal[lv][i] = rgb(c[0] + (SKY[0] - c[0]) * lv / 31, c[1] + (SKY[1] - c[1]) * lv / 31, c[2] + (SKY[2] - c[2]) * lv / 31);
        }
    for (int i = 1; i < 32; i++) {
        const unsigned char *c = hd + 4 + i * 3;
        wpal[32][i] = rgb(c[0] * 9 / 16, c[1] * 9 / 16, c[2] * 10 / 16);
        wpal[33][i] = rgb(c[0] * 12 / 16, c[1] * 12 / 16, c[2] * 13 / 16);
    }
    return 1;
}

static void walls(float camx) {
    static unsigned char got[H];
    for (int col = 0; col < W / 2; col++) {
        int sx = col * 2 + 1 - W / 2, dir = sx > 0 ? 1 : -1, left = H;
        int px = flip ? W - 2 - col * 2 : col * 2;
        memset(got, 0, sizeof got);
        int k0 = (int)floorf(camx / LANE) - (dir > 0 ? 1 : -1);
        for (int n = 0; n < 5 && left > 0; n++) {             /* walls outward from the camera */
            int k = k0 + dir * n;
            for (int face = 0; face < 2; face++) {            /* near face first */
                float rel = (k + 0.5f) * LANE - dir * WHALF * (face ? -1 : 1) - camx;
                float z = rel * F / sx;
                if (z < 0.3f || z > WFAR) continue;
                float u = g.dist + z;
                if (wall_gap(k, u)) continue;
                float per_row = z * 64 / F, per_col = z * 128 / (sx * dir);
                float t = per_row > per_col / 2 ? per_row : per_col / 2;
                int l = t < 1.5f ? 0 : t < 3 ? 1 : 2, var = (k + face) & 1;
                int tx = (((int)(u * 64) + k * 317 + face * 511) & (TW - 1)) >> l;
                const unsigned char *src = wtex[var][l] + tx * (TH >> l);
                int fl = z < 1.2f ? 32 : z < 2.2f ? 33 : (int)(fogf(z) * 31);
                float ftop = HOR + (EYE - WTALL) * F / z, fbot = HOR + EYE * F / z;
                int ya = ftop < 0 ? 0 : (int)ftop, yb = fbot > H ? H : (int)fbot;
                int dv = (int)(per_row * 65536) >> l;
                int v = (int)((ya - ftop) * per_row * 65536) >> l, vmax = ((TH >> l) << 16) - 1;
                int mist = HOR + (int)((EYE - 0.5f) * F / z);  /* thicker fog along the ground */
                unsigned char d = zq(z);
                for (int y = ya; y < yb; y++, v += dv) {
                    if (got[y]) continue;
                    int c = src[(v < 0 ? 0 : v > vmax ? vmax : v) >> 16];
                    if (!c) continue;
                    Uint32 p = wpal[y < mist || fl > 31 ? fl : fl + (31 - fl) / 3][c];
                    Uint32 *q = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch) + px;
                    q[0] = q[1] = p;
                    zb[y][col] = d; got[y] = 1; left--;
                }
            }
        }
    }
}

/* Far wall of corn: a wrapping strip of palette indices built at start (0 = see-through). */
#define BW 512
#define BH 76
#define BTOP (HOR - 28)
static unsigned char band[BH][BW];
static Uint32 bpal[9];

static void build_band(void) {
    for (int i = 1; i < 9; i++) bpal[i] = fogged(20 + i * 8, 20 + i * 7, 18 + i * 5, 12);
    for (int x = 0; x < BW; x++) {
        int top = 6 + hashu(x / 3) % 13;
        for (int y = 0; y < BH; y++) {
            unsigned n = hashu(x * 977 + y / 3);
            if (y >= top) band[y][x] = 1 + (hashu(x / 2) % 4 + n % 3 + (y < 30 ? 2 : 0));
            else if (y > top - 7 && x % 3 == 0) band[y][x] = 8;          /* tassels */
        }
    }
}

static void far_corn(float camx) {
    int base = (int)(camx * 14) & (BW - 1);                  /* slides a little when steering */
    for (int j = 0; j < BH; j++) {
        int y = BTOP + j;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        int i = flip ? W - 2 : 0, d = flip ? -2 : 2;
        for (int x = 0; x < W / 2; x++, i += d) {
            int v = band[j][(base + x) & (BW - 1)];
            if (v) p[i] = p[i + 1] = bpal[v];
        }
    }
}

/* Loose stalks inside the walls, zombies and the ammo box share one far-to-near list. */
#define STEP 0.9f        /* stalk spacing along a wall */
#define CFAR 10.0f
#define TALL 1.45f       /* stalk sprites are enlarged to stand as high as the walls */
typedef struct { float z, x; int kind, id; } Item;   /* kind 0 stalk, 1 zombie, 2 ammo box */

static int item_cmp(const void *a, const void *b) {
    float d = ((const Item *)b)->z - ((const Item *)a)->z;
    return (d > 0) - (d < 0);
}

static void world(float camx) {
    static Item it[256];
    int n = 0;
    for (int i = 0; i < ZN; i++) it[n++] = (Item){g.zed[i].z, 0, 1, i};
    if (g.boxz < FAR_Z) it[n++] = (Item){g.boxz, 0, 2, 0};
    if (corn_ok && veg == 2) {
        int first = (int)floorf(g.dist / STEP), near = (int)floorf(camx / LANE);
        for (int s = first; s <= first + (int)(CFAR / STEP) + 1; s++)
            for (int k = near - 2; k <= near + 2; k++) {
                unsigned h = hashu((unsigned)s * 131 + (k + 64));
                float u = s * STEP + (h >> 8) % 100 * 0.006f, z = u - g.dist;
                float dx = (k + 0.5f) * LANE + ((int)((h >> 16) % 100) - 50) * 0.015f - camx;
                /* fixed in the world: a stalk never moves aside, it just passes */
                if (wall_gap(k, u) || z < 1.1f || z > CFAR || fabsf(dx) > 0.85f * z + 1 || n >= 256) continue;
                it[n++] = (Item){z, dx, 0, (int)(h >> 4)};
            }
    }
    qsort(it, n, sizeof *it, item_cmp);
    Uint32 fogc = rgb(SKY[0], SKY[1], SKY[2]);
    for (int i = 0; i < n; i++) {
        if (it[i].kind == 1) zombie(&g.zed[it[i].id], camx);
        else if (it[i].kind == 2) ammobox(camx);
        else {
            float z = it[i].z, s = F / z;
            float sway = sinf(g.time * 2.3f + it[i].id % 63 * 0.1f) * 0.02f;
            sprite(&corn, it[i].id % 12, W / 2 + (int)((it[i].x + sway) * s), HOR + (int)(EYE * s), s * TALL,
                   (int)(fogf(z) * 256), fogc, zq(z));
        }
    }
}

static void text(const char *t, int x, int y, int sz) {
    static const char *chars = "0123456789ABDEGIMNOPRSTVF.";
    static const unsigned short font[] = {075557,026227,071747,071717,055711,074717,074757,071111,075757,075717,
        075755,065656,065556,074747,074557,072227,057755,065555,075557,075744,065655,074717,072222,055552,074744,000002};
    for (; *t; t++, x += sz * 4) {
        const char *p = strchr(chars, *t);
        if (!p) continue;
        for (int i = 0; i < 15; i++)
            if (font[p - chars] & (1 << (14 - i)))
                rect(x + (i % 3) * sz, y + (i / 3) * sz, sz, sz, rgb(235, 235, 235));
    }
}

static void center(const char *t, int y, int sz) { text(t, (W - (int)strlen(t) * sz * 4 + sz) / 2, y, sz); }

static void heart(int x, int y, int full) {
    static const unsigned char row[6] = {0x36, 0x7F, 0x7F, 0x3E, 0x1C, 0x08};
    Uint32 c = full ? rgb(215, 40, 45) : rgb(50, 40, 45);
    for (int j = 0; j < 6; j++)
        for (int i = 0; i < 7; i++)
            if (row[j] & (64 >> i)) rect(x + i * 4, y + j * 4, 4, 4, c);
}

/* Draws one pistol frame 1:1 at the given position; parts off screen are clipped. Rotated when the picture is flipped. */
static void pistol_sprite(int frame, int x0, int y0) {
    int xa = x0 < 0 ? -x0 : 0, xb = x0 + pis.w > W ? W - x0 : pis.w;
    int ya = y0 < 0 ? -y0 : 0, yb = y0 + pis.h > H ? H - y0 : pis.h;
    if (xa >= xb || ya >= yb) return;
    const Uint16 *src = pis.px[frame], *spans = pis.span[frame];
    int step = flip ? -1 : 1;
    for (int y = ya; y < yb; y++) {
        int a = spans[y * 2], b = spans[y * 2 + 1];
        if (a < xa) a = xa;
        if (b > xb) b = xb;
        if (a >= b) continue;
        const Uint16 *row = src + y * pis.w;
        int yy = y0 + y, xx = x0 + a;
        Uint32 *d = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - yy : yy) * buf->pitch) + (flip ? W - 1 - xx : xx);
        for (int x = a; x < b; x++, d += step) { unsigned c = row[x]; if (c != 0xF81F) *d = X565(c); }
    }
}

/* 1911 held on the right, muzzle toward the aim dot; the grip runs off the bottom edge. */
static void pistol(void) {
    if (pis_ok) {
        int fr = g.mag == 0 ? 6 : 0;                         /* empty: slide stays back */
        int x = W - pis.w + 16 + (int)(sinf(g.time * 4.5f) * 4);
        int y = H - pis.h + 64 + (int)(sinf(g.time * 9) * 4);
        if (g.reload > 0) {                                  /* 1.2 s: tilt, mag out, mag in, back */
            float t = 1.2f - g.reload;
            fr = t < 0.4f ? 4 : t < 0.8f ? 5 : 3;
            y += (int)(sinf(t / 1.2f * 3.14159f) * 30);
        } else if (g.kick > 0.09f) fr = 1;
        else if (g.kick > 0.05f) fr = 2;
        else if (g.kick > 0) fr = 3;
        pistol_sprite(fr, x, y);
        return;
    }
    int y = 350 + (int)(sinf(g.time * 9) * 5) + (int)(g.kick * 220);
    if (g.reload > 0) y += (int)(sinf(g.reload / 1.2f * 3.14159f) * 120);
    if (g.kick > 0.07f) {
        rect(296, y - 46, 48, 40, rgb(255, 170, 50));
        rect(308, y - 62, 24, 62, rgb(255, 235, 150));
    }
    rect(298, y, 44, 70, rgb(70, 72, 78));       /* slide */
    rect(304, y, 32, 70, rgb(96, 100, 108));
    rect(316, y - 8, 8, 10, rgb(40, 40, 44));    /* front sight */
    rect(292, y + 70, 56, 30, rgb(45, 46, 50));  /* frame */
    rect(300, y + 100, 40, H, rgb(32, 30, 30));  /* grip */
}

/* A point on the player's path, or now and then on the one next to it. */
static float lane_x(int side_chance) {
    int k = (int)floorf(g.camx / LANE + 0.5f);
    if (rand() % 100 < side_chance) k += k > 0 ? -1 : k < 0 ? 1 : rand() % 2 * 2 - 1;
    return k * LANE + rnd(-1.4f, 1.4f);
}

static void reset(void) {
    memset(&g, 0, sizeof g);
    g.hearts = 3; g.mag = MAG; g.spare = 2 * MAG;
    g.boxz = 30; g.boxx = lane_x(0);
    for (int i = 0; i < ZN; i++) {
        g.zed[i].x = lane_x(30); g.zed[i].z = 14 + i * (FAR_Z - 14) / ZN; g.zed[i].hp = 2;
        g.zed[i].type = rand() % SPR_TYPES; g.zed[i].phase = rnd(0, 8);
    }
}

static void respawn(Zombie *q) {
    q->z = FAR_Z - rnd(0, 3); q->x = lane_x(30);
    q->hp = 2; q->fall = q->flash = 0;
    q->type = rand() % SPR_TYPES; q->phase = rnd(0, 8);
}

static void reload(void) {
    if (g.reload <= 0 && g.mag < MAG && g.spare > 0) g.reload = 1.2f;
}

/* The nearest zombie lined up with the centre dot takes the hit. */
static void fire(void) {
    if (g.cool > 0 || g.reload > 0) return;
    if (g.mag == 0) { reload(); return; }
    g.mag--; g.cool = 0.3f; g.kick = 0.12f;
    Zombie *hit = NULL;
    for (int i = 0; i < ZN; i++) {
        Zombie *q = &g.zed[i];
        if (q->hp > 0 && q->z < 30 && fabsf(q->x - g.camx) < 0.45f && (!hit || q->z < hit->z)) hit = q;
    }
    if (!hit) return;
    hit->hp -= fabsf(hit->x - g.camx) < 0.18f ? 2 : 1;   /* dead centre = headshot */
    hit->flash = 0.1f;
}

static void save_best(void) {
    FILE *f = fopen("best.txt", "w");
    if (f) { fprintf(f, "%d\n", best); fclose(f); }
}

static void update(float dt, int steer, int shot) {
    g.time += dt; g.dist += SPEED * dt;
    g.camx += steer * 3.5f * dt;
    if (g.camx > 5) g.camx = 5;
    if (g.camx < -5) g.camx = -5;
    if (g.cool > 0) g.cool -= dt;
    if (g.kick > 0) g.kick -= dt;
    if (g.hurt > 0) g.hurt -= dt;
    if (g.reload > 0 && (g.reload -= dt) <= 0) {
        int n = MAG - g.mag < g.spare ? MAG - g.mag : g.spare;
        g.mag += n; g.spare -= n;
    }
    for (int i = 0; i < ZN; i++) {
        Zombie *q = &g.zed[i];
        if (q->flash > 0) q->flash -= dt;
        if (q->hp <= 0) {
            q->fall += dt; q->z -= SPEED * dt;
            if (q->fall > 0.6f || q->z < 1) respawn(q);
            continue;
        }
        q->z -= (SPEED + 0.6f) * dt;
        if (stress && q->z < 3) { q->z = 12 + rnd(0, 3); q->x = lane_x(0); continue; }  /* stay close, never hit */
        if (q->z < 15) q->x += (g.camx > q->x ? 1 : -1) * (fabsf(g.camx - q->x) > 2 ? 1.0f : 0.3f) * dt;  /* side paths push through */
        if (q->z < 1.0f) {
            if (fabsf(q->x - g.camx) < 0.55f && g.hurt <= 0) {
                g.hurt = 1.5f;
                if (--g.hearts == 0) {
                    g.over = 0.001f;
                    if ((int)g.dist > best) { best = (int)g.dist; if (!shot) save_best(); }
                }
            }
            respawn(q);
        }
    }
    g.boxz -= SPEED * dt;
    if (g.boxz < 1.0f) {
        if (fabsf(g.boxx - g.camx) < 0.8f) {
            g.spare += MAG;
            if (g.spare > MAX_SPARE) g.spare = MAX_SPARE;
        }
        g.boxz = FAR_Z + rnd(0, 20); g.boxx = lane_x(20);
    }
}

static void draw(int fps, const int *t) {
    char s[32];
    float camx = g.camx + (g.hurt > 1.1f ? sinf(g.hurt * 90) * 0.12f : 0);  /* shake */
    long long q0 = now_us();
    if (scene_ok) { sky_scene(g.time); ground_scene(camx); }
    else { sky(); ground(camx); }
    long long q1 = now_us();
    memset(zb, 255, sizeof zb);
    if (corn_ok) far_corn(camx);
    if (wall_ok && veg) walls(camx);
    world(camx);
    long long q2 = now_us();
    pistol();
    rect(317, HOR - 3, 6, 6, rgb(230, 60, 50));
    if (g.hurt > 1.1f) {
        Uint32 red = rgb(150, 20, 20);
        rect(0, 0, W, 14, red); rect(0, H - 14, W, 14, red);
        rect(0, 0, 14, H, red); rect(W - 14, 0, 14, H, red);
    }
    for (int i = 0; i < 3; i++) heart(16 + i * 36, 16, i < g.hearts);
    snprintf(s, sizeof s, "%d", (int)g.dist);  center(s, 16, 5);
    snprintf(s, sizeof s, "%d", fps);          text(s, W - 52, 16, 4);
    static const char *lab = "DBFTMGSP";
    for (int i = 0; i < 8; i++) {      /* draw, blit, flip, total, worst, ground, sprites, pistol+HUD; in 0.1 ms steps */
        snprintf(s, sizeof s, "%c %d.%d", lab[i], t[i] / 10, t[i] % 10);
        text(s, W - 12 * (int)strlen(s), 44 + i * 18, 3);
    }
    if (stress) center("STRESS", 60, 4);
    snprintf(s, sizeof s, "VEG %d", veg);  text(s, 16, 48, 3);
    snprintf(s, sizeof s, "%d  %d", g.mag, g.spare);  text(s, 16, H - 42, 5);
    if (g.over > 0) {
        center("GAME OVER", 120, 10);
        snprintf(s, sizeof s, "DIST %d", (int)g.dist); center(s, 200, 6);
        snprintf(s, sizeof s, "BEST %d", best);        center(s, 245, 6);
        if (g.over > 1) center("PRESS A", 310, 5);
    }
    split[0] += q1 - q0; split[1] += q2 - q1; split[2] += now_us() - q2;
}

int main(int argc, char **argv) {
    int shot = argc > 2 && !strcmp(argv[1], "--shot") ? atoi(argv[2]) : 0;
    if (SDL_Init(SDL_INIT_VIDEO)) return 1;
    SDL_Surface *screen = SDL_SetVideoMode(W, H, 32, SDL_SWSURFACE);
    if (!screen) return 1;
    SDL_ShowCursor(SDL_DISABLE);
    buf = SDL_CreateRGBSurface(SDL_SWSURFACE, W, H, 32, screen->format->Rmask,
                               screen->format->Gmask, screen->format->Bmask, 0);
    if (!buf) return 1;
    scene_ok = load_scene("assets/field.sc");     /* sets the fog colour, so it comes before every palette */
    for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) tex[y][x] = rand() % 16;
    for (int y = 1; y < H - HOR; y++)
        for (int i = 0; i < 16; i++) pal[y][i] = fogged(30 + i * 3, 34 + i * 3, 20 + i * 2, EYE * F / y);
    if (scene_ok) build_scene();
    spr_ok = load_sprites();
    pis_ok = spr_ok && load_pistol();      /* same 32-bit layout requirement as the zombie sprites */
    corn_ok = spr_ok && load_sheet("assets/corn.zs", &corn);
    build_band();
    build_moon();
    wall_ok = spr_ok && load_walls();
    if (spr_ok) {
        find_eyes();
        for (int i = 0; i < SPR_TYPES; i++) tint_sheet(&spr[i], 125, 132, 170);
    }
    if (corn_ok) tint_sheet(&corn, 112, 108, 140);
    if (pis_ok)
        for (int i = 0; i < PIS_FRAMES; i++)
            if (i != 1) tint(pis.px[i], pis.w * pis.h, 140, 145, 185);   /* the flash frame stays bright */
    FILE *f = fopen("best.txt", "r");
    if (f) { if (fscanf(f, "%d", &best) != 1) best = 0; fclose(f); }
    reset();

    int run = 1, pause = 0, frames = 0, fps = 0, count = 0, wmax = 0;
    long long acc[4] = {0};
    int t[8] = {0};
    long long last = now_us(), mark = last, next = last;

    while (run) {
        long long start = now_us();
        float dt = shot ? 1 / 60.0f : (start - last) / 1e6f; last = start;
        if (dt > 0.1f) dt = 0.1f;

        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) run = 0;
            if (e.type != SDL_KEYDOWN) continue;
            SDLKey key = e.key.keysym.sym;
            if (key == SDLK_ESCAPE) run = 0;                       /* MENU */
            if (key == SDLK_RETURN) pause = !pause;                /* START */
            if (key == SDLK_RCTRL) flip = !flip;                   /* SELECT */
            if (key == SDLK_LALT) stress = !stress;                /* Y */
            if (key == SDLK_LSHIFT) veg = (veg + 2) % 3;           /* X: corn density */
            if (pause) continue;
            int a = key == SDLK_SPACE || key == SDLK_t;            /* A or R1 */
            if (g.over > 0) { if (a && g.over > 1) reset(); continue; }
            if (a) fire();
            if (key == SDLK_LCTRL) reload();                       /* B */
        }
        Uint8 *k = SDL_GetKeyState(NULL);
        if (shot && frames % 40 == 20 && g.over <= 0) fire();
        if (!pause) {
            if (g.over > 0) g.over += dt;
            else update(dt, k[SDLK_RIGHT] - k[SDLK_LEFT], shot);
        }

        long long a = now_us();
        draw(fps, t);
        long long b = now_us();
        SDL_BlitSurface(buf, NULL, screen, NULL);
        long long c = now_us();
        SDL_Flip(screen);
        long long now = now_us();
        acc[0] += b - a; acc[1] += c - b; acc[2] += now - c; acc[3] += now - start;
        if (now - start > wmax) wmax = (int)(now - start);
        count++;
        if (now - mark >= 1000000) {
            fps = (int)(count * 1000000LL / (now - mark));
            for (int i = 0; i < 4; i++) t[i] = (int)(acc[i] / count / 100), acc[i] = 0;
            t[4] = wmax / 100; wmax = 0;
            for (int i = 0; i < 3; i++) t[5 + i] = (int)(split[i] / count / 100), split[i] = 0;
            count = 0; mark = now;
        }
        if (shot && ++frames == shot) { SDL_SaveBMP(buf, "shot.bmp"); run = 0; }
        /* Fixed 16.667 ms schedule; a late frame is made up on the next one. */
        next += FRAME_US;
        if (next - now > 0) usleep((useconds_t)(next - now));
        else next = now;
    }
    SDL_FreeSurface(buf);
    SDL_Quit();
    return 0;
}
