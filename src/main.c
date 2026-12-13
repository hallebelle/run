/* 0.21: denser forest (trunks on the path, undergrowth, outer rows), canopy, fog banks and drifting wisps. */
/* 0.20: HUD after the reference (distance, best, total ammo), no health or aim dot, one direct hit ends the run, god mode removed. */
/* 0.19: eight zombie looks (four women), table-driven speeds, personal size.
   0.17: graveyard (third scene, 500 m after the forest): ground, gravestones, entrance gate, giant bare trees, far chapel and stones, denser mist, moon disc in every scene.
   0.16: realistic horror scenery: night grade and moonlight, ground mist, contact shadows, vignette, new pine and dead-tree treeline, finer ground (64 texels/m), farmhouse and crows. */
/* 0.13: forest trees redrawn, far treeline parallax fixed, player cannot die (removed in 0.20).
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
#define KILL_X 0.40f     /* a zombie this close to the player's line ends the run */
#define BRUSH_X 0.55f    /* between KILL_X and this it only brushes past: shake and red border */

/* v own walking speed (m/s), aim: where it heads relative to the player, notice: distance at which it starts
   steering, wob: personal offset for weaving and stumbling, mir: drawn mirrored. */
typedef struct { float x, z, flash, fall, phase, v, aim, notice, wob, sz; int hp, type, mir, hunter; } Zombie;   /* sz: personal size factor */

/* Pre-rendered sprites (see tools/). Each has 4 mip levels; frames 0-15 walk, 16-19 fall. */
#define SPR_TYPES 8
/* The eight looks (assets/zombie0..7.zs). vlo..vhi: own walking speed in m/s, stride: metres per walk cycle (must match
   tools/zombie_blender.py, printed there as 'stride'), lat: how fast it steers toward the player, sway: sideways weave,
   weight: share of spawns in percent (adds up to 100; women are types 2, 5, 6 and 7 = 45%). */
typedef struct { float vlo, vhi, stride, lat, sway; int weight; } ZType;
static const ZType ZT[SPR_TYPES] = {
    {0.50f, 0.95f, 1.04f, 0.80f, 0.45f, 18},   /* 0 man in bloodied shirt */
    {0.30f, 0.55f, 0.83f, 0.50f, 0.45f, 11},   /* 1 man in dark suit and tie (slow) */
    {1.60f, 2.40f, 1.76f, 1.40f, 0.25f, 10},   /* 2 woman in blouse (runner) */
    {1.40f, 2.10f, 1.72f, 1.30f, 0.25f, 10},   /* 3 man in hoodie, hood up (runner) */
    {0.70f, 1.20f, 1.31f, 0.90f, 0.50f, 16},   /* 4 bald man in torn undershirt and jeans (lurching walker) */
    {0.30f, 0.60f, 0.67f, 0.50f, 0.45f, 11},   /* 5 woman in torn dress, barefoot (slow, drags a leg) */
    {0.60f, 1.10f, 1.16f, 0.80f, 0.45f, 14},   /* 6 woman in jacket and jeans, ponytail (walker) */
    {0.25f, 0.50f, 0.61f, 0.45f, 0.40f, 10},   /* 7 older woman in cardigan and skirt (slow) */
};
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
static Sprite stones;            /* assets/stones.zs, 16 gravestones and crosses */
static Sprite gate;              /* assets/gate.zs: frames 0-9 iron railing, 10-11 stone pillars */
static int corn_ok = 0, fence_ok = 0, stones_ok = 0, gate_ok = 0, veg = 2; /* X cycles: 2 everything, 1 walls and trunks, 0 none */

/* Pistol frames (assets/pistol.ps): 0 idle, 1 fire, 2 recoil, 3 slide returning, 4 reload mag out, 5 reload mag in, 6 empty (slide back). */
#define PIS_FRAMES 7
static struct { int w, h; Uint16 *px[PIS_FRAMES], *span[PIS_FRAMES]; } pis;
static int pis_ok = 0;
typedef struct {
    Zombie zed[ZN];
    float camx, dist, time, hurt, cool, reload, kick, boxx, boxz, over;
    int mag, spare, killer;
} Game;

static Game g;
static Sprite brush;             /* assets/brush.zs: 0-5 shrubs, 6-9 ferns, 10-11 fallen logs */
static int brush_ok = 0, force_slim = 0;
static float soft_k = 14.0f, bump = 0;
static long long split[3];      /* microseconds this second: ground and sky, sprites, pistol and HUD */
static unsigned char tex[64][64];
static Uint32 pal[H - HOR][16];
static SDL_Surface *buf;
static int flip = DEFAULT_FLIP, best = 0, stress = 0, fx = 1, paused = 0, debug = 0;   /* fx: mist, vignette, far details (L1 toggles, to measure their cost) */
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
static Ground gr[3];                    /* 0 field, 1 forest, 2 graveyard; the sky and fog come from the field file */
static int scene_ok = 0, forest_ok = 0, grave_ok = 0, nfog = 0;
static unsigned char *skyimg;
static unsigned char skyclr[HOR + 1][2][3];
static Uint32 skypal[HOR + 1][SKCOL];
static unsigned char rlu[H - HOR], rlv[H - HOR];
static float rz[H - HOR];
static unsigned char dth[64 * 64];      /* white noise for dithered scene blends */

static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

/* ---- Scenes by world distance ----
   The scenery changes every 500 m, in this order: field, forest, graveyard, then the field again (a scene whose file is
   missing is left out of the cycle). scene_weights(u) says how much of each scene world distance u is: 1 inside a scene, and
   a blend near a boundary. ea..eb is the ramp of the scene that is entered (metres from the boundary), la..lb the ramp of the
   one that is left, where a boundary with the field uses the field's side: the corn thins out before the boundary and the
   trunks thicken around it. Different things use different ramps: corn, trunks, ground texture, horizon treeline. */
