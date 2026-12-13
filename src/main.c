/* 0.12: night corn field turns into a forest at 500 m (then back every 500 m): fence, trunks, treeline, forest ground.
   Before that: 1911 pistol sprite, 60 fps timing, stress test (Y), zombie sprites (16-bit, row spans), corn walls. */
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
static Sprite fence;             /* assets/fence.zs, 12 panels */
static int corn_ok = 0, fence_ok = 0, veg = 2; /* X cycles: 2 everything, 1 walls and trunks, 0 none */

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
typedef struct { unsigned char *blob, *tex[GLV][GLU]; unsigned char col[NG][3]; Uint32 pal[H - HOR][NG]; } Ground;
static Ground gr[2];                    /* 0 field, 1 forest; the sky and fog come from the field file */
static int scene_ok = 0, forest_ok = 0, nfog = 0;
static unsigned char *skyimg;
static unsigned char skyclr[HOR + 1][2][3];
static Uint32 skypal[HOR + 1][SKCOL];
static unsigned char rlu[H - HOR], rlv[H - HOR];
static float rz[H - HOR];
static unsigned char dth[64 * 64];      /* white noise for dithered scene blends */

static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

/* ---- Scenes by world distance ----
   The scenery flips every 500 m: field up to 500 m, forest 500-1000 m, field again, and so on (the graveyard joins later).
   forestf(u) is how far into the forest world distance u is: 0 field, 1 forest, in between while one turns into the other.
   ea..eb is the ramp on entering the forest, la..lb on leaving it, in metres from the boundary. Different things use
   different ramps: the corn thins out before the boundary, the trunks thicken around it, the ground changes right at it. */
static float ramp(float x, float a, float b) { x = (x - a) / (b - a); return x < 0 ? 0 : x > 1 ? 1 : x; }
static float forestf(float u, float ea, float eb, float la, float lb) {
    if (!forest_ok) return 0;
    int n = (int)(u / 500.0f + 0.5f);                  /* nearest boundary; u is never negative */
    if (n <= 0) return 0;                              /* the start is not a boundary */
    float d = u - n * 500.0f;
    return (n & 1) ? ramp(d, ea, eb) : 1 - ramp(d, la, lb);
}
#define FENCE_U 497.0f                                 /* the fence stands 3 m before the first boundary, then every 1000 m */
static float cornf(float u)   { return 1 - forestf(u, -40, -12, 12, 40); }   /* corn walls and stalks */
static float treef(float u)   { return forestf(u, -30, 10, -10, 30); }       /* trunks */
static float groundf(float u) { return forestf(u, -5, 5, -5, 5); }           /* ground texture */
static float bandf(float u)   { return forestf(u, -40, -10, 10, 40); }       /* treeline on the horizon (u is 60 m ahead) */

