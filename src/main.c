/* 0.16: realistic horror scenery: night grade and moonlight, ground mist, contact shadows, vignette, new pine and dead-tree treeline, finer ground (64 texels/m), farmhouse and crows. */
/* 0.13: forest trees redrawn, far treeline parallax fixed, player cannot die (GOD).
   0.12: night corn field turns into a forest at 500 m (then back every 500 m): fence, trunks, treeline, forest ground.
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
#define GOD 1            /* 1: the player cannot die (hits still shake and flash the screen, hearts stay full). 0: normal */

/* v own walking speed (m/s), aim: where it heads relative to the player, notice: distance at which it starts
   steering, wob: personal offset for weaving and stumbling, mir: drawn mirrored. */
typedef struct { float x, z, flash, fall, phase, v, aim, notice, wob; int hp, type, mir, hunter; } Zombie;

/* Pre-rendered sprites (see tools/). Each has 4 mip levels; frames 0-15 walk, 16-19 fall. */
#define SPR_TYPES 3
#define SPR_LEVELS 4
#define SPR_FRAMES 20          /* most frames in a sheet: zombies have 20, corn and fence 12 */
#define SPR_WALK 16
typedef struct {
    int w[SPR_LEVELS], h[SPR_LEVELS];
    float cw, ch, foot;                          /* canvas width, height and foot offset, metres */
    Uint16 *px[SPR_LEVELS][SPR_FRAMES];          /* RGB565, 0xF81F = transparent */
    Uint16 *span[SPR_LEVELS][SPR_FRAMES];        /* per row: first visible column, one past the last */
    int n;                                       /* frames in this sheet */
    Uint16 eye[SPR_WALK][4];                     /* zombies: x1, y1, x2, y2 in level 0 pixels */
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
static int flip = DEFAULT_FLIP, best = 0, stress = 0, fx = 1;   /* fx: mist, vignette, far details (L1 toggles, to measure their cost) */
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
#define GW 512
#define GH 1024
#define GLU 5
#define GLV 8
#define TPM 64                 /* texels per metre at level 0 (0.16: was 32) */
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
            hd[0] < 1 || hd[0] > SPR_FRAMES || hd[3] != SPR_LEVELS) { fclose(f); return 0; }
        sp->n = hd[0];
        sp->cw = hd[4] / 1000.0f; sp->ch = hd[5] / 1000.0f; sp->foot = hd[6] / 1000.0f;
        for (int l = 0; l < SPR_LEVELS; l++) {
            int w = sp->w[l] = hd[1] >> l, h = sp->h[l] = hd[2] >> l;
            for (int fr = 0; fr < sp->n; fr++) {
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
        if (sp->n == SPR_FRAMES && fread(sp->eye, sizeof sp->eye, 1, f) != 1) { fclose(f); return 0; }
        fclose(f);
    return 1;
}

static int load_sprites(void) {
    for (int t = 0; t < SPR_TYPES; t++) {
        char name[64];
        snprintf(name, sizeof name, "assets/zombie%d.zs", t);
        if (!load_sheet(name, &spr[t]) || spr[t].n != SPR_FRAMES) return 0;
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
        for (int fr = 0; fr < sp->n; fr++) tint(sp->px[l][fr], sp->w[l] * sp->h[l], r, gr, b);
}

/* Scaled sprite draw: picks the smallest mip level that is still big enough, samples nearest,
   visits only the visible span of each row, blends toward the fog colour by fa/256, and writes
   rotated if the picture is flipped. */
static void shadow(int cx, int foot, float s, float rm, float z);
static int spr_mist = 0, spr_fy = 0;     /* extra ground fog around a sprite's feet: height in pixels, screen row of the foot (0 = off) */
static void sprite(const Sprite *sp, int frame, int cx, int foot, float s, int fa, Uint32 fogc, unsigned char depth, int mir) {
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
    for (int x = xa; x < xb; x++) xmap[x] = (int)(((long long)x * xs) >> 16), xmap[x] = mir ? sp->w[l] - 1 - xmap[x] : xmap[x];
    unsigned inv = 256 - fa, frb = (fogc & 0xFF00FF) * fa, fg = (fogc & 0xFF00) * fa;
    int step = flip ? -1 : 1;
    for (int y = ya; y < yb; y++) {
        int sy = (int)(((long long)y * ys) >> 16);
        int a = spans[sy * 2], b = spans[sy * 2 + 1];
        if (a >= b) continue;                                  /* nothing visible in this row */
        if (mir) { int t = a; a = sw - b; b = sw - t; }
        /* destination columns that can land inside [a, b), with a column of margin each side */
        int lo = (int)((((long long)a << 16) + xs - 1) / xs) - 1, hi = (int)((((long long)b << 16) - 1) / xs) + 2;
        if (lo < xa) lo = xa;
        if (hi > xb) hi = xb;
        if (lo >= hi) continue;
        const Uint16 *row = src + sy * sw;
        int yy = y0 + y, xx = x0 + lo;
        unsigned rfa = fa;
        if (spr_mist > 0 && yy > spr_fy - spr_mist) {
            int up = spr_fy - yy < 0 ? 0 : spr_fy - yy;                  /* pixels above the foot */
            rfa = fa + ((256 - fa) * 150 >> 8) * (spr_mist - up) / spr_mist;
            if (rfa > 255) rfa = 255;
            inv = 256 - rfa; frb = (fogc & 0xFF00FF) * rfa; fg = (fogc & 0xFF00) * rfa;
        } else if (spr_mist > 0) { inv = 256 - fa; frb = (fogc & 0xFF00FF) * fa; fg = (fogc & 0xFF00) * fa; }
        Uint32 *d = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - yy : yy) * buf->pitch) + (flip ? W - 1 - xx : xx);
        if (rfa == 0) {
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
static void zombie(const Zombie *q, float camx) {
    if (spr_ok) {
        float s = F / q->z, f = fogf(q->z);
        int d = (int)(q->fall * 4 / 0.6f);
        int fr = q->hp > 0 ? (int)q->phase % SPR_WALK : SPR_WALK + (d > 3 ? 3 : d);
        int fa = (int)((f > 1 ? 1 : f) * 256), cx = W / 2 + (int)((q->x - camx) * s);
        Uint32 fogc = rgb(SKY[0], SKY[1], SKY[2]);
        if (q->flash > 0) { fogc = rgb(150, 30, 25); fa = 150; }
        const Sprite *sp = &spr[q->type];
        int foot = HOR + (int)(EYE * s);
        shadow(cx, foot, s, q->type == 1 ? 0.62f : 0.46f, q->z);
        if (q->flash <= 0 && q->z > 2) { spr_mist = (int)(0.6f * s); spr_fy = foot; }     /* feet stand in ground fog */
        sprite(sp, fr, cx, foot, s, fa, fogc, zq(q->z), q->mir);
        spr_mist = 0;
        if (q->hp > 0 && q->z > 3 && q->z < 28) {             /* pale eyes that carry through the fog */
            float m = sp->ch * s / sp->h[0];                  /* screen pixels per sprite pixel */
            int size = q->z < 9 ? 3 : 2, lum = 225 - (int)(q->z * 4);
            Uint32 c = rgb(lum, lum + 15, lum - 20);
            for (int e = 0; e < 2; e++) {
                int px = sp->eye[fr][e * 2], py = sp->eye[fr][e * 2 + 1];
                if (q->mir) px = sp->w[0] - px;
                int x = cx + (int)((px - sp->w[0] / 2) * m) - size / 2;
                int y = foot + (int)(sp->foot * s) - (int)((sp->h[0] - py) * m) - 1;
                if (x >= 0 && x + size <= W && y >= 0 && y < H - 1 && zb[y][x >> 1] >= zq(q->z)) rect(x, y, size, 2, c);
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
static Uint32 wpal[4][34][32];       /* [shade: 0 normal, 1 moonlit top, 2 dark foot, 3 side away from the moon][0..31 fog levels, 32 and 33 darkened for very close corn] */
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
    static const float gd[4][3] = {{.62f, .70f, .98f}, {1.05f, 1.14f, 1.65f}, {.32f, .38f, .58f}, {.42f, .49f, .74f}};
    for (int v = 0; v < 4; v++) {
        for (int i = 1; i < 32; i++) {
            const unsigned char *c = hd + 4 + i * 3;
            int r = clampi((int)(c[0] * gd[v][0]), 0, 255), g2 = clampi((int)(c[1] * gd[v][1]), 0, 255), b = clampi((int)(c[2] * gd[v][2]), 0, 255);
            for (int lv = 0; lv < 32; lv++) wpal[v][lv][i] = rgb(r + (SKY[0] - r) * lv / 31, g2 + (SKY[1] - g2) * lv / 31, b + (SKY[2] - b) * lv / 31);
            wpal[v][32][i] = rgb(r * 9 / 16, g2 * 9 / 16, b * 10 / 16);
            wpal[v][33][i] = rgb(r * 12 / 16, g2 * 12 / 16, b * 13 / 16);
        }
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
                int ltop = (int)ftop + (int)(0.55f * F / z) + 1, dbot = (int)fbot - (int)(1.1f * F / z), sbase = dir > 0 ? 3 : 0;
                for (int y = ya; y < yb; y++, v += dv) {
                    if (got[y]) continue;
                    int c = src[(v < 0 ? 0 : v > vmax ? vmax : v) >> 16];
                    if (!c) continue;
                    Uint32 p = wpal[y < ltop ? 1 : y >= dbot ? 2 : sbase][y < mist || fl > 31 ? fl : fl + (31 - fl) / 3][c];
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
    int base = (int)(camx * 5) & (BW - 1);                   /* far away: slides only a few pixels per metre */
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
#define BKV 128            /* bark texture: 64 columns around the trunk, 128 rows = 4 m of height */
static unsigned char bark[3][BKV][64];   /* low 3 bits: brightness 0-7; bit 3: moss may grow here */
static const unsigned char barkc[12][3] = {{9,9,12},{14,13,17},{20,19,23},{27,25,28},{34,31,33},{42,38,38},{52,46,44},{64,56,52},
                                           {9,15,10},{15,23,14},{22,32,19},{31,43,26}};   /* 8 bark greys, 4 moss greens */

/* Smooth value noise that repeats every pu cells sideways and pv cells vertically. */
static float vnoise(float u, float v, int pu, int pv, unsigned seed) {
    int iu = (int)floorf(u), iv = (int)floorf(v);
    float fu = u - iu, fv = v - iv;
    fu = fu * fu * (3 - 2 * fu); fv = fv * fv * (3 - 2 * fv);
    float c[2][2];
    for (int j = 0; j < 2; j++)
        for (int i = 0; i < 2; i++)
            c[j][i] = (hashu(seed + (unsigned)(((iu + i) % pu + pu) % pu) * 7919u + (unsigned)(((iv + j) % pv + pv) % pv) * 104729u) & 1023) / 1023.0f;
    return (c[0][0] * (1 - fu) + c[0][1] * fu) * (1 - fv) + (c[1][0] * (1 - fu) + c[1][1] * fu) * fv;
}

/* Deep meandering fissures, flat ridges, cross cracks, pale lichen, a few knots, and a moss mask. */
static void build_bark1(int bv) {
    unsigned sd = (unsigned)bv * 1013u;
    float fis = bv == 1 ? 5.0f : bv == 2 ? 8.0f : 7.0f, wid = bv == 2 ? 1.5f : bv == 1 ? 0.6f : 1.0f;
    for (int y = 0; y < BKV; y++)
        for (int x = 0; x < 64; x++) {
            float nu = x / 64.0f * fis, nv = y / (float)BKV * 4;
            float fc = nu + (vnoise(nu, nv, (int)fis, 4, 11 + sd) - 0.5f) * 1.5f;
            float d = fabsf(fc - floorf(fc + 0.5f));
            float wd = (0.09f + 0.09f * vnoise(nu * 2, nv * 3, (int)fis * 2, 12, 23 + sd)) * wid;
            float grain = vnoise(x / 2.0f, y / 2.0f, 32, 64, 31);
            int lv;
            if (d < wd) lv = grain > 0.6f ? 1 : 0;
            else if (d < wd + 0.1f) lv = 2 + (grain > 0.5f);
            else lv = 4 + (int)(grain * 3);
            if (vnoise(nu * 2, nv * 8, 14, 32, 47) < 0.17f) lv -= 2;
            if (lv >= 4 && vnoise(nu * 1.5f, nv * 3, 10, 12, 59) > 0.78f) lv = 7;
            int moss = vnoise(x / 16.0f, y / 25.6f, 4, 5, 71) > 0.42f;
            for (int k = 0; k < 3; k++) {
                float ku = (float)(hashu(k * 3 + 1) % 64), kv = (float)(hashu(k * 3 + 2) % BKV);
                float du = fabsf(x - ku); if (du > 32) du = 64 - du;
                float dd = sqrtf(du * du + (y - kv) * (y - kv) / 2.6f);
                if (dd < 2.5f) lv = 0; else if (dd < 4.5f) lv = 6;
            }
            if (bv == 1) lv += 1;                         /* pale, smoother bark (birch-like) with dark scars */
            if (bv == 2) lv -= (lv > 2);                  /* dark charred bark */
            bark[bv][y][x] = (unsigned char)(clampi(lv, 0, 7) | (moss << 3));
        }
}

static void build_bark(void) { for (int v = 0; v < 3; v++) build_bark1(v); }

#define FBW 512
#define NPT 8                                   /* silhouette types per layer: 0-5 pines, 6-7 dead trees */
#define NPL 3
static const int plh[NPL] = {92, 170, 215};     /* mask height in rows */
static const int plw[NPL] = {26, 44, 64};       /* mask width in pixel pairs */
static const int pln[NPL] = {44, 26, 12};       /* trees per 512-column wrap */
static const int plbase[NPL] = {8, 16, 26};     /* foot row below the horizon (hidden in the mist) */
static const float plpar[NPL] = {3, 6, 8};      /* columns per metre of steering: about 65, 33 and 25 m away */
static unsigned char *pmask[NPL][NPT];
static Uint32 frow[NPL][H], frim[NPL];          /* colour per screen row (fades into the mist), and the moonlit edge */
typedef struct { short x, type, dy; } PTree;
static PTree ptree[NPL][44];

static void mset(unsigned char *m, int w, int h, int x, int y) { if (x >= 0 && x < w && y >= 0 && y < h) m[y * w + x] = 1; }

/* A bare branch that climbs outward and forks once. ang: radians above horizontal; pair columns are twice as wide as rows. */
static void pbranch(unsigned char *m, int w, int h, float x, float y, float ang, float len, int depth) {
    float dx = cosf(ang) * 0.5f, dy = -sinf(ang);
    for (int i = 0; i < (int)len; i++) {
        mset(m, w, h, (int)(x + 0.5f), (int)(y + 0.5f));
        x += dx; y += dy;
        if (depth > 0 && i == (int)(len * 0.55f)) pbranch(m, w, h, x, y, ang + (hashu((unsigned)(x * 31 + y * 17)) & 1 ? 0.7f : -0.5f), len * 0.55f, depth - 1);
    }
}

static void make_tree(unsigned char *m, int w, int h, unsigned seed, int dead) {
    int cx = w / 2;
    if (!dead) {
        int tiers = 7 + seed % 5;
        float wmax = w / 2 - 1.5f, cend = 0.78f + (seed >> 9) % 10 * 0.01f, lean = ((int)((seed >> 5) % 7) - 3) * 0.035f;
        for (int j = 0; j < h; j++) {
            float f = (float)j / h;
            int ctr = cx + (int)(lean * (h - j) * 0.35f);
            if (f > 0.05f) mset(m, w, h, ctr, j);
            if (f < cend) {
                float tp = f * tiers - floorf(f * tiers), prof = powf(f / cend, 0.85f);
                float hw = f < 0.06f ? 0.5f : wmax * (0.04f + 0.96f * prof) * (0.5f + 0.5f * tp);
                for (int x = -(int)hw - 1; x <= (int)hw + 1; x++) {
                    float ax = fabsf((float)x) / (hw + 0.5f);
                    unsigned n = hashu(seed * 131 + (unsigned)j * 17 + (unsigned)(x + 64) * 3);
                    float keep = ax < 0.55f ? 0.97f : 0.97f - (ax - 0.55f) * 1.1f;
                    if (ax <= 1.0f && n % 1000 < keep * 1000) mset(m, w, h, ctr + x, j);
                }
            } else if (hashu(seed * 7 + (unsigned)j) % 100 < 13) {                 /* dead stubs on the bare lower trunk */
                int len = 2 + hashu(seed * 3 + (unsigned)j) % 6, dir = hashu(seed + (unsigned)j * 5) & 1 ? 1 : -1;
                for (int i = 1; i <= len; i++) mset(m, w, h, ctr + dir * i, j - i / 3);
            }
        }
    } else {
        float ph = (seed % 100) * 0.1f;
        for (int j = (int)(h * 0.04f); j < h; j++) mset(m, w, h, cx + (int)(1.6f * sinf(j * 0.05f + ph)), j);
        int nb = 7 + seed % 4;
        for (int b = 0; b < nb; b++) {
            unsigned q = hashu(seed * 53 + (unsigned)b * 977);
            int j = (int)(h * (0.12f + 0.55f * ((q % 100) / 100.0f)));
            float x = cx + 1.6f * sinf(j * 0.05f + ph), ang = 0.25f + ((q >> 8) % 10) * 0.07f, len = w * (0.18f + ((q >> 12) % 10) * 0.03f);
            pbranch(m, w, h, x, (float)j, ((q >> 20) & 1) ? 3.14159f - ang : ang, len, 2);
        }
    }
}

static void build_forest_band(void) {
    static const float mix[NPL] = {0.86f, 0.70f, 0.52f};      /* how much of the fog colour each layer takes: far, middle, near */
    for (int l = 0; l < NPL; l++) {
        const int tr = 12, tg = 13, tb = 21;
        for (int y = 0; y < H; y++) {
            float up = ramp((float)y, HOR - 90.0f, HOR + 6.0f);       /* the lower part sits in ever thicker ground mist */
            float m = mix[l] + (1 - mix[l]) * 0.75f * up;
            frow[l][y] = rgb(tr + (SKY[0] - tr) * m, tg + (SKY[1] - tg) * m, tb + (SKY[2] - tb) * m);
        }
        float rm = mix[l] * 0.62f;
        frim[l] = rgb(tr + 10 + (SKY[0] - tr) * rm, tg + 13 + (SKY[1] - tg) * rm, tb + 26 + (SKY[2] - tb) * rm);
        for (int k = 0; k < NPT; k++) {
            if (!pmask[l][k]) pmask[l][k] = malloc((size_t)plw[l] * plh[l]);
            if (!pmask[l][k]) continue;
            memset(pmask[l][k], 0, (size_t)plw[l] * plh[l]);
            make_tree(pmask[l][k], plw[l], plh[l], hashu(l * 91 + k * 13 + 1), k >= 6);
        }
        for (int i = 0; i < pln[l]; i++) {
            unsigned h = hashu(l * 1000 + i * 37 + 5);
            ptree[l][i].x = (short)(i * FBW / pln[l] + (h & 15));
            ptree[l][i].type = (short)((h >> 4) % NPT);
            ptree[l][i].dy = (short)((h >> 12) % 5) - 2;
        }
    }
}

/* Draws the treeline: bw says how much of it is there (trees appear one by one as the forest nears). */
static void far_forest(float camx, float bw) {
    for (int l = 0; l < NPL; l++) {
        int base = (int)(camx * plpar[l]) & (FBW - 1), w = plw[l], hgt = plh[l];
        for (int i = 0; i < pln[l]; i++) {
            if (hashu(l * 77 + i * 13 + 3) % 100 >= (unsigned)(bw * 100)) continue;
            const PTree *t = &ptree[l][i];
            const unsigned char *m = pmask[l][t->type];
            if (!m) continue;
            int xp = (t->x - base) & (FBW - 1);
            int bot = HOR + plbase[l] + t->dy, top = bot - hgt;
            for (int rep = 0; rep < 2; rep++) {
                int x0 = xp - rep * FBW - w / 2;
                if (x0 >= W / 2 || x0 + w <= 0) continue;
                int xa = x0 < 0 ? -x0 : 0, xb = x0 + w > W / 2 ? W / 2 - x0 : w;
                for (int j = top < 0 ? -top : 0; j < hgt; j++) {
                    int y = top + j;
                    if (y >= H) break;
                    Uint32 c = frow[l][y], rim = y < HOR - 50 ? frim[l] : c;
                    Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
                    const unsigned char *mr = m + j * w;
                    for (int x = xa; x < xb; x++) {
                        if (!mr[x]) continue;
                        int col = x0 + x, i2 = flip ? W - 2 - col * 2 : col * 2;
                        p[i2] = p[i2 + 1] = (x + 1 >= w || !mr[x + 1]) && l > 0 ? rim : c;
                    }
                }
            }
        }
    }
}

static float softfog(float z) { return z < 1.5f ? 0 : 1 - expf((1.5f - z) / 16.0f); }   /* softer than the rest, so the forest shows from far */

static inline void put(int x, int y, Uint32 c, unsigned char d) {
    if ((unsigned)x >= W || (unsigned)y >= H || zb[y][x >> 1] < d) return;
    ((Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch))[flip ? W - 1 - x : x] = c;
}

/* A thick straight line with a thickness that runs from t0 to t1 pixels; used for branches. */
static void limb(float xa, float ya, float xb, float yb, float t0, float t1, Uint32 c, unsigned char d) {
    float ln = fabsf(xb - xa) > fabsf(yb - ya) ? fabsf(xb - xa) : fabsf(yb - ya);
    int n = (int)ln + 1;
    if (n > 500) return;
    for (int i = 0; i <= n; i++) {
        float f = (float)i / n, th = t0 + (t1 - t0) * f;
        int x = (int)(xa + (xb - xa) * f), y = (int)(ya + (yb - ya) * f), w = (int)(th + 0.5f);
        if (w < 1) w = 1;
        for (int j = 0; j < w; j++) for (int k = 0; k < w; k++) put(x + k - w / 2, y + j - w / 2, c, d);
    }
}

/* One tree. The trunk is drawn row by row from its foot: it tapers, flares into roots at the base, leans and bends a little,
   and its bark wraps around the cylinder (compressed toward the edges). Moss on the lower part, dead limbs further up, and for
   trees whose top is on screen a ragged conifer crown. About one tree in six is a big old one. */
static int force_dead = 0;                                          /* set by world() for the dead trees that stand in the field */
static void trunk(float z, float dx, unsigned h) {
    float s = F / z;
    int dead = force_dead || hashu(h + 99) % 6 == 0, bv = (int)(hashu(h + 7) % 3);
    float tk = dead ? 0.5f : 0.32f;
    int big = (h >> 12) % 6 == 0;
    float r = (0.20f + (h & 15) * 0.016f) * (big ? 1.9f : 1.0f);
    float TT = 15.0f + (h >> 4) % 8 + (big ? 3 : 0);
    if (dead) { big = 0; r *= 0.8f; TT *= 0.85f; }
    float lean = (((h >> 9) & 15) - 7.5f) * 0.006f, ph = ((h >> 13) & 63) * 0.1f;
    float fK = big ? 1.5f : 1.0f, flL = (0.5f + ((h >> 16) & 7) * 0.12f) * fK, flR = (0.5f + ((h >> 19) & 7) * 0.12f) * fK;
    float fd = big ? 1.7f : 2.3f;                                   /* flare dies away over about 1/fd metres */
    float hmoss = ((h >> 25) & 3) && !dead ? 0.6f + ((h >> 22) & 7) * 0.35f : 0;
    float ext = r * (1 + (flL > flR ? flL : flR)) + fabsf(lean) * TT + 0.2f;
    int cx = W / 2 + (int)(dx * s);
    if (cx + (int)(ext * s) + 2 <= 0 || cx - (int)(ext * s) - 2 >= W) return;
    float footf = HOR + EYE * s;
    int foot = (int)footf, yb = foot > H ? H : foot, mist = foot - (int)(0.7f * s);
    int ya = HOR + (int)((EYE - TT) * s);
    if (ya < 0) ya = 0;
    if (yb <= ya) return;
    int fa = (int)(softfog(z) * 256), fb = fa + (256 - fa) * 4 / 10;
    unsigned char d = zq(z);
    Uint32 col[2][16][12];                                          /* fogged colours: [lower mist][light 0-15][bark or moss index] */
    for (int k = 0; k < 16; k++) {
        float sh = 0.22f + 0.78f * k / 15.0f;
        for (int i = 0; i < 12; i++) {
            int c[3];
            for (int q = 0; q < 3; q++) c[q] = (int)(barkc[i][q] * sh);
            c[1] += (int)(7 * sh * sh * sh); c[2] += (int)(20 * sh * sh * sh);   /* cool moonlight on the lit side */
            col[0][k][i] = rgb((c[0] * (256 - fa) + SKY[0] * fa) >> 8, (c[1] * (256 - fa) + SKY[1] * fa) >> 8, (c[2] * (256 - fa) + SKY[2] * fa) >> 8);
            col[1][k][i] = rgb((c[0] * (256 - fb) + SKY[0] * fb) >> 8, (c[1] * (256 - fb) + SKY[1] * fb) >> 8, (c[2] * (256 - fb) + SKY[2] * fb) >> 8);
        }
    }
    int ucol[64], sl[64];                                           /* per screen column across the trunk: bark column and light */
    for (int i = 0; i < 64; i++) {
        float t = (i + 0.5f) / 32.0f - 1.0f;
        ucol[i] = (int)((asinf(t) / 3.14159265f + 0.5f) * 32.0f + 0.5f);
        float sh = 0.12f + 0.88f * sqrtf(1 - t * t) * (0.78f + 0.26f * t);    /* round, lit from the right: the moon is right of centre */
        if (t > 0.72f) sh += 0.55f * (t - 0.72f) / 0.28f * (1 - 0.6f * (t > 0.97f));   /* thin bright rim */
        sl[i] = clampi((int)(sh * 15.0f + 0.5f), 0, 15);
    }
    int uo = (h >> 3) & 63, vs = (int)(h >> 7) & (BKV - 1);
    for (int y = ya; y < yb; y++) {
        float hm = (footf - y) / s;
        float off = lean * hm + 0.18f * (sinf(hm * 0.33f + ph) - sinf(ph));
        float tp = 1 - tk * (hm < TT ? hm / TT : 1) + 0.04f * sinf(hm * 2.7f + ph);
        float wl = r * s * tp * (1 + flL * expf(-hm * fd)), wr = r * s * tp * (1 + flR * expf(-hm * fd));
        float c = cx + off * s;
        int xa = (int)(c - wl), xb = (int)(c + wr) + 1;
        if (xb <= 0 || xa >= W) continue;
        int inv = (64 << 16) / (xb - xa);
        int ao = hm < 0.5f ? (int)((0.5f - hm) * 7) : 0;            /* darker where it meets the ground */
        const unsigned char *brow = bark[bv][((int)(hm * 32) + vs) & (BKV - 1)];
        const Uint32 (*cl)[12] = col[y > mist];
        Uint32 *row = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        int ms = hm < hmoss;
        for (int x = xa < 0 ? 0 : xa; x < xb && x < W; x++) {
            if (zb[y][x >> 1] < d) continue;
            int ti = ((x - xa) * inv) >> 16, e = brow[(ucol[ti] + uo) & 63], idx = e & 7;
            if (ms && (e & 8)) idx = 8 + (idx >> 1);
            int k = sl[ti] - ao;
            row[flip ? W - 1 - x : x] = cl[k < 0 ? 0 : k][idx];
        }
    }
    float hbmax = dead ? TT * 0.92f : TT * 0.5f;
    int nb = dead ? 8 + (int)((h >> 26) % 5) : 3 + (int)((h >> 26) % 4);                              /* dead limbs, 2 m up to the start of the crown */
    for (int b = 0; b < nb; b++) {
        unsigned q = hashu(h * 31 + (unsigned)b * 977 + 5);
        float hb = 2.2f + (q % 100) * 0.01f * (hbmax - 2.2f), dir = (q >> 8) & 1 ? 1.0f : -1.0f;
        float L = (1.2f + ((q >> 9) & 15) * 0.14f) * (big ? 1.5f : 1) * (dead ? 1.7f : 1), ang = 0.35f + ((q >> 13) & 15) * 0.04f;
        if (dead) hb = 1.6f + (q % 100) * 0.01f * (hbmax - 1.6f);
        float th = (0.05f + ((q >> 17) & 7) * 0.01f) * (big ? 1.6f : 1) * s;
        float tp = 1 - tk * hb / TT, x0 = lean * hb + 0.18f * (sinf(hb * 0.33f + ph) - sinf(ph)) + dir * r * tp * 0.7f;
        float xs[3], hs[3];
        xs[0] = x0; hs[0] = hb;
        xs[1] = x0 + dir * L * 0.5f * cosf(ang); hs[1] = hb + L * 0.5f * sinf(ang);
        xs[2] = xs[1] + dir * L * 0.5f * cosf(ang - 0.4f); hs[2] = hs[1] + L * 0.5f * sinf(ang - 0.4f);
        Uint32 lc = col[0][4][2];
        for (int sg = 0; sg < 2; sg++)
            limb(cx + xs[sg] * s, footf - hs[sg] * s, cx + xs[sg + 1] * s, footf - hs[sg + 1] * s,
                 sg ? th * 0.55f : th, sg ? th * 0.2f : th * 0.55f, lc, d);
        if (dead) {                                                 /* forked twigs, so a dead tree has a ragged, branching outline */
            float a2 = ang + ((q >> 20) & 1 ? 0.9f : -0.5f), L2 = L * 0.45f;
            limb(cx + xs[1] * s, footf - hs[1] * s, cx + (xs[1] + dir * L2 * cosf(a2)) * s, footf - (hs[1] + L2 * sinf(a2)) * s, th * 0.5f, th * 0.15f, lc, d);
            limb(cx + xs[2] * s, footf - hs[2] * s, cx + (xs[2] + dir * L2 * 0.8f * cosf(ang + 0.7f)) * s, footf - (hs[2] + L2 * 0.8f * sinf(ang + 0.7f)) * s, th * 0.3f, th * 0.1f, lc, d);
        }
    }
    int yc = HOR + (int)((EYE - TT) * s);                           /* crown: only when the top of the tree is on screen */
    if (!dead && yc > 0 && yc < H) {
        float hc = TT * 0.5f, cr = (big ? 3.4f : 2.5f) * s;
        float xc = cx + (lean * TT + 0.18f * (sinf(TT * 0.33f + ph) - sinf(ph))) * s;
        int yend = HOR + (int)((EYE - hc) * s);
        if (yend > H) yend = H;
        Uint32 c0 = rgb((11 * (256 - fa) + SKY[0] * fa) >> 8, (15 * (256 - fa) + SKY[1] * fa) >> 8, (14 * (256 - fa) + SKY[2] * fa) >> 8);
        Uint32 c1 = rgb((19 * (256 - fa) + SKY[0] * fa) >> 8, (25 * (256 - fa) + SKY[1] * fa) >> 8, (22 * (256 - fa) + SKY[2] * fa) >> 8);
        for (int y = yc; y < yend; y++) {
            float fr = (float)(y - yc) / (yend - yc), tt = fr * 7, fx = tt - floorf(tt);
            float hw = cr * (0.04f + fr) * (0.5f + 0.5f * fx) * (0.8f + 0.4f * (hashu(h + (unsigned)y * 7) % 100) / 100.0f);
            int x0 = (int)(xc - hw), x1 = (int)(xc + hw) + 1;
            for (int x = x0; x < x1; x++) put(x, y, x < xc - hw * 0.25f ? c1 : c0, d);
        }
    }
}

/* Loose stalks, trunks, fence panels, zombies and the ammo box share one far-to-near list. */
#define STEP 0.9f        /* stalk spacing along a wall */
#define CFAR 10.0f
#define TALL 1.45f       /* stalk sprites are enlarged to stand as high as the walls */
typedef struct { float z, x; int kind, id; } Item;   /* kind 0 stalk, 1 zombie, 2 ammo box, 3 trunk, 4 fence panel, 5 dead tree in the field */

static int item_cmp(const void *a, const void *b) {
    float d = ((const Item *)b)->z - ((const Item *)a)->z;
    return (d > 0) - (d < 0);
}


/* ---- 0.16: light and atmosphere ---- */
static inline Uint32 dim(Uint32 p, int l) {                       /* darken a 0x00RRGGBB pixel: 1 -12%, 2 -25%, 3 -37%, 4 -50% */
    switch (l) {
    case 1: return p - ((p >> 3) & 0x1F1F1F);
    case 2: return p - ((p >> 2) & 0x3F3F3F);
    case 3: return p - ((p >> 2) & 0x3F3F3F) - ((p >> 3) & 0x1F1F1F);
    default: return (p >> 1) & 0x7F7F7F;
    }
}

/* Soft dark ellipse on the ground under a figure; depth-tested, so walls and nearer things cover it. */
static void shadow(int cx, int foot, float s, float rm, float z) {
    if (z > 32) return;
    int rx = (int)(rm * s), ry = (int)(rx * 0.30f) + 1;
    if (rx < 2) return;
    unsigned char d = zq(z);
    int inner = z < 14 ? 4 : 3, outer = z < 14 ? 2 : 1;
    for (int j = -ry; j <= ry; j++) {
        int y = foot + j;
        if (y < 0 || y >= H) continue;
        float t = (float)j / ry;
        int half = (int)(rx * sqrtf(1 - t * t));
        Uint32 *row = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        for (int x = cx - half; x <= cx + half; x++) {
            if ((unsigned)x >= W || zb[y][x >> 1] < d) continue;
            float u = (float)(x - cx) / rx;
            Uint32 *q = &row[flip ? W - 1 - x : x];
            *q = dim(*q, u * u + t * t < 0.38f ? inner : outer);
        }
    }
}

/* Vignette: smooth fall-off toward the edges, a multiplier (256 = unchanged) from tables made at start. */
static unsigned short vgx[W], vgy[H];
static void build_vignette(void) {
    for (int x = 0; x < W; x++) { int e = x < W - 1 - x ? x : W - 1 - x; float f = 1 - ramp((float)e, 0, 150); vgx[x] = (unsigned short)(256 - 118 * f * f); }
    for (int y = 0; y < H; y++) {
        int e = H - 1 - y;
        float t = 1 - ramp((float)y, 0, 80), b = 1 - ramp((float)e, 0, 90);
        float f = t > b ? t : b;
        vgy[y] = (unsigned short)(256 - 100 * f * f);
    }
}
static void vignette(void) {
    for (int y = 0; y < H; y++) {
        unsigned my = vgy[flip ? H - 1 - y : y];
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + y * buf->pitch);
        if (my == 256) {
            for (int x = 0; x < 150; x++) {
                unsigned m = vgx[x];
                for (int k = 0; k < 2; k++) {
                    Uint32 *q = k ? &p[W - 1 - x] : &p[x], c = *q;
                    *q = ((((c & 0xFF00FF) * m) >> 8) & 0xFF00FF) | ((((c & 0xFF00) * m) >> 8) & 0xFF00);
                }
            }
        } else {
            for (int x = 0; x < W; x++) {
                unsigned m = vgx[x] < my ? vgx[x] : my;
                Uint32 c = p[x];
                p[x] = ((((c & 0xFF00FF) * m) >> 8) & 0xFF00FF) | ((((c & 0xFF00) * m) >> 8) & 0xFF00);
            }
        }
    }
}

/* Ground mist: patches and wisps fixed in the world (they drift slowly), seen in perspective, plus a low ribbon over the
   horizon that hides the line where the tree bases meet the ground. Noise tile: 128 x 128 cells of 1 m. */
#define MN 128
static unsigned char mistn[MN][MN];
static void build_mist(void) {
    for (int y = 0; y < MN; y++)
        for (int x = 0; x < MN; x++) {
            float n = 0.5f * vnoise(x / 8.0f, y / 8.0f, 16, 16, 301) + 0.3f * vnoise(x / 3.2f, y / 3.2f, 40, 40, 311) + 0.2f * vnoise(x / 1.6f, y / 1.6f, 80, 80, 321);
            mistn[y][x] = (unsigned char)clampi((int)(n * 255), 0, 255);
        }
}
static inline int mist_at(float u, float v) {                       /* bilinear, 0-255 */
    int iu = (int)floorf(u), iv = (int)floorf(v);
    int fu = (int)((u - iu) * 256), fv = (int)((v - iv) * 256);
    iu &= MN - 1; iv &= MN - 1;
    int iu1 = (iu + 1) & (MN - 1), iv1 = (iv + 1) & (MN - 1);
    int a = mistn[iv][iu] * (256 - fu) + mistn[iv][iu1] * fu, b = mistn[iv1][iu] * (256 - fu) + mistn[iv1][iu1] * fu;
    return (a * (256 - fv) + b * fv) >> 16;
}
static inline void mixpx(Uint32 *q, Uint32 fc, int a) {             /* blend toward fc by a/256 */
    Uint32 p = *q, inv = 256 - a;
    *q = ((((p & 0xFF00FF) * inv + (fc & 0xFF00FF) * a) >> 8) & 0xFF00FF) | ((((p & 0xFF00) * inv + (fc & 0xFF00) * a) >> 8) & 0xFF00);
}
static void ground_mist(float camx) {
    if (!scene_ok) return;
    Uint32 mc = rgb(SKY[0] + 18, SKY[1] + 20, SKY[2] + 26);
    float t = g.time;
    /* ribbon over the horizon */
    for (int y = HOR - 34; y <= HOR + nfog + 10 && y < H; y++) {
        float prof = y < HOR ? ramp((float)y, HOR - 34.0f, (float)HOR) : 1 - ramp((float)y, (float)HOR + nfog, (float)HOR + nfog + 10);
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        for (int x = 0; x < W; x += 8) {
            int n = mist_at(x * 0.045f + camx * 0.2f + t * 0.9f, y * 0.11f + 7.0f);
            int a0 = (int)(prof * prof * (40 + n * 0.30f)), a;
            if (a0 < 3) continue;
            for (int k = 0; k < 8; k++) { a = a0; int xx = x + k, i = flip ? W - 1 - xx : xx; mixpx(&p[i], mc, a); }
        }
    }
    /* patches on the ground ahead, from 4 m out to the fog */
    int rmax = (int)(EYE * F / 4.0f);
    for (int r = nfog + 2; r < rmax && r < H - HOR; r++) {
        float z = rz[r], k = z / F, amax = 150 * ramp(z, 4, 11) * (1 - 0.5f * ramp(z, 22, 45));
        int y = HOR + r;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        float wx = camx - 320 * k + t * 0.25f, wz = g.dist + z + t * 0.35f;
        int prev = 0;
        for (int x = 0; x <= W; x += 8) {
            int n = mist_at(wx + x * k, wz) - 104;                  /* patches where the noise is high */
            int cur = n <= 0 ? 0 : (int)(n * amax / 90.0f);
            if (cur > 150) cur = 150;
            if (x > 0 && (cur | prev)) {
                for (int q = 0; q < 8; q += 2) {
                    int a = prev + (cur - prev) * q / 8;
                    if (a < 3) continue;
                    int xx = x - 8 + q, i = flip ? W - 2 - xx : xx;
                    mixpx(&p[i], mc, a); mixpx(&p[i + 1], mc, a);
                }
            }
            prev = cur;
        }
    }
}

/* Far details: crows over the field, and a lit farmhouse or a ruined shed on the horizon. Both belong to the field scenes. */
static void far_details(float camx) {
    float fld = cornf(g.dist + 60);
    if (fld < 0.5f) return;
    float t = g.time;
    Uint32 dk = rgb(16, 16, 26);
    for (int k = 0; k < 5; k++) {                                   /* crows: slow circles, flapping wings */
        int cx = W / 2 + (int)(230 * sinf(t * (0.10f + k * 0.017f) + k * 1.9f)) - (int)(camx * 3);
        int cy = 38 + k * 15 + (int)(14 * sinf(t * 0.31f + k * 2.3f));
        int up = ((int)(t * 7 + k * 3) & 3) < 2 ? 1 : 0;
        rect(cx - 2, cy + up, 2, 1, dk); rect(cx, cy + 1, 2, 1, dk); rect(cx + 2, cy + up, 2, 1, dk);
    }
    int seg = (int)floorf(g.dist / 1000.0f), off = (int)(g.dist - seg * 1000.0f);
    float vis = ramp((float)off, 60, 140) * (1 - ramp((float)off, 380, 470)) * fld;
    if (vis <= 0.02f) return;
    int sx = 236 - (int)(camx * 5) + (seg & 1 ? 120 : 0), gy = HOR - 26;
    Uint32 body = rgb(SKY[0] + (int)((14 - SKY[0]) * vis * 0.92f), SKY[1] + (int)((14 - SKY[1]) * vis * 0.92f), SKY[2] + (int)((22 - SKY[2]) * vis * 0.92f));
    if (!(seg & 1)) {                                               /* farmhouse with chimney, barn roof and a silo */
        rect(sx, gy - 22, 56, 22, body);
        for (int i = 0; i < 12; i++) rect(sx - 6 + i * 2, gy - 22 - (i < 6 ? i * 3 : (11 - i) * 3), 2, 3, body);   /* gabled roof */
        rect(sx + 40, gy - 36, 5, 14, body);
        rect(sx + 62, gy - 34, 14, 34, body); rect(sx + 64, gy - 40, 10, 6, body); rect(sx + 66, gy - 44, 6, 4, body);
        float fl = 0.75f + 0.25f * sinf(t * 11) * sinf(t * 4.3f);
        int la = (int)(vis * fl * 230);
        Uint32 wc = rgb(255, 176, 74);
        for (int j = -7; j <= 7; j++) {                             /* warm halo: additive, small */
            int y = gy - 12 + j;
            Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
            for (int x = -9; x <= 9; x++) {
                int a = (int)(la * 0.18f * (1 - (x * x + j * j * 2.0f) / 160.0f));
                if (a > 0) { int xx = sx + 20 + x, i = flip ? W - 1 - xx : xx; if ((unsigned)xx < W) mixpx(&p[i], wc, a); }
            }
        }
        rect(sx + 18, gy - 14, 5, 6, rgb((int)(SKY[0] + (255 - SKY[0]) * la / 256.0f), (int)(SKY[1] + (176 - SKY[1]) * la / 256.0f), (int)(SKY[2] + (74 - SKY[2]) * la / 256.0f)));
    } else {                                                        /* ruined shed: broken roof, leaning wall */
        rect(sx, gy - 14, 40, 14, body);
        for (int i = 0; i < 7; i++) rect(sx - 4 + i * 6, gy - 14 - (i < 3 ? i * 3 : (i == 3 ? 0 : (6 - i) * 3 + 2)), 5, 3 + (i == 3), body);
        rect(sx + 44, gy - 20, 2, 20, body); rect(sx + 52, gy - 9, 14, 2, body); rect(sx + 60, gy - 18, 2, 18, body);
    }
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
                    float tf = treef(u);
                    int chance = (int)(tf * 55 + (1 - tf) * 3.0f);                   /* a few dead trees stand over the corn too */
                    if ((h >> 16) % 100 >= (unsigned)chance) continue;
                    float dx = (side ? 1 : -1) * (6.4f + (h >> 24) * 0.03f + ((h >> 13) % 6 == 0 ? 1.4f : 0)) - camx;
                    if (fabsf(dx) > 0.8f * z + 1.5f) continue;
                    it[n++] = (Item){z, dx, tf < 0.5f ? 5 : 3, (int)(h >> 1)};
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
        else if (it[i].kind == 3 || it[i].kind == 5) { force_dead = it[i].kind == 5; trunk(it[i].z, it[i].x, (unsigned)it[i].id); force_dead = 0; }
        else if (it[i].kind == 4) {
            float z = it[i].z, s = F / z;
            sprite(&fence, it[i].id % 12, W / 2 + (int)(it[i].x * s), HOR + (int)(EYE * s), s, (int)(softfog(z) * 256), fogc, zq(z), 0);
        } else {
            float z = it[i].z, s = F / z;
            float sway = sinf(g.time * 2.3f + it[i].id % 63 * 0.1f) * 0.02f;
            sprite(&corn, it[i].id % 12, W / 2 + (int)((it[i].x + sway) * s), HOR + (int)(EYE * s), s * TALL,
                   (int)(fogf(z) * 256), fogc, zq(z), 0);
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

/* Puts a new zombie between zlo and zhi, at the candidate spot that is farthest from the others. */
static void place(Zombie *q, float zlo, float zhi) {
    float bx = 0, bz = zhi, best_d = -1;
    for (int t = 0; t < 8; t++) {
        float x = lane_x(40), z = rnd(zlo, zhi), m = 1e9f;
        for (int i = 0; i < ZN; i++) {
            const Zombie *o = &g.zed[i];
            if (o == q || o->hp <= 0) continue;
            float d = fabsf(o->x - x) + 0.6f * fabsf(o->z - z);
            if (d < m) m = d;
        }
        if (m > best_d) best_d = m, bx = x, bz = z;
    }
    int r = rand() % 100;
    memset(q, 0, sizeof *q);
    q->x = bx; q->z = bz; q->hp = 2;
    q->type = r < 50 ? 0 : r < 78 ? 1 : 2;                       /* walker, heavy, runner */
    q->v = q->type == 0 ? rnd(0.5f, 0.95f) : q->type == 1 ? rnd(0.3f, 0.55f) : rnd(1.6f, 2.4f);
    q->hunter = rand() % 100 < 40;
    q->aim = q->hunter ? rnd(-0.3f, 0.3f) : rnd(-1.6f, 1.6f);
    q->notice = rnd(8, 24);
    q->wob = rnd(0, 6.28f); q->phase = rnd(0, SPR_WALK); q->mir = rand() & 1;
}

static void reset(void) {
    memset(&g, 0, sizeof g);
    g.dist = first_dist; first_dist = 0;
    g.hearts = 3; g.mag = MAG; g.spare = 2 * MAG;
    g.boxz = 30; g.boxx = lane_x(0);
    for (int i = 0; i < ZN; i++) place(&g.zed[i], 12, FAR_Z);
}

static void respawn(Zombie *q) { place(q, FAR_Z - 10, FAR_Z); }

/* One step of a living zombie: uneven pace, weaving, late and imperfect steering toward the player.
   The animation advances by the distance walked (STRIDE must match tools/zombie_blender.py). */
static void walk(Zombie *q, float dt) {
    static const float STRIDE[SPR_TYPES] = {0.90f, 0.73f, 1.50f};
    float v = q->v * (1 + 0.6f * sinf(g.time * 1.9f + q->wob) * sinf(g.time * 0.7f + 2 * q->wob));
    if (q->flash > 0) v *= 0.2f;                                 /* staggers when hit */
    q->phase = fmodf(q->phase + v * dt / STRIDE[q->type] * SPR_WALK, SPR_WALK);
    q->z -= (SPEED + v) * dt;
    float vx = sinf(g.time * (1.1f + 0.15f * q->wob) + q->wob) * (q->type == 2 ? 0.25f : 0.45f);
    if (q->z < q->notice && q->z > 2.8f) {                       /* commits to its line when close: it can be dodged */
        float lat = (q->type == 2 ? 1.4f : q->type == 1 ? 0.5f : 0.8f) * (q->hunter ? 1.3f : 1);
        float d = (g.camx + q->aim - q->x) * 1.2f;
        vx += d > lat ? lat : d < -lat ? -lat : d;
    }
    q->x += vx * dt;
}

/* Bodies keep their distance: overlapping pairs shoulder each other apart and the rear one is held back. */
static void jostle(float dt) {
    for (int i = 0; i < ZN; i++)
        for (int j = i + 1; j < ZN; j++) {
            Zombie *a = &g.zed[i], *b = &g.zed[j];
            float dx = b->x - a->x, dz = b->z - a->z;
            if (a->hp <= 0 || b->hp <= 0 || fabsf(dx) >= 0.9f || fabsf(dz) >= 1.2f) continue;
            float push = (0.9f - fabsf(dx)) * 2.5f * dt * (dx < 0 ? -1 : 1);
            a->x -= push; b->x += push;
            (dz > 0 ? b : a)->z += 0.7f * dt;
        }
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
        walk(q, dt);
        if (stress && q->z < 3) { q->z = 12 + rnd(0, 3); q->x = lane_x(0); continue; }  /* stay close, never hit */
        if (q->z < 1.0f) {
            if (fabsf(q->x - g.camx) < 0.55f && g.hurt <= 0) {
                g.hurt = 1.5f;
                if (!GOD && --g.hearts == 0) {
                    g.over = 0.001f;
                    if ((int)g.dist > best) { best = (int)g.dist; if (!shot) save_best(); }
                }
            }
            respawn(q);
        }
    }
    jostle(dt);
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
    if (fx) far_details(camx);
    if (corn_ok && bw < 1) far_corn(camx, bw);
    if (bw > 0) far_forest(camx, bw);
    if (fx) ground_mist(camx);
    if (wall_ok && veg) walls(camx);
    world(camx);
    if (fx) vignette();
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
    snprintf(s, sizeof s, "FOG %d", fx);    text(s, 16, 72, 3);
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
    build_mist();
    build_vignette();
    wall_ok = spr_ok && load_walls();
    if (spr_ok) {
        for (int i = 0; i < SPR_TYPES; i++) tint_sheet(&spr[i], 180, 188, 220);
    }
    if (corn_ok) tint_sheet(&corn, 96, 106, 146);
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
            if (key == SDLK_e) fx = !fx;                           /* L1: atmosphere effects on/off */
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