enum { SC_FIELD, SC_FOREST, SC_GRAVE };
#define BLOCK 500.0f
static int sc_order[3] = {SC_FIELD, SC_FOREST, SC_GRAVE}, sc_n = 1;
static float ramp(float x, float a, float b) { x = (x - a) / (b - a); return x < 0 ? 0 : x > 1 ? 1 : x; }
static void scene_weights(float u, float ea, float eb, float la, float lb, float w[3]) {
    w[0] = 1; w[1] = w[2] = 0;
    if (sc_n < 2) return;
    int n = (int)(u / BLOCK + 0.5f);                   /* nearest boundary; u is never negative */
    if (n <= 0) return;                                /* the start is not a boundary */
    int a = sc_order[n % sc_n], b = sc_order[(n - 1) % sc_n];
    float d = u - n * BLOCK, wa, wb;
    if (b == SC_FIELD) { wa = ramp(d, ea, eb); wb = 1 - wa; }                  /* entering a scene from the field */
    else if (a == SC_FIELD) { wa = ramp(d, la, lb); wb = 1 - wa; }             /* going back to the field */
    else { wa = ramp(d, ea, eb); wb = 1 - ramp(d, la, lb); }                   /* forest to graveyard */
    w[0] = w[1] = w[2] = 0;
    w[a] = wa; w[b] = wb;
}
static float scenef(int sc, float u, float ea, float eb, float la, float lb) { float w[3]; scene_weights(u, ea, eb, la, lb, w); return w[sc]; }
#define FENCE_BACK 3.0f                                /* the fence and the gate stand 3 m before the boundary they guard */
static float cornf(float u)   { return scenef(SC_FIELD, u, -40, -12, 12, 40); }     /* corn walls and stalks */
static float treef(float u)   { return scenef(SC_FOREST, u, -30, 10, -10, 30); }    /* forest trunks */
static float gravef(float u)  { return scenef(SC_GRAVE, u, -2, 12, -10, 30); }      /* gravestones and giant trees: they begin at the gate */
static float gmistf(float u)  { return scenef(SC_GRAVE, u, -45, -3, -10, 30); }     /* dense mist: already thick at the gate */
static float bandf(float u)   { return scenef(SC_FOREST, u, -40, -10, 10, 40); }    /* treeline on the horizon (u is 60 m ahead) */
static float bandg(float u)   { return scenef(SC_GRAVE, u, -40, -10, 10, 40); }     /* graveyard horizon */
static float bandall(float u) { return 1 - scenef(SC_FIELD, u, -40, -10, 10, 40); } /* anything but the field */
/* The next boundary that enters scene `after` from scene `before`: world distance of its fence or gate, if one lies ahead of `from`. */
static int next_entry(float from, int after, int before, float *u) {
    int n0 = (int)floorf((from + FENCE_BACK) / BLOCK);
    if (n0 < 1) n0 = 1;
    for (int n = n0; n < n0 + 2 * sc_n + 2; n++)
        if (sc_order[n % sc_n] == after && sc_order[(n - 1) % sc_n] == before && n * BLOCK - FENCE_BACK > from) { *u = n * BLOCK - FENCE_BACK; return 1; }
    return 0;
}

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
    for (int k = 0; k < 3; k++) {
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

static float vnoise(float u, float v, int pu, int pv, unsigned seed);
static Uint32 moon[HOR + 1][W / 2];       /* light added around the moon, built at start */
#define MCX 405           /* moon centre on the screen, pixels */
#define MCY 28
#define MR 17             /* disc radius, pixels (0.17: a small moon, in every scene) */
#define MPW (MR + 3)      /* disc width in pixel pairs */
static unsigned char mda[2 * MR + 3][MPW];  /* disc coverage per pixel pair, 0-255 */
static Uint32 mdc[2 * MR + 3][MPW];         /* disc colour */
static void build_moon(void) {
    for (int y = 0; y <= HOR; y++)
        for (int x = 0; x < W / 2; x++) {
            float dx = x * 2 - MCX, dy = y - MCY, d2 = dx * dx * 0.6f + dy * dy;
            float a = 0.75f * expf(-d2 / 2500) + 0.25f * expf(-d2 / 14000);
            moon[y][x] = (Uint32)(105 * a) << 16 | (Uint32)(110 * a) << 8 | (Uint32)(125 * a);
        }
    for (int j = 0; j < 2 * MR + 3; j++)
        for (int k = 0; k < MPW; k++) {
            float dx = (MCX / 2 - MPW / 2 + k) * 2 + 1 - MCX, dy = j - (MR + 1), d = sqrtf(dx * dx + dy * dy);
            float cov = ramp(MR + 0.8f - d, 0, 1.6f);
            float mare = vnoise(dx * 0.22f + 40, dy * 0.22f + 40, 64, 64, 811) * 0.6f + vnoise(dx * 0.6f + 40, dy * 0.6f + 40, 64, 64, 823) * 0.4f;
            float lum = 0.80f + 0.20f * (1 - ramp(mare, 0.35f, 0.7f) * 0.9f) - 0.12f * ramp(d, MR * 0.6f, MR);   /* grey patches, darker rim */
            mda[j][k] = (unsigned char)(cov * 255);
            mdc[j][k] = rgb((int)(214 * lum), (int)(222 * lum), (int)(238 * lum));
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
        int j = y - (MCY - MR - 1);
        if (j >= 0 && j < 2 * MR + 3) {                          /* the moon disc: clouds dim it, the glow is under it */
            for (int k = 0; k < MPW; k++) {
                int a = mda[j][k];
                if (!a) continue;
                int x = MCX / 2 - MPW / 2 + k, v = s[(base + x) & (SKW - 1)];
                a = a * (256 - v * 3) >> 8;
                int ii = flip ? W - 2 - 2 * x : 2 * x;
                Uint32 dc = mdc[j][k];
                for (int q = 0; q < 2; q++) {
                    Uint32 pp = p[ii + q];
                    p[ii + q] = ((((pp & 0xFF00FF) * (256 - a) + (dc & 0xFF00FF) * a) >> 8) & 0xFF00FF) | ((((pp & 0xFF00) * (256 - a) + (dc & 0xFF00) * a) >> 8) & 0xFF00);
                }
            }
        }
    }
}

/* The three grounds share the same row tables, so a row in the blend zone picks per pixel pair from either of two of them
   (dithered, under fog). Rows entirely in one scene cost the same as before. */
static void ground_scene(float camx) {
    rect(0, HOR + 1, W, nfog, rgb(SKY[0], SKY[1], SKY[2]));
    /* Whole view inside one scene (no boundary within the ground's reach, plus the 5 m blend): skip the per-row weights. */
    int nbd = (int)floorf((g.dist + FAR_Z + 6.0f) / BLOCK), one = -1;
    if (sc_n < 2) one = SC_FIELD;
    else if (nbd * BLOCK < g.dist - 3.0f) one = sc_order[nbd % sc_n];
    float w[3];
    for (int r = nfog + 1; r < H - HOR; r++) {
        int y = HOR + r, lu = rlu[r], lv = rlv[r];
        float z = rz[r], tpu = (float)(TPM >> lu), tpv = TPM / (float)(1 << lv);
        float step = z / F * 2 * tpu;                         /* texels per pixel pair across the row */
        int du = (int)(step * 65536), mask = (GW >> lu) - 1;
        unsigned u = (unsigned)(int)((camx * tpu - 160 * step) * 65536);
        int v = (int)((g.dist + z) * tpv) & ((GH >> lv) - 1);
        int off = v * (GW >> lu);
        if (one >= 0) { w[0] = w[1] = w[2] = 0; w[one] = 1; } else scene_weights(g.dist + z, -5, 5, -5, 5, w);
        int ip = 0, iq = -1;                                  /* main ground and, in a blend zone, the other one */
        for (int k = 1; k < 3; k++) if (w[k] > w[ip]) ip = k;
        for (int k = 0; k < 3; k++) if (k != ip && w[k] > 0 && (iq < 0 || w[k] > w[iq])) iq = k;
        const Ground *ga = &gr[ip], *gb = &gr[iq < 0 ? ip : iq];
        const unsigned char *row = ga->tex[lv][lu] + off, *rowb = gb->tex[lv][lu] + off;
        const Uint32 *c = ga->pal[r], *cb = gb->pal[r];
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        int i = flip ? W - 2 : 0, d = flip ? -2 : 2;
        if (iq < 0 || w[ip] >= 1) {
            for (int x = 0; x < W / 2; x++, u += du, i += d) p[i] = p[i + 1] = c[row[(u >> 16) & mask]];
        } else {
            int thr = (int)(w[iq] * 256);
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
        shadow(cx, foot, s, 0.48f, q->z);
        if (q->flash <= 0 && q->z > 2) { spr_mist = (int)(0.6f * s); spr_fy = foot; }     /* feet stand in ground fog */
        float ss = s * q->sz;                                  /* personal size: the feet stay on the ground line */
        sprite(sp, fr, cx, foot, ss, fa, fogc, zq(q->z), q->mir);
        spr_mist = 0;
        if (q->hp > 0 && q->z > 3 && q->z < 28) {             /* pale eyes that carry through the fog */
            float m = sp->ch * ss / sp->h[0];                 /* screen pixels per sprite pixel */
            int size = q->z < 9 ? 3 : 2, lum = 225 - (int)(q->z * 4);
            Uint32 c = rgb(lum, lum + 15, lum - 20);
            for (int e = 0; e < 2; e++) {
                int px = sp->eye[fr][e * 2], py = sp->eye[fr][e * 2 + 1];
                if (q->mir) px = sp->w[0] - px;
                int x = cx + (int)((px - sp->w[0] / 2) * m) - size / 2;
                int y = foot + (int)(sp->foot * ss) - (int)((sp->h[0] - py) * m) - 1;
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
#define SCELL 2.4f       /* gravestones: cell length along the path, slots per cell, and how far they are drawn */
#define SSLOT 12
#define SFAR 42.0f
#define GCELL 38.0f      /* giant bare trees: one candidate per cell */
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
static void far_forest(float camx, float bwf, float bwg) {
    for (int l = 0; l < NPL; l++) {
        int base = (int)(camx * plpar[l]) & (FBW - 1), w = plw[l], hgt = plh[l];
        for (int i = 0; i < pln[l]; i++) {
            const PTree *t = &ptree[l][i];
            float bw = t->type >= 6 ? (bwf > bwg * 0.8f ? bwf : bwg * 0.8f) : bwf;      /* pines only in the forest, bare trees in both */
            if (hashu(l * 77 + i * 13 + 3) % 100 >= (unsigned)(bw * 100)) continue;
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

/* Graveyard horizon: two rows of small stones and crosses in the mist, and a chapel with a tower far behind them.
   Pure silhouettes in the layer colours of the treeline, so they cost a few hundred pixels. */
#define NFG 56
static void far_graves(float camx, float bw) {
    for (int l = 0; l < 2; l++) {
        int par = l ? 6 : 3, ln = NFG;
        int base = (int)(camx * par) & (FBW - 1);
        for (int i = 0; i < ln; i++) {
            unsigned h = hashu((unsigned)(l * 500 + i * 29 + 17));
            if ((int)(h % 100) >= (int)(bw * 100)) continue;
            int type = (int)((h >> 8) % 5), hgt = (l ? 11 : 6) + (int)((h >> 12) % (l ? 9 : 5)), wd = (l ? 3 : 2) + (int)((h >> 16) % 2);
            int xp = ((i * FBW / ln + (int)((h >> 4) & 7)) - base) & (FBW - 1);
            int bot = HOR + (l ? 12 : 5) + (int)((h >> 20) % 5) - 2;
            for (int rep = 0; rep < 2; rep++) {
                int x0 = xp - rep * FBW - wd / 2;
                if (x0 >= W / 2 || x0 + wd + 2 <= 0) continue;
                for (int j = 0; j < hgt; j++) {
                    int y = bot - hgt + j;
                    if (y < 0 || y >= H) continue;
                    float f = (float)j / hgt;
                    int a = 0, b = wd;                                  /* columns (pixel pairs) covered in this row */
                    if (type == 0 && f < 0.2f) { a = 1; b = wd - 1; }                         /* rounded top */
                    else if (type == 1) { if (f < 0.4f) { a = wd / 2; b = wd / 2 + 1; if (f > 0.15f && f < 0.3f) { a = 0; b = wd; } } else { a = wd / 2; b = wd / 2 + 1; } }  /* cross */
                    else if (type == 2 && f < 0.12f) { a = 1; b = wd; }                       /* chipped corner */
                    else if (type == 3 && f < 0.3f) { a = wd / 2 - (int)(f * 4); b = wd / 2 + 1 + (int)(f * 4); if (a < 0) a = 0; if (b > wd) b = wd; }
                    if (a >= b) continue;
                    Uint32 c = frow[l + 1][y];
                    Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
                    for (int x = a; x < b; x++) {
                        int col = x0 + x;
                        if (col < 0 || col >= W / 2) continue;
                        int i2 = flip ? W - 2 - col * 2 : col * 2;
                        p[i2] = p[i2 + 1] = c;
                    }
                }
            }
        }
    }
    /* the chapel: nave with a steep roof, a square tower with a spire and a cross, a pale cold window */
    int sx = 300 - (int)(camx * 5), gy = HOR - 10;
    int fa = (int)((1 - bw) * 90);
    Uint32 body = rgb(SKY[0] + (int)((13 - SKY[0]) * bw * 0.9f), SKY[1] + (int)((14 - SKY[1]) * bw * 0.9f), SKY[2] + (int)((24 - SKY[2]) * bw * 0.9f));
    (void)fa;
    rect(sx, gy - 18, 44, 18, body);
    for (int i = 0; i < 11; i++) rect(sx - 4 + i * 4, gy - 18 - (i < 5 ? i * 3 : (10 - i) * 3), 4, 3, body);     /* steep gable roof */
    rect(sx + 44, gy - 44, 14, 44, body);                                                                        /* tower */
    for (int i = 0; i < 7; i++) rect(sx + 44 + i, gy - 44 - (i < 4 ? i * 3 : (6 - i) * 3), 1, 3 + i % 2, body);
    rect(sx + 49, gy - 74, 3, 30, body);                                                                         /* spire */
    rect(sx + 50, gy - 82, 1, 8, body); rect(sx + 47, gy - 79, 7, 1, body);                                       /* cross */
    int la = (int)(bw * 150);
    Uint32 wc = rgb(150, 190, 210);
    for (int j = -5; j <= 5; j++) {                                                                              /* faint cold glow behind the tall window */
        int y = gy - 10 + j;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        for (int x = -6; x <= 6; x++) {
            int a = (int)(la * 0.14f * (1 - (x * x + j * j * 2.0f) / 80.0f));
            if (a > 0) { int xx = sx + 20 + x, i = flip ? W - 1 - xx : xx; if ((unsigned)xx < W) { Uint32 *q = &p[i]; Uint32 pp = *q, inv = 256 - a; *q = ((((pp & 0xFF00FF) * inv + (wc & 0xFF00FF) * a) >> 8) & 0xFF00FF) | ((((pp & 0xFF00) * inv + (wc & 0xFF00) * a) >> 8) & 0xFF00); } }
        }
    }
}

static float softfog(float z) { return z < 1.5f ? 0 : 1 - expf((1.5f - z) / soft_k); }   /* softer than the rest, so the forest shows from far */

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
static int force_giant = 0;                                         /* huge bare landmark tree of the graveyard */
static int force_dead = 0;                                          /* set by world() for the dead trees that stand in the field */
static void trunk(float z, float dx, unsigned h) {
    float s = F / z;
    int dead = force_dead || hashu(h + 99) % 6 == 0, bv = (int)(hashu(h + 7) % 3);
    float tk = dead ? 0.5f : 0.32f;
    int big = (h >> 12) % 6 == 0;
    float r = (0.20f + (h & 15) * 0.016f) * (big ? 1.9f : 1.0f);
    float TT = 15.0f + (h >> 4) % 8 + (big ? 3 : 0);
    if (dead) { big = 0; r *= 0.8f; TT *= 0.85f; }
    if (force_slim) { big = 0; r *= 0.75f; }
    if (force_giant) { dead = 1; big = 1; r = 0.62f + (h & 15) * 0.024f; TT = 15.0f + (h >> 4) % 5; tk = 0.42f; }   /* about 1.2-2 m thick, limbs 2-3x longer */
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

/* Trunks on the running path, one candidate per PCELL, only where the forest is complete. Same answer for drawing,
   the player and the zombies. u: world distance, x: metres from the centre line. */
#define PCELL 5.0f
static float treef(float u);
static int path_tree(int c, float *u, float *x, unsigned *hh) {
    unsigned h = hashu((unsigned)c * 2657 + 4242);
    float tu = (c + 0.15f + (h >> 8) % 70 * 0.01f) * PCELL;
    if ((h >> 16) % 100 >= 65 || treef(tu) < 0.99f) return 0;
    *u = tu; *x = ((h >> 3) % 841) * 0.01f - 4.2f; *hh = h >> 1;
    return 1;
}

/* Loose stalks, trunks, fence panels, zombies and the ammo box share one far-to-near list. */
#define STEP 0.9f        /* stalk spacing along a wall */
#define CFAR 10.0f
#define TALL 1.45f       /* stalk sprites are enlarged to stand as high as the walls */
typedef struct { float z, x; int kind, id; } Item;   /* kind 0 stalk, 1 zombie, 2 ammo box, 3 trunk, 4 fence panel, 5 dead tree, 6 gravestone, 7 giant bare tree, 8 gate part */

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
static void ground_mist(float camx, float md) {                      /* md: 0-1, how much denser and brighter than usual (graveyard) */
    if (!scene_ok) return;
    Uint32 mc = rgb(SKY[0] + 18 + (int)(16 * md), SKY[1] + 20 + (int)(18 * md), SKY[2] + 26 + (int)(22 * md));
    float t = g.time;
    /* ribbon over the horizon */
    for (int y = HOR - 34; y <= HOR + nfog + 10 && y < H; y++) {
        float prof = y < HOR ? ramp((float)y, HOR - 34.0f, (float)HOR) : 1 - ramp((float)y, (float)HOR + nfog, (float)HOR + nfog + 10);
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        for (int x = 0; x < W; x += 8) {
            int n = mist_at(x * 0.045f + camx * 0.2f + t * 0.9f, y * 0.11f + 7.0f);
            int a0 = (int)(prof * prof * (40 + n * 0.30f + 70 * md)), a;
            if (a0 < 3) continue;
            for (int k = 0; k < 8; k++) { a = a0; int xx = x + k, i = flip ? W - 1 - xx : xx; mixpx(&p[i], mc, a); }
        }
    }
    /* patches on the ground ahead, from 4 m out to the fog */
    int rmax = (int)(EYE * F / 4.0f);
    for (int r = nfog + 2; r < rmax && r < H - HOR; r++) {
        float z = rz[r], k = z / F, amax = (150 + 70 * md) * ramp(z, 4, 11) * (1 - (0.5f - 0.2f * md) * ramp(z, 22, 45));
        int y = HOR + r;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        float wx = camx - 320 * k + t * 0.25f, wz = g.dist + z + t * 0.35f;
        int prev = 0;
        for (int x = 0; x <= W; x += 8) {
            int n = mist_at(wx + x * k, wz) - (104 - (int)(46 * md));   /* patches where the noise is high; lower threshold in the graveyard */
            int cur = n <= 0 ? 0 : (int)(n * amax / 90.0f);
            if (cur > 150 + (int)(60 * md)) cur = 150 + (int)(60 * md);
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
    float cyc = BLOCK * (sc_n < 2 ? 2 : sc_n);
    int seg = (int)floorf(g.dist / cyc), off = (int)(g.dist - seg * cyc);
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

/* A band of fog standing across the view at depth z: everything farther is behind it. */
#define BANK 8.0f
static void fog_bank(float z, float camx, float thick) {
    float s = F / z, str = 175 * thick * ramp(z, 4, 9) * (1 - ramp(z, 22, 30));
    if (str < 4 || !scene_ok) return;
    int top = HOR + (int)((EYE - 2.6f) * s), foot = HOR + (int)(EYE * s), end = foot + (int)(0.15f * s);
    Uint32 mc = rgb(SKY[0] + 16, SKY[1] + 18, SKY[2] + 24);
    float seed = floorf((g.dist + z) / BANK + 0.5f) * 17.0f;
    for (int y = top < 0 ? 0 : top; y < end && y < H - 1; y += 2) {
        float p = y < foot ? (float)(y - top) / (foot - top) : (float)(end - y) / (end - foot + 1);
        Uint32 *a0 = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        Uint32 *a1 = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 2 - y : y + 1 < H ? y + 1 : y) * buf->pitch);
        float wy = (y - HOR) / s, wx = camx + g.time * 0.35f - 320 / s;
        int prev = 0;
        for (int x = 0; x <= W; x += 16) {
            int nv = mist_at((wx + x / s) * 1.6f + seed, wy * 4 + seed) - 50;
            int cur = nv <= 0 ? 0 : (int)(p * str * nv / 110.0f);
            if (cur > 150) cur = 150;
            if (x && (cur | prev))
                for (int q = 0; q < 16; q += 2) {
                    int a = prev + (cur - prev) * q / 16, i = flip ? W - 2 - (x - 16 + q) : x - 16 + q;
                    if (a < 3) continue;
                    mixpx(&a0[i], mc, a); mixpx(&a0[i + 1], mc, a); mixpx(&a1[i], mc, a); mixpx(&a1[i + 1], mc, a);
                }
            prev = cur;
        }
    }
}

/* Thin fog drifting just in front of the camera. */
static void wisps(float camx) {
    if (!scene_ok) return;
    Uint32 mc = rgb(SKY[0] + 26, SKY[1] + 28, SKY[2] + 34);
    float thick = 1 - 0.5f * cornf(g.dist);
    for (int y = 150; y < 440; y += 2) {
        float p = ramp(y, 150, 240) * (1 - ramp(y, 320, 440)) * thick;
        Uint32 *a0 = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        Uint32 *a1 = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 2 - y : y + 1) * buf->pitch);
        int prev = 0;
        for (int x = 0; x <= W; x += 16) {
            int nv = mist_at(x * 0.022f + camx * 0.9f + g.time * 2.2f, y * 0.07f + g.dist * 0.45f) - 108;
            int cur = nv <= 0 ? 0 : (int)(p * nv * 0.8f);
            if (cur > 70) cur = 70;
            if (x && (cur | prev))
                for (int q = 0; q < 16; q += 2) {
                    int a = prev + (cur - prev) * q / 16, i = flip ? W - 2 - (x - 16 + q) : x - 16 + q;
                    if (a < 3) continue;
                    mixpx(&a0[i], mc, a); mixpx(&a0[i + 1], mc, a); mixpx(&a1[i], mc, a); mixpx(&a1[i + 1], mc, a);
                }
            prev = cur;
        }
    }
}

/* Canopy: a ceiling of boughs CANH m up, seen in perspective. The holes let the sky and moon through. */
#define CANH 6.0f
static unsigned char canopy[2][256 * 256];        /* coverage, 16 texels per metre; [1] is blurred for the distance */
static void cdot(int x, int y) { canopy[0][(y & 255) * 256 + (x & 255)] = 255; }
static void build_canopy(void) {
    for (int b = 0; b < 150; b++) {
        unsigned h = hashu(b * 71 + 3);
        float x = h & 255, y = (h >> 8) & 255, a = ((h >> 16) % 628) * 0.01f;
        int len = 20 + (h >> 24) % 45;
        for (int t = 0; t < len; t++) {
            x += cosf(a); y += sinf(a); a += ((int)(hashu(b * 997 + t) % 100) - 50) * 0.004f;
            cdot((int)x, (int)y); cdot((int)x + 1, (int)y);
            int nl = (len - t) / 4 + 2;                           /* needles on both sides, shorter toward the tip */
            if (t % 2 == 0)
                for (int sd = -1; sd <= 1; sd += 2)
                    for (int k = 1; k < nl; k++) cdot((int)(x + cosf(a + sd * 1.1f) * k), (int)(y + sinf(a + sd * 1.1f) * k));
        }
    }
    for (int y = 0; y < 256; y++)
        for (int x = 0; x < 256; x++) {
            int sum = 0;
            for (int j = -2; j <= 2; j++) for (int i = -2; i <= 2; i++) sum += canopy[0][((y + j) & 255) * 256 + ((x + i) & 255)];
            canopy[1][y * 256 + x] = sum / 25;
        }
}
static void draw_canopy(float camx) {
    for (int y = 0; y < HOR - 24; y++) {
        float z = (CANH - EYE) * F / (HOR - y), w = treef(g.dist + z);
        int k = (int)(w * 245 * (1 - 0.75f * ramp(z, 9, 36)));
        if (k < 6) continue;
        const unsigned char *row = canopy[z > 14] + (((int)((g.dist + z) * 16)) & 255) * 256;
        float step = z / F * 2 * 16;
        unsigned u = (unsigned)(int)((camx * 16 - 160 * step + 4096) * 65536);
        int du = (int)(step * 65536);
        Uint32 dk = rgb(9, 11, 17);
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        for (int x = 0; x < W / 2; x++, u += du) {
            int a = row[(u >> 16) & 255] * k >> 8, i = flip ? W - 2 - 2 * x : 2 * x;
            if (a) { mixpx(&p[i], dk, a); mixpx(&p[i + 1], dk, a); }
        }
    }
}

static void world(float camx) {
    static Item it[480];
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
    if (veg && sc_n > 1) {
        int c0 = (int)floorf(g.dist / TCELL), c1 = (int)floorf((g.dist + TFAR) / TCELL);
        for (int c = c0; c <= c1; c++)
            for (int side = 0; side < 2; side++)
                for (int j = 0; j < 2; j++) {
                    unsigned h = hashu((unsigned)c * 977 + side * 131 + j * 7919 + 12345);
                    float u = (c + (h >> 8) % 100 * 0.01f) * TCELL, z = u - g.dist;
                    if (z < 0.8f || z > TFAR || n >= 240) continue;
                    float tf = treef(u), gf = gravef(u), rest = 1 - tf - gf;
                    if (rest < 0) rest = 0;
                    int chance = (int)(tf * 55 + gf * 7 + rest * 3.0f);              /* a few dead trees stand over the corn and the graves too */
                    if ((h >> 16) % 100 >= (unsigned)chance) continue;
                    float dx = (side ? 1 : -1) * (6.4f + (h >> 24) * 0.03f + ((h >> 13) % 6 == 0 ? 1.4f : 0)) - camx;
                    if (fabsf(dx) > 0.8f * z + 1.5f) continue;
                    it[n++] = (Item){z, dx, tf < 0.5f ? 5 : 3, (int)(h >> 1)};
                }
        for (int c = (int)floorf(g.dist / PCELL); c <= (int)floorf((g.dist + TFAR) / PCELL); c++) {
            float u, x; unsigned h;
            if (path_tree(c, &u, &x, &h) && u - g.dist > 0.4f && u - g.dist <= TFAR && n < 440)
                it[n++] = (Item){u - g.dist, x - camx, 9, (int)h};
        }
        for (int c = (int)floorf(g.dist / TCELL); c <= (int)floorf((g.dist + TFAR) / TCELL); c++) {
            for (int j = 0; j < 4; j++) {                     /* two more rows of trunks behind the first, each side */
                unsigned h = hashu((unsigned)c * 1531 + j * 389 + 99);
                float u = (c + (h >> 8) % 100 * 0.01f) * TCELL, z = u - g.dist;
                if (z < 3 || z > TFAR || n >= 440 || (h >> 16) % 100 >= (unsigned)(treef(u) * 60)) continue;
                float dx = (j & 1 ? 1 : -1) * (9.0f + (h >> 24) * 0.035f) - camx;
                if (fabsf(dx) <= 0.8f * z + 1.5f) it[n++] = (Item){z, dx, 3, (int)(h >> 1)};
            }
            for (int j = 0; brush_ok && j < 7; j++) {         /* undergrowth: low ferns and shrubs, logs only off the path */
                unsigned h = hashu((unsigned)c * 3571 + j * 977 + 7);
                float u = (c + (h >> 8) % 100 * 0.01f) * TCELL, z = u - g.dist;
                if (z < 1.0f || z > 30 || n >= 470 || (h >> 16) % 100 >= (unsigned)(treef(u) * 75)) continue;
                float wx = ((h >> 4) % 1801) * 0.01f - 9.0f;
                int fr = (h >> 20) % 10;
                if (fabsf(wx) > 5.6f && (h >> 27) % 4 == 0) fr = 10 + (h >> 29) % 2;
                if (fabsf(wx - camx) <= 0.85f * z + 1.2f) it[n++] = (Item){z, wx - camx, 10, fr | (int)((h >> 2) & 0x100)};
            }
        }
        if (fence_ok) {                                       /* a short, broken fence with a gate, 3 m before each forest */
            float fu;
            if (next_entry(g.dist + 0.6f, SC_FOREST, SC_FIELD, &fu)) {
                float z = fu - g.dist;
                int k = (int)(fu / BLOCK);
                if (z < FFAR)
                    for (int i = -7; i <= 7; i++) {
                        unsigned h = hashu((unsigned)(k * 53 + i + 900));
                        float dx = i * 1.6f - camx;
                        if ((i >= -1 && i <= 1) || h % 100 < 12 || fabsf(dx) > 0.8f * z + 1.5f || n >= 250) continue;   /* i -1..1: the gate */
                        it[n++] = (Item){z, dx, 4, (int)(h >> 8)};
                    }
            }
        }
        if (gate_ok) {                                        /* the cemetery entrance: iron railing, two stone pillars, 3 m before the graveyard */
            float gu;
            if (next_entry(g.dist + 0.6f, SC_GRAVE, SC_FOREST, &gu) || next_entry(g.dist + 0.6f, SC_GRAVE, SC_FIELD, &gu)) {
                float z = gu - g.dist;
                int k = (int)(gu / BLOCK);
                if (z < FFAR) {
                    for (int i = -7; i <= 7; i++) {
                        unsigned h = hashu((unsigned)(k * 59 + i + 700));
                        float dx = i * 1.6f - camx;
                        if ((i >= -1 && i <= 1) || h % 100 < 8 || fabsf(dx) > 0.8f * z + 1.5f || n >= 250) continue;
                        it[n++] = (Item){z, dx, 8, (int)(h >> 8) % 10};
                    }
                    for (int sd = -1; sd <= 1; sd += 2) {
                        float dx = sd * 2.4f - camx;
                        if (fabsf(dx) <= 0.8f * z + 1.5f && n < 252) it[n++] = (Item){z, dx, 8, sd < 0 ? 10 : 11};
                    }
                }
            }
        }
        if (stones_ok) {                                      /* gravestones, scattered at random, not in strict rows */
            int s0 = (int)floorf(g.dist / SCELL), s1 = (int)floorf((g.dist + SFAR) / SCELL);
            for (int c = s0; c <= s1; c++) {
                float gf0 = gravef((c + 0.5f) * SCELL);
                if (gf0 <= 0.01f) continue;
                for (int j = 0; j < SSLOT; j++) {
                    unsigned h = hashu((unsigned)c * 1237 + (unsigned)j * 7919 + 777);
                    if ((h >> 8) % 100 >= (unsigned)(gf0 * 74)) continue;      /* thins out toward the scene edges */
                    float u = (c + ((h >> 16) % 100) * 0.01f) * SCELL, z = u - g.dist;
                    if (z < 1.2f || z > SFAR || n >= 300) continue;
                    float wx = ((h >> 3) & 1 ? 1 : -1) * (2.3f + ((h >> 12) & 1023) * (8.7f / 1023.0f));
                    float dx = wx - camx;
                    if (fabsf(dx) > 0.85f * z + 1.5f) continue;
                    it[n++] = (Item){z, dx, 6, (int)(h >> 20)};
                }
            }
            int q0 = (int)floorf(g.dist / GCELL), q1 = (int)floorf((g.dist + TFAR) / GCELL);
            for (int c = q0; c <= q1; c++) {                  /* now and then a huge bare tree beside the path: the landmark of the scene */
                unsigned h = hashu((unsigned)c * 4099 + 31337);
                float u = (c + ((h >> 16) % 100) * 0.01f) * GCELL, z = u - g.dist;
                if ((h >> 8) % 100 >= (unsigned)(gravef(u) * 85) || z < 1.5f || z > TFAR || n >= 300) continue;
                float dx = ((h >> 3) & 1 ? 1 : -1) * (8.0f + ((h >> 24) % 40) * 0.1f) - camx;
                if (fabsf(dx) > 0.8f * z + 6.0f) continue;
                it[n++] = (Item){z, dx, 7, (int)(h >> 1)};
            }
        }
    }
    qsort(it, n, sizeof *it, item_cmp);
    Uint32 fogc = rgb(SKY[0], SKY[1], SKY[2]);
    float thick = 1 - 0.4f * cornf(g.dist + 10);
    float bz = BANK * (floorf((g.dist + 30) / BANK)) - g.dist;       /* farthest bank; they are fixed in the world */
    for (int i = 0; i < n; i++) {
        for (; fx && bz > 4 && bz >= it[i].z; bz -= BANK) fog_bank(bz, camx, thick);
        if (it[i].kind == 1) zombie(&g.zed[it[i].id], camx);
        else if (it[i].kind == 2) ammobox(camx);
        else if (it[i].kind == 3 || it[i].kind == 5) { force_dead = it[i].kind == 5; trunk(it[i].z, it[i].x, (unsigned)it[i].id); force_dead = 0; }
        else if (it[i].kind == 9) { force_slim = 1; trunk(it[i].z, it[i].x, (unsigned)it[i].id); force_slim = 0; }
        else if (it[i].kind == 10) {
            float z = it[i].z, s = F / z;
            int fr = it[i].id & 255, foot = HOR + (int)(EYE * s);
            spr_mist = (int)(0.18f * s); spr_fy = foot;
            sprite(&brush, fr, W / 2 + (int)(it[i].x * s), foot, s * (fr < 10 ? 1.0f : 1.4f), (int)(softfog(z) * 256), fogc, zq(z), it[i].id >> 8);
            spr_mist = 0;
        }
        else if (it[i].kind == 7) { force_dead = force_giant = 1; trunk(it[i].z, it[i].x, (unsigned)it[i].id); force_dead = force_giant = 0; }
        else if (it[i].kind == 6) {
            float z = it[i].z, s = F / z;
            int foot = HOR + (int)(EYE * s);
            spr_mist = (int)(0.45f * s); spr_fy = foot;                                   /* feet stand in the ground fog */
            sprite(&stones, it[i].id % 16, W / 2 + (int)(it[i].x * s), foot, s * (0.85f + (it[i].id >> 4) % 5 * 0.1f), (int)(softfog(z) * 256), fogc, zq(z), (it[i].id >> 8) & 1);
            spr_mist = 0;
        }
        else if (it[i].kind == 8) {
            float z = it[i].z, s = F / z;
            sprite(&gate, it[i].id, W / 2 + (int)(it[i].x * s), HOR + (int)(EYE * s), s, (int)(softfog(z) * 256), fogc, zq(z), 0);
        }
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

/* ---- HUD: thin condensed letters, drawn as anti-aliased strokes into masks at start. ----
   Each glyph is a list of strokes on a grid 4 wide and 8 high; each pair of digits is one point (x, y). */
static const struct { char c; const char *s; } GLYPH[] = {
    {'0',"103041473818070110"}, {'1',"122028"}, {'2',"01103041430848"}, {'3',"01103041433414 344547381807"},
    {'4',"300646 3038"}, {'5',"400003334447381807"}, {'6',"30100107183847453404"}, {'7',"004018"},
    {'8',"103041433414030110 1405071838474534"}, {'9',"441403011030414738" "18"}, {'A',"0802204248 0545"},
    {'B',"00083847453404 0030414334"}, {'D',"00204246280800"}, {'E',"40000848 0434"}, {'G',"41301001071838474424"},
    {'I',"0008"}, {'M',"0800244048"}, {'N',"08004840"}, {'O',"103041473818070110"}, {'P',"08003041433404"},
    {'R',"08003041433404 2448"}, {'S',"413010010314344547381807"}, {'T',"0040 2028"}, {'U',"000718384740"},
    {'V',"002840"}, {'m',"0308 04132428 24334448"}, {',',"1709"},
};
#define NGL ((int)(sizeof GLYPH / sizeof *GLYPH))
enum { F_TITLE, F_BIG, F_MID, F_SMALL, NFONT };
static const struct { int h; float th; } FONT[NFONT] = { {72, 6.0f}, {38, 4.0f}, {24, 2.8f}, {18, 2.2f} };
#define GPAD 4
static struct { int w, h, adv; unsigned char *a; } gm[NFONT][NGL];

static float seg_dist(float px, float py, float ax, float ay, float bx, float by) {
    float dx = bx - ax, dy = by - ay, l = dx * dx + dy * dy, t = l > 0 ? ((px - ax) * dx + (py - ay) * dy) / l : 0;
    t = t < 0 ? 0 : t > 1 ? 1 : t;
    return hypotf(px - ax - t * dx, py - ay - t * dy);
}

static void build_font(void) {
    for (int f = 0; f < NFONT; f++)
        for (int n = 0; n < NGL; n++) {
            float u = FONT[f].h / 8.0f, th = FONT[f].th, seg[40][4], px = 0, py = 0;
            int ns = 0, have = 0, mx = 0;
            for (const char *p = GLYPH[n].s; *p; ) {
                if (*p == ' ') { have = 0; p++; continue; }
                int x = *p++ - '0';
                while (*p == ' ') p++;
                int y = *p++ - '0';
                if (x > mx) mx = x;
                if (have) { seg[ns][0] = px; seg[ns][1] = py; seg[ns][2] = x * u; seg[ns][3] = y * u; ns++; }
                px = x * u; py = y * u; have = 1;
            }
            int w = (int)(mx * u) + 2 * GPAD, h = FONT[f].h + (int)u + 2 * GPAD;
            unsigned char *a = calloc(w, h);
            if (!a) exit(1);
            for (int y = 0; y < h; y++)
                for (int x = 0; x < w; x++) {
                    float d = 1e9f;
                    for (int i = 0; i < ns; i++) {
                        float v = seg_dist(x - GPAD + 0.5f, y - GPAD + 0.5f, seg[i][0], seg[i][1], seg[i][2], seg[i][3]);
                        if (v < d) d = v;
                    }
                    float c = th / 2 + 0.5f - d;
                    a[y * w + x] = c <= 0 ? 0 : c >= 1 ? 255 : (unsigned char)(c * 255);
                }
            gm[f][n].w = w; gm[f][n].h = h; gm[f][n].a = a;
            gm[f][n].adv = (int)(mx * u + th + u * 1.1f);
        }
}

static void blend(int x, int y, int r, int gr, int b, int a) {
    if ((unsigned)x >= W || (unsigned)y >= H || !a) return;
    Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch) + (flip ? W - 1 - x : x);
    int pr = (*p >> 16) & 255, pg = (*p >> 8) & 255, pb = *p & 255;
    *p = rgb(pr + (r - pr) * a / 255, pg + (gr - pg) * a / 255, pb + (b - pb) * a / 255);
}

/* Draws the string with its top left at x, y and returns its width; lum < 0 only measures. */
static int label(const char *t, int x, int y, int f, int lum) {
    int x0 = x;
    for (; *t; t++) {
        if (*t == ' ') { x += FONT[f].h * 2 / 5; continue; }
        for (int n = 0; n < NGL; n++) {
            if (GLYPH[n].c != *t) continue;
            for (int j = 0; lum >= 0 && j < gm[f][n].h; j++)
                for (int i = 0; i < gm[f][n].w; i++) {
                    int a = gm[f][n].a[j * gm[f][n].w + i];
                    blend(x + i - GPAD + 1, y + j - GPAD + 1, 0, 0, 0, a * 150 / 255);   /* drop shadow */
                    blend(x + i - GPAD, y + j - GPAD, lum, lum, lum, a);
                }
            x += gm[f][n].adv;
            break;
        }
    }
    return x - x0;
}
static void label_mid(const char *t, int y, int f, int lum) { label(t, (W - label(t, 0, 0, f, -1)) / 2, y, f, lum); }

static void commas(char *s, int v) {
    if (v >= 1000) sprintf(s, "%d,%03d", v / 1000, v % 1000);
    else sprintf(s, "%d", v);
}

/* Distance with a raised last digit and BEST under it (top left), total rounds with a bullet icon (top centre). */
static void hud(void) {
    char s[32], last[2];
    commas(s, (int)g.dist);
    size_t n = strlen(s);
    last[0] = s[n - 1]; last[1] = 0; s[n - 1] = 0;
    int x = 24 + label(s, 24, 20, F_BIG, 225);
    x += label(last, x, 13, F_BIG, 245);
    label("m", x, 34, F_MID, 225);
    x = 24 + label("BEST ", 24, 68, F_SMALL, 130);
    commas(s, best); strcat(s, "m");
    label(s, x, 68, F_SMALL, 215);

    snprintf(s, sizeof s, "%d", g.mag + g.spare);
    int w = 34 + label(s, 0, 0, F_MID, -1), bx = (W - w) / 2;
    for (int b = 0; b < 3; b++)                                  /* three cartridges: round nose, case, rim */
        for (int j = 0; j < 26; j++) {
            float half = j < 8 ? 3.5f * sqrtf(1 - (8 - j) * (8 - j) / 72.0f) : 3.5f;
            if (j == 22) continue;
            for (int i = -4; i <= 4; i++) {
                float c = half + 0.5f - fabsf((float)i);
                int a = c <= 0 ? 0 : c >= 1 ? 255 : (int)(c * 255);
                blend(bx + 4 + b * 9 + i, 20 + j, 225, 225, 225, a);
            }
        }
    label(s, bx + 34, 21, F_MID, 230);
}

/* The death view: the picture reddens and darkens over one second. */
static void death_fade(float t) {
    float k = t > 1 ? 1 : t;
    int mr = (int)(256 - 60 * k), mg = (int)(256 - 175 * k);
    for (int y = 0; y < H; y++) {
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + y * buf->pitch);
        for (int x = 0; x < W; x++) {
            unsigned r = (p[x] >> 16) & 255, gr = (p[x] >> 8) & 255, b = p[x] & 255;
            p[x] = (r * mr >> 8) << 16 | (gr * mg >> 8) << 8 | (b * mg >> 8);
        }
    }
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
    if (sc_n > 1 && cornf(g.dist + 35) < 0.5f) return rnd(-4.5f, 4.5f);   /* forest and graveyard: open ground, no corn paths */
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
    int tp = 0;
    for (int acc = ZT[0].weight; tp < SPR_TYPES - 1 && r >= acc; ) acc += ZT[++tp].weight;     /* pick a look by its weight */
    q->type = tp;
    q->v = rnd(ZT[tp].vlo, ZT[tp].vhi);
    q->sz = rnd(0.94f, 1.06f);
    q->hunter = rand() % 100 < 40;
    q->aim = q->hunter ? rnd(-0.3f, 0.3f) : rnd(-1.6f, 1.6f);
    q->notice = rnd(8, 24);
    q->wob = rnd(0, 6.28f); q->phase = rnd(0, SPR_WALK); q->mir = rand() & 1;
}

static void reset(void) {
    memset(&g, 0, sizeof g);
    g.dist = first_dist; first_dist = 0;
    g.mag = MAG; g.spare = 2 * MAG;
    g.boxz = 30; g.boxx = lane_x(0);
    for (int i = 0; i < ZN; i++) place(&g.zed[i], 12, FAR_Z);
}

static void respawn(Zombie *q) { place(q, FAR_Z - 10, FAR_Z); }

/* One step of a living zombie: uneven pace, weaving, late and imperfect steering toward the player.
   The animation advances by the distance walked (STRIDE must match tools/zombie_blender.py). */
static void walk(Zombie *q, float dt) {
    float v = q->v * (1 + 0.6f * sinf(g.time * 1.9f + q->wob) * sinf(g.time * 0.7f + 2 * q->wob));
    if (q->flash > 0) v *= 0.2f;                                 /* staggers when hit */
    q->phase = fmodf(q->phase + v * dt / ZT[q->type].stride * SPR_WALK, SPR_WALK);
    q->z -= (SPEED + v) * dt;
    float vx = sinf(g.time * (1.1f + 0.15f * q->wob) + q->wob) * ZT[q->type].sway;
    if (q->z < q->notice && q->z > 2.8f) {                       /* commits to its line when close: it can be dodged */
        float lat = ZT[q->type].lat * (q->hunter ? 1.3f : 1);
        float d = (g.camx + q->aim - q->x) * 1.2f;
        vx += d > lat ? lat : d < -lat ? -lat : d;
    }
    float zu = g.dist + q->z, hard = 0;
    for (int c = (int)floorf(zu / PCELL) - 1; veg && c <= (int)floorf(zu / PCELL); c++) {
        float u, x; unsigned h;                              /* steer round a trunk ahead; never stand inside one */
        if (!path_tree(c, &u, &x, &h) || u - zu < -2.2f || u - zu > 0.5f || fabsf(q->x - x) >= 0.85f) continue;
        float side = q->x >= x ? 1.0f : -1.0f;
        vx = side * 1.8f;
        if (fabsf(u - zu) < 0.5f && fabsf(q->x - x) < 0.5f) hard = x + side * 0.5f;
    }
    q->x += vx * dt;
    if (hard != 0) q->x = hard;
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
    if (bump > 0) bump -= dt;
    for (int c = (int)floorf(g.dist / PCELL) - 1; veg && c <= (int)floorf(g.dist / PCELL) + 1; c++) {
        float u, x; unsigned h;                     /* a trunk on the path pushes the player aside, without harm */
        if (!path_tree(c, &u, &x, &h) || u - g.dist > 0.9f || u - g.dist < -0.2f) continue;
        float off = g.camx - x, side = off > 0 ? 1.0f : off < 0 ? -1.0f : x > 0 ? -1.0f : 1.0f, need = 0.55f - fabsf(off);
        if (need <= 0) continue;
        if (need > 0.05f && bump <= 0) bump = 0.3f;
        g.camx += side * (need < 6 * dt ? need : 6 * dt);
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
            float off = fabsf(q->x - g.camx);
            if (off < KILL_X) {                        /* direct hit: the run ends, the killer stays in front of the camera */
                g.over = 0.001f; g.killer = i; g.hurt = 0;
                q->z = 1.15f; q->x = g.camx; q->flash = 0;
                if ((int)g.dist > best) { best = (int)g.dist; if (!shot) save_best(); }
                return;
            }
            if (off < BRUSH_X && g.hurt <= 0) g.hurt = 1.5f;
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
    float camx = g.camx + (bump > 0 ? sinf(bump * 90) * 0.07f : 0) + (g.hurt > 1.1f ? sinf(g.hurt * 90) * 0.12f : 0)   /* shake */
                 + (g.over > 0 && g.over < 0.4f ? sinf(g.over * 90) * 0.08f : 0);
    long long q0 = now_us();
    if (scene_ok) { sky_scene(g.time); ground_scene(camx); }
    else { sky(); ground(camx); }
    long long q1 = now_us();
    soft_k = 14.0f - 3.0f * treef(g.dist + 10);
    if (scene_ok && veg) draw_canopy(camx);
    memset(zb, 255, sizeof zb);
    float bwf = bandf(g.dist + 60), bwg = bandg(g.dist + 60), bw = bandall(g.dist + 60);
    if (fx) far_details(camx);
    if (corn_ok && bw < 1) far_corn(camx, bw);
    if (bwg > 0 && stones_ok) far_graves(camx, bwg);                  /* behind the trees */
    if (bwf > 0 || bwg > 0) far_forest(camx, bwf, bwg);
    if (fx) ground_mist(camx, gmistf(g.dist + 25));
    if (wall_ok && veg) walls(camx);
    world(camx);
    if (fx) { wisps(camx); vignette(); }
    long long q2 = now_us();
    if (g.over > 0) {
        death_fade(g.over);
        if (g.over > 1) {
            char d[32];
            label_mid("GAME OVER", 248, F_TITLE, 240);
            commas(d, (int)g.dist); strcat(d, "m");       label_mid(d, 342, F_BIG, 240);
            strcpy(d, "BEST "); commas(d + 5, best); strcat(d, "m"); label_mid(d, 392, F_MID, 170);
            label_mid("PRESS A", 436, F_MID, 220);
        }
    } else {
        pistol();
        if (g.hurt > 1.1f) {
            Uint32 red = rgb(150, 20, 20);
            rect(0, 0, W, 14, red); rect(0, H - 14, W, 14, red);
            rect(0, 0, 14, H, red); rect(W - 14, 0, 14, H, red);
        }
        hud();
        if (paused) label_mid("PAUSED", 200, F_BIG, 235);
    }
    if (debug) {                                          /* R2: FPS, timings and test switches */
        snprintf(s, sizeof s, "%d", fps);          text(s, W - 52, 16, 4);
        static const char *lab = "DBFTMGSP";
        for (int i = 0; i < 8; i++) {      /* draw, blit, flip, total, worst, ground, sprites, pistol+HUD; in 0.1 ms steps */
            snprintf(s, sizeof s, "%c %d.%d", lab[i], t[i] / 10, t[i] % 10);
            text(s, W - 12 * (int)strlen(s), 44 + i * 18, 3);
        }
        if (stress) center("STRESS", 70, 4);
        snprintf(s, sizeof s, "VEG %d", veg);  text(s, 16, 100, 3);
        snprintf(s, sizeof s, "FOG %d", fx);   text(s, 16, 124, 3);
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
    grave_ok = scene_ok && load_scene("assets/graveyard.sc", &gr[2], 0);
    sc_n = 0; sc_order[sc_n++] = SC_FIELD;                       /* the scenes that loaded, in order */
    if (forest_ok) sc_order[sc_n++] = SC_FOREST;
    if (grave_ok) sc_order[sc_n++] = SC_GRAVE;
    for (int i = 0; i < 64 * 64; i++) dth[i] = rand() & 255;
    for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) tex[y][x] = rand() % 16;
    for (int y = 1; y < H - HOR; y++)
        for (int i = 0; i < 16; i++) pal[y][i] = fogged(30 + i * 3, 34 + i * 3, 20 + i * 2, EYE * F / y);
    if (scene_ok) build_scene();
    spr_ok = load_sprites();
    pis_ok = spr_ok && load_pistol();      /* same 32-bit layout requirement as the zombie sprites */
    corn_ok = spr_ok && load_sheet("assets/corn.zs", &corn);
    fence_ok = spr_ok && load_sheet("assets/fence.zs", &fence);
    stones_ok = spr_ok && grave_ok && load_sheet("assets/stones.zs", &stones);
    gate_ok = spr_ok && grave_ok && load_sheet("assets/gate.zs", &gate);
    build_band();
    build_bark();
    build_forest_band();
    build_moon();
    build_mist();
    build_vignette();
    build_canopy();
    brush_ok = spr_ok && forest_ok && load_sheet("assets/brush.zs", &brush);
    build_font();
    wall_ok = spr_ok && load_walls();
    if (spr_ok) {
        for (int i = 0; i < SPR_TYPES; i++) tint_sheet(&spr[i], 180, 188, 220);
    }
    if (corn_ok) tint_sheet(&corn, 96, 106, 146);
    if (brush_ok) tint_sheet(&brush, 165, 175, 215);
    if (fence_ok) tint_sheet(&fence, 170, 164, 200);   /* paler than the corn: moonlit grey wood */
    if (stones_ok) tint_sheet(&stones, 128, 138, 186);  /* cold grey stone, much darker than the fog */
    if (gate_ok) tint_sheet(&gate, 120, 126, 172);
    if (pis_ok)
        for (int i = 0; i < PIS_FRAMES; i++)
            if (i != 1) tint(pis.px[i], pis.w * pis.h, 140, 145, 185);   /* the flash frame stays bright */
    FILE *f = fopen("best.txt", "r");
    if (f) { if (fscanf(f, "%d", &best) != 1) best = 0; fclose(f); }
    reset();
    g.camx = cam0;

    int run = 1, frames = 0, fps = 0, count = 0, wmax = 0;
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
            if (key == SDLK_RETURN) paused = !paused;                /* START */
            if (key == SDLK_RCTRL) flip = !flip;                   /* SELECT */
            if (key == SDLK_LALT && debug) stress = !stress;       /* Y, only with the debug text on */
            if (key == SDLK_BACKSPACE) { debug = !debug; if (!debug) stress = 0; }   /* R2 */
            if (key == SDLK_e) fx = !fx;                           /* L1: atmosphere effects on/off */
            if (key == SDLK_LSHIFT) veg = (veg + 2) % 3;           /* X: corn density */
            if (paused) continue;
            int a = key == SDLK_SPACE || key == SDLK_t;            /* A or R1 */
            if (g.over > 0) { if (a && g.over > 1) reset(); continue; }
            if (a) fire();
            if (key == SDLK_LCTRL) reload();                       /* B */
        }
        Uint8 *k = SDL_GetKeyState(NULL);
        if (shot && frames % 40 == 20 && g.over <= 0) fire();
        if (!paused) {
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
    if (!shot && (int)g.dist > best) { best = (int)g.dist; save_best(); }   /* quitting mid-run keeps the score */
    SDL_FreeSurface(buf);
    SDL_Quit();
    return 0;
}