/* Reads one scene file into a Ground. The main scene (field) also provides the sky and the fog colour. */
static int load_scene(const char *name, Ground *gd, int main_scene) {
    FILE *f = fopen(name, "rb");
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (size < 24 || size > 64L << 20) { fclose(f); return 0; }
    unsigned char *blob = malloc(size);
    if (!blob || fread(blob, 1, size, f) != (size_t)size) { fclose(f); free(blob); return 0; }
    fclose(f);
    unsigned short hd[10];
    memcpy(hd, blob + 4, sizeof hd);
    if (memcmp(blob, "SC01", 4) || hd[0] != GW || hd[1] != GH || hd[2] != TPM || hd[3] != NG || hd[4] != GLU ||
        hd[5] != GLV || hd[6] != SKW || hd[7] != HOR + 1 || hd[8] != SKCOL || hd[9] < 1) goto bad;
    long need = 24 + NG * 3 + (long)SKW * (HOR + 1) + 3 + (HOR + 1) * 6;
    for (int lv = 0; lv < GLV; lv++) for (int lu = 0; lu < GLU; lu++) need += (long)(GW >> lu) * (GH >> lv);
    if (size < need) goto bad;
    unsigned char *p = blob + 24;
    memcpy(gd->col, p, NG * 3); p += NG * 3;
    for (int lv = 0; lv < GLV; lv++)
        for (int lu = 0; lu < GLU; lu++) { gd->tex[lv][lu] = p; p += (GW >> lu) * (GH >> lv); }
    const unsigned char *tex_end = p, *sky_img = p, *fog, *clr;
    p += SKW * (HOR + 1);
    fog = p; p += 3;                                         /* phase 0: fog colour, then the sky row colours */
    clr = p;
    for (long i = 0; i < (long)SKW * (HOR + 1); i++) if (sky_img[i] >= SKCOL) goto bad;
    for (const unsigned char *q = gd->tex[0][0]; q < tex_end; q++) if (*q >= NG) goto bad;   /* every level, so no stray index can read outside a palette */
    if (main_scene) {
        skyimg = (unsigned char *)sky_img;
        for (int i = 0; i < 3; i++) SKY[i] = fog[i];
        memcpy(skyclr, clr, (HOR + 1) * 6);
    }
    gd->blob = blob;
    return 1;
bad:
    free(blob);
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
    for (int k = 0; k < 2; k++) {
        if (!gr[k].blob) continue;
        for (int r = 1; r < H - HOR; r++)
            for (int i = 0; i < NG; i++) gr[k].pal[r][i] = fogged(gr[k].col[i][0], gr[k].col[i][1], gr[k].col[i][2], EYE * F / r);
    }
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

/* Field and forest ground share the same row tables, so a row in the blend zone picks per pixel pair from either one
   (dithered, under fog). Rows entirely in one scene cost the same as before. */
static void ground_scene(float camx) {
    rect(0, HOR + 1, W, nfog, rgb(SKY[0], SKY[1], SKY[2]));
    for (int r = nfog + 1; r < H - HOR; r++) {
        int y = HOR + r, lu = rlu[r], lv = rlv[r];
        float z = rz[r], tpu = (float)(TPM >> lu), tpv = TPM / (float)(1 << lv);
        float step = z / F * 2 * tpu;                         /* texels per pixel pair across the row */
        int du = (int)(step * 65536), mask = (GW >> lu) - 1;
        unsigned u = (unsigned)(int)((camx * tpu - 160 * step) * 65536);
        int v = (int)((g.dist + z) * tpv) & ((GH >> lv) - 1);
        int off = v * (GW >> lu);
        float w = groundf(g.dist + z);
        const Ground *ga = &gr[w >= 1 ? 1 : 0], *gb = &gr[forest_ok ? 1 : 0];
        const unsigned char *row = ga->tex[lv][lu] + off, *rowb = gb->tex[lv][lu] + off;
        const Uint32 *c = ga->pal[r], *cb = gb->pal[r];
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        int i = flip ? W - 2 : 0, d = flip ? -2 : 2;
        if (w <= 0 || w >= 1) {
            for (int x = 0; x < W / 2; x++, u += du, i += d) p[i] = p[i + 1] = c[row[(u >> 16) & mask]];
        } else {
            int thr = (int)(w * 256);
            const unsigned char *nz = dth + (y & 63) * 64;
            for (int x = 0; x < W / 2; x++, u += du, i += d) {
                int k = (u >> 16) & mask;
                p[i] = p[i + 1] = nz[x & 63] < thr ? cb[rowb[k]] : c[row[k]];
            }
        }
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

/* A break in wall k (between paths k and k+1) at world distance u; also true where the corn has thinned out. */
static int wall_gap(int k, float u) {
    int cell = (int)(u / 2.5f);
    unsigned h = hashu((unsigned)cell * 977 + k + 64);
    /* thinning toward the forest: each 2.5 m cell survives with the chance cornf() gives at its middle */
    return h % 100 < 14 || (int)((h >> 8) % 100) >= (int)(cornf((cell + 0.5f) * 2.5f) * 100.0f + 0.5f);
}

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

static void far_corn(float camx, float bw) {
    static unsigned char cm[BW];                             /* columns the treeline has taken over (blocks of 8) */
    for (int x = 0; x < BW; x++) cm[x] = bw <= 0 || hashu(x / 8) % 100 >= (unsigned)(bw * 100);
    int base = (int)(camx * 14) & (BW - 1);                  /* slides a little when steering */
    for (int j = 0; j < BH; j++) {
        int y = BTOP + j;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        int i = flip ? W - 2 : 0, d = flip ? -2 : 2;
        for (int x = 0; x < W / 2; x++, i += d) {
            int xi = (base + x) & (BW - 1), v = band[j][xi];
            if (v && cm[xi]) p[i] = p[i + 1] = bpal[v];
        }
    }
}

/* ---- Forest: far treeline, bark and trunks ----
   Far treeline: two layers of dark pines at the horizon, plain rectangles, built at start. Trunks: vertical strips with a
   shaded round profile and a bark texture, drawn in the same far-to-near list as zombies; a trunk is taller than the screen,
   so only its foot and the part above the corn walls show. Trunks stand outside +-6.4 m, clear of the +-5 m steering range. */
#define TCELL 4.0f
#define TFAR 44.0f
#define FFAR 30.0f
static unsigned char bark[64][64];
static const unsigned char barkc[8][3] = {{9,9,12},{14,13,17},{20,19,23},{27,25,28},{34,31,33},{42,38,38},{52,46,44},{64,56,52}};

static void build_bark(void) {
    for (int x = 0; x < 64; x++) {
        int base = 2 + (int)(hashu(x * 31 + 7) % 4);
        for (int y = 0; y < 64; y++) {
            int v = base + (int)(hashu(x * 977 + y / 8) % 3) - 1 + (hashu(y * 131 + x / 3) % 7 == 0);
            if (x % 9 < 2) v -= 2;                           /* furrows */
            bark[y][x] = clampi(v, 0, 7);
        }
    }
}

#define FBW 512
#define FL0 26
#define FL1 18
typedef struct { short x, w, top; } FRun;
static FRun frun[2][FL0];
static const int nfr[2] = {FL0, FL1};
static Uint32 fcol[2][2];

static void build_forest_band(void) {
    static const float mix[2] = {0.84f, 0.68f};              /* how much of the fog colour each layer takes: far, near */
    for (int l = 0; l < 2; l++) {
        const int tr = 14, tg = 14, tb = 22;
        float m = mix[l], m2 = m + (1 - m) * 0.45f;            /* lower part sits in thicker ground mist */
        fcol[l][0] = rgb(tr + (SKY[0] - tr) * m, tg + (SKY[1] - tg) * m, tb + (SKY[2] - tb) * m);
        fcol[l][1] = rgb(tr + (SKY[0] - tr) * m2, tg + (SKY[1] - tg) * m2, tb + (SKY[2] - tb) * m2);
        for (int i = 0; i < nfr[l]; i++) {
            unsigned h = hashu(l * 1000 + i * 37 + 5);
            frun[l][i].x = (short)(i * FBW / nfr[l] + (h & 15));
            frun[l][i].w = (short)(2 + (h >> 8) % 4);        /* pixel pairs */
            frun[l][i].top = (short)(l ? 88 + (h >> 12) % 40 : 128 + (h >> 12) % 30);
        }
    }
}

/* Draws the treeline: bw says how much of it is there (trunks appear one by one as the forest nears). */
static void far_forest(float camx, float bw) {
    for (int l = 0; l < 2; l++) {
        int base = (int)(camx * (l ? 20 : 10)) & (FBW - 1);
        for (int i = 0; i < nfr[l]; i++) {
            if (hashu(l * 77 + i * 13 + 3) % 100 >= (unsigned)(bw * 100)) continue;
            int xp = (((frun[l][i].x - base) & (FBW - 1)) * 2), w = frun[l][i].w * 2, top = frun[l][i].top;
            for (int rep = 0; rep < 2; rep++) {
                int x = xp - rep * FBW * 2;
                if (x + w * 3 < 0 || x - w > W) continue;
                for (int t = 0; t < 7; t++) {                         /* pine crown: seven tiers, widening to a cone */
                    int tw = (int)(w * (1.0f + 0.7f * t));
                    rect(x + w / 2 - tw / 2, top + t * 6, tw, 6, fcol[l][0]);
                }
                if (HOR - 30 > top + 42) rect(x, top + 42, w, HOR - 30 - (top + 42), fcol[l][0]);
                rect(x, HOR - 30, w, 30 + nfog, fcol[l][1]);
            }
        }
    }
}

static float softfog(float z) { return z < 1.5f ? 0 : 1 - expf((1.5f - z) / 16.0f); }   /* softer than the rest, so the forest shows from far */

static void trunk(float z, float dx, unsigned h) {
    float s = F / z, r = 0.17f + (h & 15) * 0.016f;          /* radius 0.17 to 0.41 m */
    int cx = W / 2 + (int)(dx * s), wp = (int)(r * s + 0.5f);
    if (wp < 1) wp = 1;
    int xa = cx - wp, xb = cx + wp;
    if (xb <= 0 || xa >= W) return;
    int foot = HOR + (int)(EYE * s), yb = foot > H ? H : foot, mist = foot - (int)(0.7f * s);
    int ya = HOR + (int)((EYE - (15 + (h >> 4) % 8)) * s);   /* trunks are 15 to 22 m tall */
    if (ya < 0) ya = 0;
    int fa = (int)(softfog(z) * 256), fb = fa + (256 - fa) * 4 / 10;
    unsigned char d = zq(z);
    int tshift = (h >> 8) & 63, dv = (int)(20.0f / s * 65536);   /* bark rows: 20 per metre of height */
    int v0 = (int)(foot * (20.0f / s) * 65536) - ya * dv;
    int pitch = buf->pitch / 4, st = flip ? -pitch : pitch;
    for (int x = xa < 0 ? 0 : xa; x < xb && x < W; x++) {
        float t = (x - cx + 0.5f) / wp;
        float sh = 0.30f + 0.70f * sqrtf(1 - t * t) * (0.8f - 0.2f * t);   /* round, lit from the left */
        Uint32 pa[8], pb[8];
        for (int i = 0; i < 8; i++) {
            int c[3];
            for (int k = 0; k < 3; k++) c[k] = (int)(barkc[i][k] * sh);
            pa[i] = rgb((c[0] * (256 - fa) + SKY[0] * fa) >> 8, (c[1] * (256 - fa) + SKY[1] * fa) >> 8, (c[2] * (256 - fa) + SKY[2] * fa) >> 8);
            pb[i] = rgb((c[0] * (256 - fb) + SKY[0] * fb) >> 8, (c[1] * (256 - fb) + SKY[1] * fb) >> 8, (c[2] * (256 - fb) + SKY[2] * fb) >> 8);
        }
        int tx = ((x - xa) * 40 / (2 * wp) + tshift) & 63, v = v0;
        Uint32 *q = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - ya : ya) * buf->pitch) + (flip ? W - 1 - x : x);
        for (int y = ya; y < yb; y++, q += st, v -= dv)
            if (zb[y][x >> 1] >= d) *q = (y > mist ? pb : pa)[bark[(v >> 16) & 63][tx]];
    }
}

/* Loose stalks, trunks, fence panels, zombies and the ammo box share one far-to-near list. */
#define STEP 0.9f        /* stalk spacing along a wall */
#define CFAR 10.0f
#define TALL 1.45f       /* stalk sprites are enlarged to stand as high as the walls */
typedef struct { float z, x; int kind, id; } Item;   /* kind 0 stalk, 1 zombie, 2 ammo box, 3 trunk, 4 fence panel */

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
    if (veg && forest_ok) {
        int c0 = (int)floorf(g.dist / TCELL), c1 = (int)floorf((g.dist + TFAR) / TCELL);
        for (int c = c0; c <= c1; c++)
            for (int side = 0; side < 2; side++)
                for (int j = 0; j < 2; j++) {
                    unsigned h = hashu((unsigned)c * 977 + side * 131 + j * 7919 + 12345);
                    float u = (c + (h >> 8) % 100 * 0.01f) * TCELL, z = u - g.dist;
                    if (z < 0.8f || z > TFAR || n >= 240) continue;
                    if ((h >> 16) % 100 >= (unsigned)(treef(u) * 55)) continue;
                    float dx = (side ? 1 : -1) * (6.4f + (h >> 24) * 0.03f) - camx;
                    if (fabsf(dx) > 0.8f * z + 1.5f) continue;
                    it[n++] = (Item){z, dx, 3, (int)(h >> 1)};
                }
        if (fence_ok) {                                       /* a short, broken fence with a gate, 3 m before each forest */
            int k = (int)ceilf((g.dist + 0.5f - FENCE_U) / 1000.0f);
            if (k < 0) k = 0;
            float z = FENCE_U + 1000.0f * k - g.dist;
            if (z > 0.6f && z < FFAR)
                for (int i = -7; i <= 7; i++) {
                    unsigned h = hashu((unsigned)(k * 53 + i + 900));
                    float dx = i * 1.6f - camx;
                    if ((i >= -1 && i <= 1) || h % 100 < 12 || fabsf(dx) > 0.8f * z + 1.5f || n >= 250) continue;   /* i -1..1: the gate */
                    it[n++] = (Item){z, dx, 4, (int)(h >> 8)};
                }
        }
    }
    qsort(it, n, sizeof *it, item_cmp);
    Uint32 fogc = rgb(SKY[0], SKY[1], SKY[2]);
    for (int i = 0; i < n; i++) {
        if (it[i].kind == 1) zombie(&g.zed[it[i].id], camx);
        else if (it[i].kind == 2) ammobox(camx);
        else if (it[i].kind == 3) trunk(it[i].z, it[i].x, (unsigned)it[i].id);
        else if (it[i].kind == 4) {
            float z = it[i].z, s = F / z;
            sprite(&fence, it[i].id % 12, W / 2 + (int)(it[i].x * s), HOR + (int)(EYE * s), s, (int)(softfog(z) * 256), fogc, zq(z));
        } else {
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

/* A point on the player's path, or now and then on the one next to it (anywhere across in the forest). */
static float lane_x(int side_chance) {
    if (treef(g.dist + 35) > 0.5f) return rnd(-4.5f, 4.5f);   /* forest: open ground, no corn paths */
    int k = (int)floorf(g.camx / LANE + 0.5f);
    if (rand() % 100 < side_chance) k += k > 0 ? -1 : k < 0 ? 1 : rand() % 2 * 2 - 1;
    return k * LANE + rnd(-1.4f, 1.4f);
}

static float first_dist = 0;   /* test hook: first run starts here (--shot N START) */

static void reset(void) {
    memset(&g, 0, sizeof g);
    g.dist = first_dist; first_dist = 0;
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
    float bw = bandf(g.dist + 60);
    if (corn_ok && bw < 1) far_corn(camx, bw);
    if (bw > 0) far_forest(camx, bw);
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
    if (shot && argc > 3) first_dist = (float)atof(argv[3]);               /* test: start distance and camera x */
    float cam0 = shot && argc > 4 ? (float)atof(argv[4]) : 0;
    if (SDL_Init(SDL_INIT_VIDEO)) return 1;
    SDL_Surface *screen = SDL_SetVideoMode(W, H, 32, SDL_SWSURFACE);
    if (!screen) return 1;
    SDL_ShowCursor(SDL_DISABLE);
    buf = SDL_CreateRGBSurface(SDL_SWSURFACE, W, H, 32, screen->format->Rmask,
                               screen->format->Gmask, screen->format->Bmask, 0);
    if (!buf) return 1;
    scene_ok = load_scene("assets/field.sc", &gr[0], 1);     /* sets the fog colour, so it comes before every palette */
    forest_ok = scene_ok && load_scene("assets/forest.sc", &gr[1], 0);
    for (int i = 0; i < 64 * 64; i++) dth[i] = rand() & 255;
    for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) tex[y][x] = rand() % 16;
    for (int y = 1; y < H - HOR; y++)
        for (int i = 0; i < 16; i++) pal[y][i] = fogged(30 + i * 3, 34 + i * 3, 20 + i * 2, EYE * F / y);
    if (scene_ok) build_scene();
    spr_ok = load_sprites();
    pis_ok = spr_ok && load_pistol();      /* same 32-bit layout requirement as the zombie sprites */
    corn_ok = spr_ok && load_sheet("assets/corn.zs", &corn);
    fence_ok = spr_ok && load_sheet("assets/fence.zs", &fence);
    build_band();
    build_bark();
    build_forest_band();
    build_moon();
    wall_ok = spr_ok && load_walls();
    if (spr_ok) {
        find_eyes();
        for (int i = 0; i < SPR_TYPES; i++) tint_sheet(&spr[i], 125, 132, 170);
    }
    if (corn_ok) tint_sheet(&corn, 112, 108, 140);
    if (fence_ok) tint_sheet(&fence, 170, 164, 200);   /* paler than the corn: moonlit grey wood */
    if (pis_ok)
        for (int i = 0; i < PIS_FRAMES; i++)
            if (i != 1) tint(pis.px[i], pis.w * pis.h, 140, 145, 185);   /* the flash frame stays bright */
    FILE *f = fopen("best.txt", "r");
    if (f) { if (fscanf(f, "%d", &best) != 1) best = 0; fclose(f); }
    reset();
    g.camx = cam0;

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
