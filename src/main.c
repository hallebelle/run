/* 0.33: zombies rise out of graves in the graveyard; one long fence on entering and leaving the forest, with a camera hop over it. */
/* 0.32: bigger hay bales and a tractor in the open field, scarecrows in the corn, falling trees in the forest. */
/* 0.29: death close-up (assets/close.zc) and blood on screen; no "follow the flare" hint. */
/* 0.24: airdrop crate with a green flare (smoke column, glow, ground light, sparks); the player starts empty-handed and gets the pistol from the first crate. */
/* 0.21: denser forest (trunks on the path, undergrowth, outer rows), canopy, fog banks and drifting wisps. */
/* 0.23: scenery: smoother sky with stars, halo and lit cloud edges; smooth chapel, farmhouse and shed; ridge layers; moon rim light; puddles; calmer moss. */
/* 0.22: zombies walk straight on their own line, spread wider; the player can steer +-10 m. */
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
#define XLIM 10.0f       /* the player can steer this far either side of the start line */
#define KILL_X 0.40f     /* a zombie this close to the player's line ends the run */
#define BRUSH_X 0.55f    /* between KILL_X and this it only brushes past: shake and red border */

/* v own walking speed (m/s), wob: personal offset, mir: drawn mirrored. A zombie keeps its x for life. */
typedef struct { float x, z, flash, fall, phase, v, wob, sz, rt, trig; int hp, type, mir, st; } Zombie;   /* sz: personal size factor; st: 0 walks, 1 buried in a grave, 2 rising (rt s into it); trig: z at which it digs out */

/* Pre-rendered sprites (see tools/). Each has 4 mip levels; frames 0-15 walk, 16-19 fall. */
#define SPR_TYPES 8
/* The eight looks (assets/zombie0..7.zs). vlo..vhi: own walking speed in m/s, stride: metres per walk cycle (must match
   tools/zombie_blender.py, printed there as 'stride'), weight: share of spawns in percent (adds up to 100; women are
   types 2, 5, 6 and 7 = 45%). */
typedef struct { float vlo, vhi, stride; int weight; } ZType;
static const ZType ZT[SPR_TYPES] = {
    {0.60f, 0.95f, 1.04f, 18},   /* 0 man in bloodied shirt */
    {0.45f, 0.65f, 0.83f, 11},   /* 1 man in dark suit and tie (slow) */
    {1.60f, 2.40f, 1.76f, 10},   /* 2 woman in blouse (runner) */
    {1.40f, 2.10f, 1.72f, 10},   /* 3 man in hoodie, hood up (runner) */
    {0.75f, 1.20f, 1.31f, 16},   /* 4 bald man in torn undershirt and jeans (lurching walker) */
    {0.40f, 0.65f, 0.67f, 11},   /* 5 woman in torn dress, barefoot (slow, drags a leg) */
    {0.65f, 1.10f, 1.16f, 14},   /* 6 woman in jacket and jeans, ponytail (walker) */
    {0.38f, 0.55f, 0.61f, 10},   /* 7 older woman in cardigan and skirt (slow) */
};
#define SPR_LEVELS 4
#define SPR_FRAMES 24          /* most frames in a sheet: stones 24, zombies 20 (SPR_ZOMBIE), corn and fence 12 */
#define SPR_ZOMBIE 20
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
static Sprite stones;            /* assets/stones.zs, 24 grave markers (0.28) */
static Sprite tombh;             /* assets/crypt.zs: 2 tomb houses */
static Sprite props;             /* assets/props.zs: 0 open grave, 1 fresh mound, 2 slab with flowers, 3 lantern, 4-5 broken railing */
static int crypt_ok = 0, props_ok = 0;
static Sprite gate;              /* assets/gate.zs: frames 0-9 iron railing, 10-11 stone pillars */
static Sprite crate;             /* assets/crate.zs: 0 crate, 1 crate with a pistol, 2 collapsed parachute */
static int crate_ok = 0;
static int corn_ok = 0, fence_ok = 0, stones_ok = 0, gate_ok = 0, veg = 2; /* X cycles: 2 everything, 1 walls and trunks, 0 none */

/* Pistol frames (assets/pistol.ps): 0 idle, 1 fire, 2 recoil, 3 slide returning, 4 reload mag out, 5 reload mag in, 6 empty (slide back). */
#define PIS_FRAMES 7
static struct { int w, h; Uint16 *px[PIS_FRAMES], *span[PIS_FRAMES]; } pis;
static int pis_ok = 0;
typedef struct {
    Zombie zed[ZN];
    float camx, dist, time, hurt, cool, reload, kick, boxx, boxz, over;
    float draw, pick, msg;                   /* pistol rising (s left), green pickup flash, message fade */
    float intro;                             /* seconds into the wake-up intro; below 0: playing */
    int mag, spare, killer;
    float hop; int hopping;                  /* 0.33: seconds into the hop over a fence; hopping 0 when not hopping */
    int gun, msgk, boxside;                  /* gun: 0 empty-handed until the first crate; msgk: 0 pistol, 1 rounds; boxside: which side the parachute lies */
} Game;

static Game g;
/* ---- 0.33: the hop over a fence ----
   The player springs over each fence automatically: HOP_T s in the air (the fence passes under the camera in the middle),
   then a short dip as the knees give on landing. The eye rises by hop_h() metres; hop_view() redraws the finished picture
   as if the eye stood that much higher (everything below the horizon is stretched away from it). */
#define HOP_T 0.80f
#define HOP_LAND 0.22f
#define HOP_H 0.50f
static float hop_h(void) {
    if (!g.hopping) return 0;
    if (g.hop < HOP_T) { float p = g.hop / HOP_T; return HOP_H * 4 * p * (1 - p); }
    float q = (g.hop - HOP_T) / HOP_LAND;
    return -0.10f * sinf(q * 3.14159265f);
}
#define I_TURN 3.5f
#define I_END 4.3f
static unsigned char *heli, *heli_cold;                      /* wreck lit by the fire (RGBA) and by the moon only (RGB) */
static Sprite brush;             /* assets/brush.zs: 0-5 shrubs, 6-9 ferns, 10-11 fallen logs */
static int brush_ok = 0, force_slim = 0;
static float bump = 0;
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

static inline void mixpx(Uint32 *q, Uint32 fc, int a) {             /* blend toward fc by a/256 */
    Uint32 p = *q, inv = 256 - a;
    *q = ((((p & 0xFF00FF) * inv + (fc & 0xFF00FF) * a) >> 8) & 0xFF00FF) | ((((p & 0xFF00) * inv + (fc & 0xFF00) * a) >> 8) & 0xFF00);
}
static inline Uint32 scale3(Uint32 c, int f) {                     /* c * f/256 per channel, f 0-256, 0x00RRGGBB */
    return ((((c & 0xFF00FF) * f) >> 8) & 0xFF00FF) | ((((c & 0xFF00) * f) >> 8) & 0xFF00);
}

/* One fog for everything (0.27). Density depends on the height above the ground (thick at the feet, thinner higher up),
   the amount on the distance. fog_q(fog_zd(z), height in 0.1 m) gives 0-255. fog_dm: thicker or thinner per scene. */
#define FOG_BASE 0.062f     /* density per metre high up */
#define FOG_LOW  0.080f     /* added at ground level */
static unsigned char flut[1024];          /* optical depth * 128 -> fog amount */
static int hdens[128];                    /* density * 4096 by height in 0.1 m */
static float fog_dm = 1.0f;
static void build_fog(void) {
    for (int i = 0; i < 1024; i++) flut[i] = (unsigned char)(255.0f * (1 - expf(-i / 128.0f)) + 0.5f);
    for (int i = 0; i < 128; i++) hdens[i] = (int)((FOG_BASE + FOG_LOW * expf(-i * 0.1f / 0.9f)) * 4096);
}
static inline int fog_zd(float z) { return z < 1.5f ? 0 : (int)((z - 1.5f) * fog_dm * 32); }
static inline int fog_q(int zd, int hi) {
    int o = (zd * hdens[hi < 0 ? 0 : hi > 127 ? 127 : hi]) >> 10;
    return flut[o > 1023 ? 1023 : o];
}
static float fogf(float z) { return fog_q(fog_zd(z), 8) / 256.0f; }        /* at 0.8 m, for flat-coloured things */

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
static int pylon_ok, grass_ok;
#define GRCELL 1.6f     /* open field: grass rows */
#define GRFAR 17.0f
#define BFAR 80.0f      /* bales */
static float pylonf(float u);
static Ground gr[4];                    /* 0 field, 1 forest, 2 graveyard; the sky and fog come from the field file */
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
enum { SC_FIELD, SC_FOREST, SC_GRAVE, SC_PYLON };   /* SC_FIELD is the corn */
#define BLOCK 500.0f
static int sc_order[4] = {SC_FIELD, SC_FOREST, SC_GRAVE, SC_PYLON}, sc_n = 1;
static float ramp(float x, float a, float b) { x = (x - a) / (b - a); return x < 0 ? 0 : x > 1 ? 1 : x; }
static void scene_weights(float u, float ea, float eb, float la, float lb, float w[4]) {
    w[0] = w[1] = w[2] = w[3] = 0; w[sc_order[0]] = 1;
    if (sc_n < 2) return;
    int n = (int)(u / BLOCK + 0.5f);                   /* nearest boundary; u is never negative */
    if (n <= 0) return;                                /* the start is not a boundary */
    int a = sc_order[n % sc_n], b = sc_order[(n - 1) % sc_n];
    float d = u - n * BLOCK, wa, wb;
    if (b == SC_FIELD) { wa = ramp(d, ea, eb); wb = 1 - wa; }                  /* entering a scene from the field */
    else if (a == SC_FIELD) { wa = ramp(d, la, lb); wb = 1 - wa; }             /* going back to the field */
    else { wa = ramp(d, ea, eb); wb = 1 - ramp(d, la, lb); }                   /* forest to graveyard */
    w[0] = w[1] = w[2] = w[3] = 0;
    w[a] = wa; w[b] = wb;
}
static float scenef(int sc, float u, float ea, float eb, float la, float lb) { float w[4]; scene_weights(u, ea, eb, la, lb, w); return w[sc]; }
#define FENCE_BACK 3.0f                                /* the fence and the gate stand 3 m before the boundary they guard */
static float cornf(float u)   { return scenef(SC_FIELD, u, -40, -12, 12, 40); }     /* corn walls and stalks */
static float treef(float u)   { return scenef(SC_FOREST, u, -30, 10, -10, 30); }    /* forest trunks */
static float gravef(float u)  { return scenef(SC_GRAVE, u, -2, 12, -10, 30); }      /* gravestones and giant trees: they begin at the gate */
static float pylonf(float u)  { return scenef(SC_PYLON, u, -20, 10, -10, 30); }     /* open field */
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

/* 0.33: the next fence ahead of `from`: one long wooden fence 3 m before the forest is entered and FENCE_EXIT m before it is left.
   The player hops it (see hop_h). */
#define FENCE_EXIT 14.0f
static int next_fence(float from, float *u) {
    int n0 = (int)floorf(from / BLOCK), found = 0;
    float best = 1e30f;
    if (n0 < 1) n0 = 1;
    for (int n = n0; n < n0 + 2 * sc_n + 3; n++) {
        int a = sc_order[n % sc_n], b = sc_order[(n - 1) % sc_n];
        float c = a == SC_FOREST && b != SC_FOREST ? n * BLOCK - FENCE_BACK : b == SC_FOREST && a != SC_FOREST ? n * BLOCK - FENCE_EXIT : -1;
        if (c > from && c < best) { best = c; found = 1; }
    }
    if (found) *u = best;
    return found;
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
        for (int i = 0; i < 3; i++) SKY[i] = fog[i] + (i == 0 ? 8 : i == 1 ? 10 : 13);     /* fog is a little paler than the file value */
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
    for (int k = 0; k < 4; k++) {
        if (!gr[k].blob) continue;
        for (int r = 1; r < H - HOR; r++)
            {
            float f = fog_q(fog_zd(EYE * F / r * (k == 0 ? 0.85f : k == 1 ? 1.0f : k == 2 ? 0.9f : 0.7f)), 0) / 255.0f;
            for (int i = 0; i < NG; i++) {
                const unsigned char *c = gr[k].col[i];
                gr[k].pal[r][i] = rgb(c[0] + (SKY[0] - c[0]) * f, c[1] + (SKY[1] - c[1]) * f, c[2] + (SKY[2] - c[2]) * f);
            }
        }
    }
    for (int y = 0; y <= HOR; y++)
        for (int d = 0; d < SKCOL; d++) {
            int c[3];
            for (int k = 0; k < 3; k++) c[k] = skyclr[y][0][k] + (skyclr[y][1][k] - skyclr[y][0][k]) * d / (SKCOL - 1);
            skypal[y][d] = rgb(c[0], c[1], c[2]);
        }
}

static float vnoise(float u, float v, int pu, int pv, unsigned seed);
static float cornf(float u);
static float gmistf(float u);
static void puff(float z, float dx, unsigned h);
static unsigned hashu(unsigned a);
static Uint32 moon[HOR + 1][W / 2];       /* light added around the moon, built at start */
#define MCX 405           /* moon centre on the screen, pixels */
#define MCY 28
#define MR 17             /* disc radius, pixels (0.17: a small moon, in every scene) */
#define MPW (MR + 3)      /* disc width in pixel pairs */
static unsigned char mda[2 * MR + 3][MPW];  /* disc coverage per pixel pair, 0-255 */
static Uint32 mdc[2 * MR + 3][MPW];         /* disc colour */
#define NSTAR 120
static struct { short x, y; unsigned char b, ph; } star[NSTAR];   /* x in pixel pairs; 0.23: faint stars where the cloud is thin */
static int nstar = 0;
static void build_moon(void) {
    for (int y = 0; y <= HOR; y++)
        for (int x = 0; x < W / 2; x++) {
            float dx = x * 2 - MCX, dy = y - MCY, d2 = dx * dx * 0.6f + dy * dy, r = sqrtf(dx * dx + dy * dy);
            float a = 0.75f * expf(-d2 / 2500) + 0.25f * expf(-d2 / 14000) + 0.10f * expf(-d2 / 70000);
            a += 0.09f * expf(-(r - 86) * (r - 86) / 70);                                   /* faint ring (a halo) */
            float hz = ramp((float)y, 60, HOR - 30) * (1 - ramp((float)y, HOR - 30, HOR));   /* moonlit haze low in the sky, none at the horizon line */
            a += 0.24f * hz * hz * expf(-dx * dx / (2 * 170 * 170));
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

/* Sky: the cloud image is drawn at full horizontal resolution (the second pixel of a pair takes the average of this column
   and the next), the moon's light is dimmed smoothly by the cloud and brightens the cloud edges that face the moon, and
   stars show through where the cloud is thin. */
static int no_moon = 0, hide_hud = 0;
static void sky_scene(float t) {
    int base = (SKW / 2 - 160 + (int)(t * SKY_DRIFT)) & (SKW - 1);
    int la = flip ? 1 : 0, ra = 1 - la;                          /* left and right pixel of a pair in the buffer */
    for (int y = 0; y <= HOR; y++) {
        const Uint32 *c = skypal[y];
        const unsigned char *s = skyimg + y * SKW;
        int yn = y + (y < MCY ? 1 : -1);
        const unsigned char *sn = skyimg + clampi(yn, 0, HOR) * SKW;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        int i = flip ? W - 2 : 0, d = flip ? -2 : 2;
        for (int x = 0; x < W / 2; x++, i += d) {
            int xi = (base + x) & (SKW - 1);
            int v = s[xi], v2 = s[(xi + 1) & (SKW - 1)];
            Uint32 col = c[v], col2 = c[(v + v2) >> 1], m = no_moon ? 0 : moon[y][x];
            if (m & 0xFCFCFC) {
                int e = v - ((s[(xi + (x < MCX / 2 ? 1 : -1)) & (SKW - 1)] + sn[xi]) >> 1);   /* thicker than the side that faces the moon */
                int f = 256 - v * 3 + (e > 0 ? e * 70 : 0);
                if (f > 256) f = 256;
                m = scale3(m, f);
                col += m; col2 += m;
            }
            p[i + la] = col; p[i + ra] = col2;
        }
        int j = y - (MCY - MR - 1);
        if (!no_moon && j >= 0 && j < 2 * MR + 3) {                          /* the moon disc: clouds dim it, the glow is under it */
            for (int k = 0; k < MPW; k++) {
                int a = mda[j][k];
                if (!a) continue;
                int x = MCX / 2 - MPW / 2 + k, v = s[(base + x) & (SKW - 1)];
                a = a * (256 - v * 3) >> 8;
                int ii = flip ? W - 2 - 2 * x : 2 * x;
                Uint32 dc = mdc[j][k];
                for (int q = 0; q < 2; q++) mixpx(&p[ii + q], dc, a);
            }
        }
    }
    Uint32 sc = rgb(206, 216, 246);
    for (int k = 0; k < nstar; k++) {
        int v = skyimg[star[k].y * SKW + ((base + star[k].x) & (SKW - 1))];
        if (v >= 26) continue;
        int a = star[k].b * (26 - v) / 26;
        a = a * (205 + (int)(50 * sinf(t * 1.9f + star[k].ph))) >> 8;
        a = a * (HOR - 30 - star[k].y) / (HOR - 30);
        if (a < 6) continue;
        int xx = 2 * star[k].x + 1;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - star[k].y : star[k].y) * buf->pitch);
        mixpx(&p[flip ? W - 1 - xx : xx], sc, a > 256 ? 256 : a);
        if (star[k].b > 200) mixpx(&p[flip ? W - 1 - (xx - 1) : xx - 1], sc, a >> 1);
    }
}

/* The three grounds share the same row tables, so a row in the blend zone picks per pixel pair from either of two of them
   (dithered, under fog). Rows entirely in one scene cost the same as before. */
static const Uint32 *prow[H - HOR];       /* palette of the main ground in each screen row, for the moon's reflection */
static void ground_scene(float camx) {
    rect(0, HOR + 1, W, nfog, rgb(SKY[0], SKY[1], SKY[2]));
    /* Whole view inside one scene (no boundary within the ground's reach, plus the 5 m blend): skip the per-row weights. */
    int nbd = (int)floorf((g.dist + FAR_Z + 6.0f) / BLOCK), one = -1;
    if (sc_n < 2) one = sc_order[0];
    else if (nbd * BLOCK < g.dist - 3.0f) one = sc_order[nbd % sc_n];
    float w[4];
    for (int r = nfog + 1; r < H - HOR; r++) {
        int y = HOR + r, lu = rlu[r], lv = rlv[r];
        float z = rz[r], tpu = (float)(TPM >> lu), tpv = TPM / (float)(1 << lv);
        float step = z / F * 2 * tpu;                         /* texels per pixel pair across the row */
        int du = (int)(step * 65536), mask = (GW >> lu) - 1;
        unsigned u = (unsigned)(int)((camx * tpu - 160 * step) * 65536);
        u += (hashu((unsigned)(int)floorf((g.dist + z) * (1.0f / 16.0f)) * 2246822519u + 3u) & (unsigned)mask) << 16;   /* a different sideways shift for each 16 m of path: the 8 x 16 m tile no longer repeats in a row */
        int v = (int)((g.dist + z) * tpv) & ((GH >> lv) - 1);
        int off = v * (GW >> lu);
        if (one >= 0) { w[0] = w[1] = w[2] = w[3] = 0; w[one] = 1; } else scene_weights(g.dist + z, -5, 5, -5, 5, w);
        int ip = 0, iq = -1;                                  /* main ground and, in a blend zone, the other one */
        for (int k = 1; k < 4; k++) if (w[k] > w[ip]) ip = k;
        for (int k = 0; k < 4; k++) if (k != ip && w[k] > 0 && (iq < 0 || w[k] > w[iq])) iq = k;
        const Ground *ga = &gr[ip], *gb = &gr[iq < 0 ? ip : iq];
        const unsigned char *row = ga->tex[lv][lu] + off, *rowb = gb->tex[lv][lu] + off;
        const Uint32 *c = ga->pal[r], *cb = gb->pal[r];
        prow[r] = c;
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

/* The moon in the puddles (0.23): the last 4 palette entries of every ground are puddle colours. In flat water the moon shows as
   far below the horizon as it stands above it, so puddle pixels around that spot (under the moon) take its light. */
static void puddle_moon(void) {
    int ry = HOR + (HOR - MCY);
    Uint32 mc = rgb(150, 162, 190);
    for (int r = ry - HOR - 60; r <= ry - HOR + 60 && r < H - HOR; r++) {
        if (r <= nfog || !prow[r]) continue;
        int y = HOR + r;
        const Uint32 *c = prow[r];
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        for (int xp = (MCX - 150) / 2; xp < (MCX + 150) / 2; xp++) {
            int i = flip ? W - 2 - 2 * xp : 2 * xp;
            Uint32 px = p[i];
            if (px != c[NG - 1] && px != c[NG - 2] && px != c[NG - 3] && px != c[NG - 4]) continue;
            float dx = 2 * xp + 1 - MCX, dy = (float)(y - ry);
            int a = (int)(100 * expf(-dx * dx / (2 * 40.0f * 40.0f) - dy * dy / (2 * 24.0f * 24.0f)));
            if (a < 5) continue;
            mixpx(&p[i], mc, a); mixpx(&p[i + 1], mc, a);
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
        if (sp->n == SPR_ZOMBIE && fread(sp->eye, sizeof sp->eye, 1, f) != 1) { fclose(f); return 0; }
        fclose(f);
    return 1;
}

static int load_sprites(void) {
    for (int t = 0; t < SPR_TYPES; t++) {
        char name[64];
        snprintf(name, sizeof name, "assets/zombie%d.zs", t);
        if (!load_sheet(name, &spr[t]) || spr[t].n != SPR_ZOMBIE) return 0;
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

static Sprite grass;
static Sprite bales, tractor, scare;       /* assets/bales.zs, tractor.zs, scarecrow.zs (tools/farm_gen.py) */
static int bales_ok = 0, tractor_ok = 0, scare_ok = 0;
#define TRCELL 110.0f   /* open field: one tractor per this many metres */
#define SCCELL 40.0f    /* corn: one scarecrow per this many metres */
#define FTCELL 6.0f     /* forest: falling-tree candidates */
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

/* Moonlight from behind the scene (0.23): the moon is ahead and high, so the edges of things that face up (and a little right)
   catch cold light. Added once to the loaded pixels, in every mip level: a one-pixel edge, so it costs nothing per frame. */
static void rim_sheet(Sprite *sp, int r, int gr, int b) {
    for (int l = 0; l < SPR_LEVELS; l++)
        for (int fr = 0; fr < sp->n; fr++) {
            Uint16 *px = sp->px[l][fr];
            int w = sp->w[l], h = sp->h[l];
            if (!px) continue;
            for (int y = 0; y < h; y++)
                for (int x = 0; x < w; x++) {
                    unsigned c = px[y * w + x];
                    if (c == 0xF81F) continue;
                    int up = y == 0 || px[(y - 1) * w + x] == 0xF81F, rt = x == w - 1 || px[y * w + x + 1] == 0xF81F;
                    int ur = y == 0 || x == w - 1 || px[(y - 1) * w + x + 1] == 0xF81F;
                    int k = up ? 256 : (rt ? 130 : (ur ? 90 : 0));
                    if (!k) continue;
                    int r5 = (c >> 11) + (r * k >> 8), g6 = ((c >> 5) & 63) + (gr * k >> 8), b5 = (c & 31) + (b * k >> 8);
                    c = (unsigned)(r5 > 31 ? 31 : r5) << 11 | (unsigned)(g6 > 63 ? 63 : g6) << 5 | (unsigned)(b5 > 31 ? 31 : b5);
                    px[y * w + x] = (Uint16)(c == 0xF81F ? c ^ 1 : c);
                }
        }
}

/* Scaled sprite draw: picks the smallest mip level that is still big enough, samples nearest,
   visits only the visible span of each row, blends toward the fog colour by fa/256, and writes
   rotated if the picture is flipped. */
static void shadow(int cx, int foot, float s, float rm, float z);
static Uint32 fcol[W / 8 + 2];           /* fog colour by screen column: brighter toward the moon (0.27) */
static int fglow = 1;
static float mgl[W / 8 + 2];             /* moon glow by 8-px column, 0-1 */
static inline Uint32 fog_at(int x) {
    if (!fglow) return rgb(SKY[0], SKY[1], SKY[2]);
    return fcol[x < 0 ? 0 : x >= W ? W / 8 - 1 : x >> 3];
}
static int sclip = 100000;       /* 0.33: sprite rows from this screen row down are not drawn (a zombie coming out of the ground) */
static void sprite(const Sprite *sp, int frame, int cx, int foot, float s, float z, int fk, Uint32 fogc, unsigned char depth, int mir) {
    static int xmap[1024];          /* fk: fog strength /256; negative: a flat tint of -fk (hit flash) */
    int dw = (int)(sp->cw * s + .5f), dh = (int)(sp->ch * s + .5f);
    if (dw < 2 || dh < 2 || dw > 1000) return;
    int x0 = cx - dw / 2, y0 = foot + (int)(sp->foot * s) - dh;
    int xa = x0 < 0 ? -x0 : 0, xb = x0 + dw > W ? W - x0 : dw;
    int ya = y0 < 0 ? -y0 : 0, yb = y0 + dh > H ? H - y0 : dh;
    if (y0 + yb > sclip) yb = sclip - y0;
    if (xa >= xb || ya >= yb) return;
    int l = 0;
    while (l + 1 < SPR_LEVELS && sp->h[l + 1] >= dh) l++;
    const Uint16 *src = sp->px[l][frame], *spans = sp->span[l][frame];
    int sw = sp->w[l], sh = sp->h[l];
    int xs = (sw << 16) / dw, ys = (sh << 16) / dh;
    for (int x = xa; x < xb; x++) xmap[x] = (int)(((long long)x * xs) >> 16), xmap[x] = mir ? sp->w[l] - 1 - xmap[x] : xmap[x];
    int zd = fog_zd(z), hstep = (int)(z / F * 10 * 65536);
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
        unsigned rfa = fk < 0 ? (unsigned)-fk : (unsigned)(fog_q(zd, ((foot - yy) * hstep) >> 16) * fk) >> 8;
        unsigned inv = 256 - rfa, frb = (fogc & 0xFF00FF) * rfa, fg = (fogc & 0xFF00) * rfa;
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
static Uint16 *closeup;
static void blob(int cx, int cy, int rx, int ry, Uint32 col, int amax, unsigned char depth);
#define RISE_T 2.2f      /* seconds a zombie takes to dig out of its grave */
/* Soil heaped round a zombie that is coming up, and clods thrown up in the first moments. */
static void grave_dirt(int cx, int ground, float s, const Zombie *q) {
    float t = q->rt, z = q->z;
    unsigned char d = zq(z);
    Uint32 soil = fogged(24, 20, 18, z), lit = fogged(58, 52, 46, z), clod = fogged(44, 38, 33, z);
    blob(cx, ground - (int)(0.08f * s), (int)(1.05f * s), (int)(0.28f * s) + 1, soil, 250, d);
    blob(cx + (int)(0.12f * s), ground - (int)(0.19f * s), (int)(0.55f * s), (int)(0.10f * s) + 1, lit, 110, d);
    for (int i = 0; i < 14; i++) {
        unsigned h = hashu((unsigned)i * 7919 + 13);
        float tt = t - ((h >> 16) & 15) * 0.07f, vx = ((h & 255) / 127.5f - 1) * 1.3f, vy = 1.5f + ((h >> 8) & 255) / 255.0f * 2.8f;
        if (tt < 0) continue;
        float up = vy * tt - 4.9f * tt * tt;
        if (up < 0) continue;                                           /* back on the ground */
        int sz = (int)(0.05f * s * (1 + ((h >> 24) & 3) * 0.4f)), x = cx + (int)(vx * tt * s), y = ground - (int)((up + 0.1f) * s);
        if (sz < 2) sz = 2;
        if (x > 0 && x < W - 4 && y > 0 && y < H - 4 && zb[y][x >> 1] >= d) rect(x, y, sz, sz, (h >> 5) & 1 ? clod : soil);
    }
}
static void zombie(const Zombie *q, float camx) {
    if (g.over > 0 && closeup && q == &g.zed[g.killer]) return;   /* drawn as the close-up instead */
    if (spr_ok) {
        float s = F / q->z;
        int d = (int)(q->fall * 4 / 0.6f);
        int fr = q->hp > 0 ? (int)q->phase % SPR_WALK : SPR_WALK + (d > 3 ? 3 : d);
        int fk = 256, cx = W / 2 + (int)((q->x - camx) * s);
        Uint32 fogc = fog_at(cx);
        if (q->flash > 0) { fogc = rgb(150, 30, 25); fk = -150; }
        const Sprite *sp = &spr[q->type];
        int foot = HOR + (int)(EYE * s), ground = foot, off = 0, rising = q->hp > 0 && q->st == 2;
        float ss = s * q->sz;                                  /* personal size: the feet stay on the ground line */
        float re = 1;
        if (q->hp > 0 && q->st == 1) return;                   /* still buried: only the grave shows */
        if (rising) {                                          /* drawn lower and cut off at the ground line: it comes up out of the soil */
            float p = q->rt / RISE_T; if (p > 1) p = 1;
            re = p * p * (3 - 2 * p);
            off = (int)((1 - re) * sp->ch * ss * 1.02f);
            cx += (int)(sinf(q->rt * 47) * (1 - re) * 0.05f * s);
            sclip = ground + 1;
        }
        foot += off;
        shadow(cx, ground, s, 0.48f * re, q->z);
        sprite(sp, fr, cx, foot, ss, q->z, fk, fogc, zq(q->z), q->mir);
        sclip = 100000;
        if (rising) grave_dirt(cx, ground, s, q);
        if (q->hp > 0 && q->z > 3 && q->z < 28) {             /* pale eyes that carry through the fog */
            float m = sp->ch * ss / sp->h[0];                 /* screen pixels per sprite pixel */
            int size = q->z < 9 ? 3 : 2, lum = 225 - (int)(q->z * 4);
            Uint32 c = rgb(lum, lum + 15, lum - 20);
            for (int e = 0; e < 2; e++) {
                int px = sp->eye[fr][e * 2], py = sp->eye[fr][e * 2 + 1];
                if (q->mir) px = sp->w[0] - px;
                int x = cx + (int)((px - sp->w[0] / 2) * m) - size / 2;
                int y = foot + (int)(sp->foot * ss) - (int)((sp->h[0] - py) * m) - 1;
                if (x >= 0 && x + size <= W && y >= 0 && y < H - 1 && y < ground - 2 && zb[y][x >> 1] >= zq(q->z)) rect(x, y, size, 2, c);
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
static void build_stars(void) {
    nstar = 0;
    for (unsigned i = 0; nstar < NSTAR && i < 3000; i++) {
        unsigned h = hashu(i * 2654435u + 77u);
        int x = (int)(h % 320), y = 3 + (int)((h >> 9) % (HOR - 34));
        float dx = x * 2 - MCX, dy = y - MCY;
        if (dx * dx + dy * dy < 75.0f * 75.0f) continue;                       /* none in the moon's glare */
        star[nstar].x = (short)x; star[nstar].y = (short)y;
        star[nstar].b = (unsigned char)(120 + (h >> 18) % 90 + ((h >> 26) % 6 == 0 ? 45 : 0));
        star[nstar].ph = (unsigned char)((h >> 4) & 63);
        nstar++;
    }
}

/* A break in wall k (between paths k and k+1) at world distance u; also true where the corn has thinned out. */
static int wall_gap(int k, float u) {
    int cell = (int)(u / 2.5f);
    unsigned h = hashu((unsigned)cell * 977 + k + 64);
    /* thinning toward the forest: each 2.5 m cell survives with the chance cornf() gives at its middle */
    if (pylonf((cell + 0.5f) * 2.5f) > 0.5f) return 1;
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

static Uint32 *pxp(int x, int y);
/* The tower line on the horizon, behind the treeline. */
static void seg(float x0, float y0, float x1, float y1, Uint32 col, int a) {
    float dx = x1 - x0, dy = y1 - y0;
    int steep = fabsf(dy) > fabsf(dx), n = (int)(steep ? fabsf(dy) : fabsf(dx)) + 1;
    if (n > 1500) return;
    for (int i = 0; i <= n; i++) {
        float x = x0 + dx * i / n, y = y0 + dy * i / n;
        float m = steep ? x : y;
        int k = (int)floorf(m), fr = (int)((m - k) * 256);
        for (int j = 0; j < 2; j++) {
            int px = steep ? k + j : (int)x, py = steep ? (int)y : k + j;
            if ((unsigned)px < W && (unsigned)py < H) mixpx(pxp(px, py), col, a * (j ? fr : 256 - fr) >> 8);
        }
    }
}

static void pylons(float camx) {
    float vis = pylonf(g.dist + 60);
    if (vis <= 0.02f) return;
    int scroll = (int)(camx * 4.0f);
    /* A line far off across the horizon: screen x and depth (size only) of each tower. It never gets closer. */
    static const float tx[5] = {800, 570, 420, 300, 215}, tz[5] = {70, 100, 160, 250, 370};
    static const float hh[6] = {0, 7, 13, 18, 23, 28}, hw[6] = {4.0f, 2.8f, 2.0f, 1.4f, 1.1f, 0.9f};
    for (int k = 4; k >= 0; k--) {
        float s = F / tz[k], cx = tx[k] - scroll;
        int a = (int)((250 - k * 30) * vis);
        Uint32 body = rgb(18, 19, 29);
#define PX(dx) (cx + (dx) * s)
#define PY(h) (HOR - (h) * s)
        for (int i = 0; i < 5; i++)
            for (int sd = -1; sd <= 1; sd += 2) {
                seg(PX(sd * hw[i]), PY(hh[i]), PX(sd * hw[i + 1]), PY(hh[i + 1]), body, a);
                seg(PX(sd * hw[i]), PY(hh[i]), PX(-sd * hw[i + 1]), PY(hh[i + 1]), body, a * 3 / 4);
                seg(PX(sd * hw[5]), PY(28), PX(0), PY(31), body, a);
            }
        for (int arm = 0; arm < 3; arm++) {
            float h = 20 + arm * 4, len = 7.0f - arm;
            seg(PX(-len), PY(h), PX(len), PY(h), body, a);
            seg(PX(-len), PY(h), PX(0), PY(h + 1.5f), body, a);
            seg(PX(len), PY(h), PX(0), PY(h + 1.5f), body, a);
            if (k == 4) continue;
            for (int sd = -1; sd <= 1; sd += 2) {           /* wires to the next, farther tower */
                float s2 = F / tz[k + 1], nx = tx[k + 1] - scroll + sd * len * s2, ny = HOR - h * s2;
                float x0 = PX(sd * len), y0 = PY(h), px = x0, py = y0;
                for (int j = 1; j <= 10; j++) {
                    float t = j / 10.0f, x = x0 + (nx - x0) * t, y = y0 + (ny - y0) * t + 2.5f * (s + s2) * 2 * t * (1 - t);
                    seg(px, py, x, y, body, a / 2);
                    px = x; py = y;
                }
            }
        }
#undef PX
#undef PY
    }
                         /* low treeline on the horizon */
    for (int x = 0; x < W; x += 2) {
        int u = x + scroll + 4096, c = u / 14, t = (u % 14) * 256 / 14;
        int h0 = 6 + (int)(hashu(c * 31 + 5) % 17), h1 = 6 + (int)(hashu((c + 1) * 31 + 5) % 17);
        int h = (h0 * (256 - t) + h1 * t) / 256 + (int)(hashu(u / 2 + 99) % 4);
        for (int y = HOR - h; y <= HOR + 2; y++) {
            int a = (int)((y > HOR - 4 ? 110 : 190) * vis);
            mixpx(pxp(x, y), rgb(24, 26, 38), a);
            mixpx(pxp(x + 1, y), rgb(24, 26, 38), a);
        }
    }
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
                int fl = z < 1.2f ? 32 : z < 2.2f ? 33 : -1, zd = fog_zd(z);
                float ftop = HOR + (EYE - WTALL) * F / z, fbot = HOR + EYE * F / z;
                int ya = ftop < 0 ? 0 : (int)ftop, yb = fbot > H ? H : (int)fbot;
                int dv = (int)(per_row * 65536) >> l;
                int v = (int)((ya - ftop) * per_row * 65536) >> l, vmax = ((TH >> l) << 16) - 1;
                int hs = (int)(z / F * 10 * 65536), hh = (int)((fbot - ya) * z / F * 10 * 65536);   /* height in 0.1 m */
                unsigned char d = zq(z);
                int ltop = (int)ftop + (int)(0.55f * F / z) + 1, dbot = (int)fbot - (int)(1.1f * F / z), sbase = dir > 0 ? 3 : 0;
                for (int y = ya; y < yb; y++, v += dv, hh -= hs) {
                    if (got[y]) continue;
                    int c = src[(v < 0 ? 0 : v > vmax ? vmax : v) >> 16];
                    if (!c) continue;
                    Uint32 p = wpal[y < ltop ? 1 : y >= dbot ? 2 : sbase][fl >= 0 ? fl : fog_q(zd, hh >> 16) >> 3][c];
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
   so only its foot and the part above the corn walls show. The side rows stand outside +-11.4 m, clear of the steering range. */
#define TCELL 4.0f
#define TFAR 44.0f
#define FFAR 30.0f
#define SCELL 2.4f       /* gravestones: cell length along the path, slots per cell, and how far they are drawn */
#define SSLOT 16
#define SFAR 42.0f
#define GCELL 38.0f      /* giant bare trees: one candidate per cell */
#define CRCELL 80.0f     /* tomb houses: one candidate per cell, drawn up to CRFAR metres */
#define CRFAR 70.0f
#define PRCELL 7.0f      /* grave props: open graves, mounds, slabs, lanterns */
#define RLCELL 1.8f      /* railing panels along the cemetery sides */
#define RLFAR 46.0f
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

/* ---- Smooth horizon objects and depth layers (0.23) ----
   The chapel, farmhouse and shed are shapes (rectangles, triangles, ellipses) rendered once at start with 4 x 4 samples per pixel
   into a coverage bitmap, then blended each frame: soft edges, a moonlit rim on the edges that face up and right (the moon),
   and the foot fades into the mist. Two ridge layers (low hills with tree tops) sit behind everything at the horizon, hazier the
   farther they are, and a few lone dead trees stand on the field's horizon. */
typedef struct { signed char t; float v[6]; } Shp;     /* t 0: rectangle x0 y0 x1 y1; 1: triangle x0 y0 x1 y1 x2 y2; 2: ellipse cx cy rx ry */
typedef struct { int w, h; unsigned char *a; } Sil;
static Sil sil_chapel, sil_farm, sil_shed;
static float sgn(float px, float py, float ax, float ay, float bx, float by) { return (px - bx) * (ay - by) - (ax - bx) * (py - by); }
static int shp_in(const Shp *s, int n, float x, float y) {
    for (int i = 0; i < n; i++) {
        const float *v = s[i].v;
        if (s[i].t == 0) { if (x >= v[0] && x < v[2] && y >= v[1] && y < v[3]) return 1; }
        else if (s[i].t == 1) {
            float d1 = sgn(x, y, v[0], v[1], v[2], v[3]), d2 = sgn(x, y, v[2], v[3], v[4], v[5]), d3 = sgn(x, y, v[4], v[5], v[0], v[1]);
            if (!((d1 < 0 || d2 < 0 || d3 < 0) && (d1 > 0 || d2 > 0 || d3 > 0))) return 1;
        } else { float a = (x - v[0]) / v[2], b = (y - v[1]) / v[3]; if (a * a + b * b < 1) return 1; }
    }
    return 0;
}
static void sil_make(Sil *sl, const Shp *s, int n, int w, int h) {
    sl->w = w; sl->h = h; sl->a = calloc((size_t)w * h, 1);
    if (!sl->a) return;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            int c = 0;
            for (int sy = 0; sy < 4; sy++) for (int sx = 0; sx < 4; sx++) c += shp_in(s, n, x + (sx + 0.5f) / 4, y + (sy + 0.5f) / 4);
            sl->a[y * w + x] = (unsigned char)(c * 255 / 16);
        }
}
static void build_sil(void) {
    static const Shp chapel[] = {                                   /* nave with a steep roof, square tower, spire and cross; 84 x 92 */
        {0, {6, 72, 52, 92}}, {1, {2, 72, 56, 72, 29, 50}}, {1, {2, 72, 56, 72, 29, 50}},
        {0, {54, 38, 68, 92}}, {1, {52, 38, 70, 38, 61, 8}}, {0, {60.2f, 0, 61.8f, 10}}, {0, {57.5f, 2.6f, 64.5f, 4.2f}},
        {0, {52, 80, 56, 92}}, {1, {50, 80, 58, 80, 54, 74}},       /* a low porch against the tower */
        {0, {9, 68, 11, 72}}, {0, {47, 68, 49, 72}}                 /* chimney stubs */
    };
    static const Shp farm[] = {                                     /* house, gable roof, chimney, silo with a dome; 92 x 60 */
        {0, {6, 38, 62, 60}}, {1, {2, 38, 66, 38, 34, 21}}, {0, {46, 22, 52, 38}},
        {0, {68, 26, 82, 60}}, {2, {75, 26, 7, 8}}, {0, {74, 13, 76, 19}},
        {0, {62, 46, 68, 60}}, {1, {60, 46, 70, 46, 65, 41}}         /* a lean-to between house and silo */
    };
    static const Shp shed[] = {                                     /* broken roof, a leaning post and a rail; 72 x 44 */
        {0, {4, 30, 44, 44}}, {1, {2, 30, 22, 14, 26, 30}}, {1, {22, 14, 46, 31, 26, 30}},
        {1, {50, 44, 53, 44, 51, 14}}, {0, {54, 34, 70, 36}}, {1, {63, 44, 66, 44, 65, 24}}
    };
    sil_make(&sil_chapel, chapel, (int)(sizeof chapel / sizeof *chapel), 84, 92);
    sil_make(&sil_farm, farm, (int)(sizeof farm / sizeof *farm), 92, 60);
    sil_make(&sil_shed, shed, (int)(sizeof shed / sizeof *shed), 72, 44);
}
static inline Uint32 lerp3(Uint32 c1, Uint32 c2, int k) {            /* k/256 of the way from c1 to c2 */
    return ((((c1 & 0xFF00FF) * (256 - k) + (c2 & 0xFF00FF) * k) >> 8) & 0xFF00FF) | ((((c1 & 0xFF00) * (256 - k) + (c2 & 0xFF00) * k) >> 8) & 0xFF00);
}
static void sil_draw(const Sil *sl, int x0, int y0, Uint32 body, Uint32 rim, Uint32 mc, int mrows) {
    if (!sl->a) return;
    for (int j = 0; j < sl->h; j++) {
        int y = y0 + j;
        if ((unsigned)y >= H) continue;
        int mk = j >= sl->h - mrows ? (j - (sl->h - mrows) + 1) * 205 / mrows : 0;     /* the foot sinks into the mist */
        Uint32 cb = mk ? lerp3(body, mc, mk) : body;
        const unsigned char *r = sl->a + j * sl->w, *ru = j ? r - sl->w : NULL;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        for (int i = 0; i < sl->w; i++) {
            int a = r[i], x = x0 + i;
            if (!a || (unsigned)x >= W) continue;
            Uint32 c = cb;
            if (!mk && ((ru ? ru[i] : 0) < 110 || (i + 1 < sl->w ? r[i + 1] : 0) < 110)) c = rim;      /* edge that faces the moon */
            mixpx(&p[flip ? W - 1 - x : x], c, a + (a >> 7));
        }
    }
}

#define RN 512
static short rtop[2][RN];                    /* ridge height above the horizon line, 1/16 pixel */
static Uint32 rcol[2][48], rrim[2];          /* colour by pixels above the horizon (fades into the fog at the bottom) */
static int rmax[2];
static void build_ridges(void) {
    static const int fq[8] = {1, 2, 3, 5, 8, 13, 22, 37};
    static const float am[8] = {1.0f, 0.8f, 0.55f, 0.4f, 0.28f, 0.16f, 0.09f, 0.05f};
    static const float dk[2] = {0.16f, 0.34f}, hb[2] = {20, 13}, ha[2] = {8, 7};
    for (int l = 0; l < 2; l++) {
        float ph[8];
        for (int k = 0; k < 8; k++) ph[k] = (hashu(900u + l * 77 + k) & 1023) / 1024.0f * 6.2832f;
        rmax[l] = 0;
        for (int x = 0; x < RN; x++) {
            float h = 0;
            for (int k = 0; k < 8; k++) h += am[k] * sinf(6.2832f * fq[k] * x / RN + ph[k]);
            h = hb[l] + ha[l] * h / 1.6f;
            if (l) h += (hashu((unsigned)(x / 2) + 5000u) % 4) * 0.9f;     /* tree tops on the nearer ridge */
            if (h < 4) h = 4;
            if (h > 46) h = 46;
            rtop[l][x] = (short)(h * 16);
            if ((int)h + 1 > rmax[l]) rmax[l] = (int)h + 1;
        }
        const int dr = 13, dg = 14, db = 23;
        for (int d = 0; d < 48; d++) {
            float k = dk[l] * ramp((float)d, 0, 11);
            rcol[l][d] = rgb(SKY[0] + (int)((dr - SKY[0]) * k), SKY[1] + (int)((dg - SKY[1]) * k), SKY[2] + (int)((db - SKY[2]) * k));
        }
        rrim[l] = rgb(SKY[0] + (int)((dr + 22 - SKY[0]) * dk[l]), SKY[1] + (int)((dg + 26 - SKY[1]) * dk[l]), SKY[2] + (int)((db + 40 - SKY[2]) * dk[l]));
    }
}
static void far_ridges(float camx) {
    for (int l = 0; l < 2; l++) {
        int base = (int)(camx * (l ? 1.6f : 0.8f)) & (RN - 1);
        for (int d = rmax[l]; d >= 0; d--) {
            int y = HOR - d;
            if (y < 0) continue;
            Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
            int i = flip ? W - 2 : 0, st = flip ? -2 : 2;
            for (int x = 0; x < W / 2; x++, i += st) {
                int t = rtop[l][(base + x) & (RN - 1)] - d * 16;
                if (t <= 0) continue;
                Uint32 c = t < 40 && d > 12 ? rrim[l] : rcol[l][d];
                if (t >= 16) p[i] = p[i + 1] = c;
                else { mixpx(&p[i], c, t * 16); mixpx(&p[i + 1], c, t * 16); }
            }
        }
    }
}
/* A few lone dead trees on the horizon of the field scenes (the masks are the far layer of the forest's treeline). */
static void far_lone(float camx, float w) {
    if (w <= 0.02f || !pmask[0][6] || !pmask[0][7]) return;
    int base = (int)(camx * 2.0f) & (FBW - 1), mw = plw[0], hgt = plh[0];
    for (int i = 0; i < 7; i++) {
        unsigned h = hashu(7000u + i * 31);
        if ((int)(h % 100) >= (int)(w * 100)) continue;
        const unsigned char *m = pmask[0][6 + (h >> 8) % 2];
        int xp = ((i * FBW / 7 + (int)((h >> 12) % 40)) - base) & (FBW - 1);
        int bot = HOR + 2 + (int)((h >> 20) % 5), top = bot - hgt - (int)((h >> 24) % 10);
        for (int rep = 0; rep < 2; rep++) {
            int x0 = xp - rep * FBW - mw / 2;
            if (x0 >= W / 2 || x0 + mw <= 0) continue;
            int xa = x0 < 0 ? -x0 : 0, xb = x0 + mw > W / 2 ? W / 2 - x0 : mw;
            for (int j = 0; j < hgt; j++) {
                int y = top + j;
                if (y < 0 || y >= H) continue;
                Uint32 c = frow[0][y];
                Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
                const unsigned char *mr = m + j * mw;
                for (int x = xa; x < xb; x++) {
                    if (!mr[x]) continue;
                    int col = x0 + x, i2 = flip ? W - 2 - col * 2 : col * 2;
                    p[i2] = p[i2 + 1] = c;
                }
            }
        }
    }
}

/* Graveyard horizon: two rows of small stones and crosses in the mist, and a chapel with a tower far behind them.
   Pure silhouettes in the layer colours of the treeline, so they cost a few hundred pixels. */
#define NFG 84
/* Crows: slow circles, flapping wings (field and graveyard). */
static void crows(float camx, int n, float alpha) {
    float t = g.time;
    Uint32 dk = rgb(16, 16, 26);
    for (int k = 0; k < n; k++) {
        int cx = W / 2 + (int)(230 * sinf(t * (0.10f + k * 0.017f) + k * 1.9f)) - (int)(camx * 3);
        int cy = 34 + k * 13 + (int)(14 * sinf(t * 0.31f + k * 2.3f));
        int up = ((int)(t * 7 + k * 3) & 3) < 2 ? 1 : 0;
        if (alpha < 0.5f && (k & 1)) continue;
        rect(cx - 2, cy + up, 2, 1, dk); rect(cx, cy + 1, 2, 1, dk); rect(cx + 2, cy + up, 2, 1, dk);
    }
}

/* The giant dead tree against the moon (0.28): built once into a mask, drawn as a silhouette whose edge facing the moon is lit.
   Its branches cross the moon disc, so the moon shows through the twigs. */
#define FTW 300
#define FTH 196
static unsigned char ftree[FTH][FTW];     /* 0 empty, 1 body, 2 lit edge */
static short ftx0[FTH], ftx1[FTH];
static int ftree_ok = 0;
static void ft_limb(float xa, float ya, float xb, float yb, float t0, float t1) {
    float ln = fabsf(xb - xa) > fabsf(yb - ya) ? fabsf(xb - xa) : fabsf(yb - ya);
    int n = (int)ln + 1;
    for (int i = 0; i <= n; i++) {
        float f = (float)i / n, th = t0 + (t1 - t0) * f;
        int x = (int)(xa + (xb - xa) * f), y = (int)(ya + (yb - ya) * f), w = (int)(th + 0.5f);
        if (w < 1) w = 1;
        for (int j = 0; j < w; j++) for (int k = 0; k < w; k++) {
            int px = x + k - w / 2, py = y + j - w / 2;
            if ((unsigned)px < FTW && (unsigned)py < FTH) ftree[py][px] = 1;
        }
    }
}
static void ft_branch(float x, float y, float a, float len, float th, int depth, unsigned seed) {
    float x2 = x + cosf(a) * len, y2 = y - sinf(a) * len;
    ft_limb(x, y, x2, y2, th, th * 0.7f);
    if (depth <= 0 || len < 3.5f) return;
    unsigned h = hashu(seed);
    int nb = 2 + (int)(h & 1);
    for (int i = 0; i < nb; i++) {
        float da = (((h >> (3 + i * 5)) & 31) / 31.0f - 0.5f) * 1.3f + (i - (nb - 1) * 0.5f) * 0.55f;
        ft_branch(x2, y2, a + da, len * (0.60f + ((h >> (11 + i * 3)) & 7) * 0.03f), th * 0.66f, depth - 1, h * 2654435761u + (unsigned)i * 977u + 1);
    }
}
static void build_ftree(void) {
    memset(ftree, 0, sizeof ftree);
    ft_limb(110, 195, 106, 150, 12, 8.5f); ft_limb(106, 150, 113, 112, 8.5f, 6.5f); ft_limb(113, 112, 108, 78, 6.5f, 4.5f); ft_limb(108, 78, 112, 58, 4.5f, 3);
    ft_branch(108, 78, 1.25f, 62, 4.2f, 5, 11);                   /* crown, reaching toward the moon */
    ft_branch(112, 58, 0.85f, 58, 3.2f, 5, 23);
    ft_branch(111, 114, 0.45f, 84, 5.0f, 5, 37);                  /* long limb to the right, across the moon */
    ft_branch(107, 100, 2.1f, 58, 4.0f, 5, 41);
    ft_branch(106, 150, 2.65f, 62, 4.6f, 5, 53);
    ft_branch(112, 140, 0.20f, 70, 4.4f, 5, 67);
    ft_branch(107, 128, 2.9f, 48, 3.4f, 4, 71);
    for (int y = 0; y < FTH; y++) {
        int a = FTW, b = 0;
        for (int x = 0; x < FTW; x++) {
            if (!ftree[y][x]) continue;
            int up = y == 0 || !ftree[y - 1][x], rt = x == FTW - 1 || !ftree[y][x + 1];
            if (up || rt) ftree[y][x] = 2;
            if (x < a) a = x;
            b = x + 1;
        }
        ftx0[y] = (short)a; ftx1[y] = (short)b;
    }
    ftree_ok = 1;
}
static void moon_tree(float camx, float bw) {
    if (!ftree_ok) build_ftree();
    int ox = 205 - (int)(camx * 4), oy = HOR - 4 - FTH;
    Uint32 body = rgb(SKY[0] + (int)((10 - SKY[0]) * bw * 0.95f), SKY[1] + (int)((11 - SKY[1]) * bw * 0.95f), SKY[2] + (int)((18 - SKY[2]) * bw * 0.95f));
    Uint32 rimc = rgb(SKY[0] + (int)((70 - SKY[0]) * bw * 0.55f), SKY[1] + (int)((80 - SKY[1]) * bw * 0.55f), SKY[2] + (int)((112 - SKY[2]) * bw * 0.55f));
    for (int j = 0; j < FTH; j++) {
        int y = oy + j;
        if ((unsigned)y >= H || ftx0[j] >= ftx1[j]) continue;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        for (int x = ftx0[j]; x < ftx1[j]; x++) {
            int v = ftree[j][x];
            if (!v) continue;
            int xx = ox + x;
            if ((unsigned)xx >= W) continue;
            p[flip ? W - 1 - xx : xx] = v == 2 && y < HOR - 30 ? rimc : body;
        }
    }
}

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
    /* the chapel: smooth silhouette (sil_chapel), a pale cold window */
    if (bw > 0.02f) { moon_tree(camx, bw); crows(camx, 7, bw); }
    int sx = 70 - (int)(camx * 5), gy = HOR - 10;
    Uint32 body = rgb(SKY[0] + (int)((13 - SKY[0]) * bw * 0.9f), SKY[1] + (int)((14 - SKY[1]) * bw * 0.9f), SKY[2] + (int)((24 - SKY[2]) * bw * 0.9f));
    Uint32 rimc = rgb(SKY[0] + (int)((62 - SKY[0]) * bw * 0.5f), SKY[1] + (int)((72 - SKY[1]) * bw * 0.5f), SKY[2] + (int)((106 - SKY[2]) * bw * 0.5f));
    sil_draw(&sil_chapel, sx - 6, gy - 92, body, rimc, rgb(SKY[0] + 18, SKY[1] + 20, SKY[2] + 26), 16);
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
    int foot = (int)footf, yb = foot > H ? H : foot;
    int ya = HOR + (int)((EYE - TT) * s);
    if (ya < 0) ya = 0;
    if (yb <= ya) return;
    int zd = fog_zd(z);
    Uint32 fogc = fog_at(cx);
    unsigned char d = zq(z);
    static Uint32 tb[16][12];                                       /* unfogged colours: [light 0-15][bark or moss index] */
    static int tb_ok = 0;
    if (!tb_ok) {
        tb_ok = 1;
        for (int k = 0; k < 16; k++) {
            float sh = 0.22f + 0.78f * k / 15.0f;
            for (int i = 0; i < 12; i++) {
                int c[3];
                for (int q = 0; q < 3; q++) c[q] = (int)(barkc[i][q] * sh);
                c[1] += (int)(7 * sh * sh * sh); c[2] += (int)(20 * sh * sh * sh);   /* cool moonlight on the lit side */
                tb[k][i] = rgb(c[0], c[1], c[2]);
            }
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
        unsigned fa = fog_q(zd, (int)(hm * 10)), keep = 256 - fa;
        Uint32 frb = (fogc & 0xFF00FF) * fa, fgn = (fogc & 0xFF00) * fa;
        Uint32 *row = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        int ms = hm < hmoss;
        for (int x = xa < 0 ? 0 : xa; x < xb && x < W; x++) {
            if (zb[y][x >> 1] < d) continue;
            int ti = ((x - xa) * inv) >> 16, e = brow[(ucol[ti] + uo) & 63], idx = e & 7;
            if (ms && (e & 8)) idx = 8 + (idx >> 1);
            int k = sl[ti] - ao;
            Uint32 p = tb[k < 0 ? 0 : k][idx];
            row[flip ? W - 1 - x : x] = ((((p & 0xFF00FF) * keep + frb) >> 8) & 0xFF00FF) | ((((p & 0xFF00) * keep + fgn) >> 8) & 0xFF00);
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
        Uint32 lc = tb[4][2];
        mixpx(&lc, fogc, fog_q(zd, (int)(hs[0] * 10)));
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
        for (int y = yc; y < yend; y++) {
            float fr = (float)(y - yc) / (yend - yc), tt = fr * 7, fx = tt - floorf(tt);
            float hw = cr * (0.04f + fr) * (0.5f + 0.5f * fx) * (0.8f + 0.4f * (hashu(h + (unsigned)y * 7) % 100) / 100.0f);
            int x0 = (int)(xc - hw), x1 = (int)(xc + hw) + 1;
            Uint32 c0 = rgb(11, 15, 14), c1 = rgb(19, 25, 22);
            int cf = fog_q(zd, (int)((HOR + EYE * s - y) / s * 10));
            mixpx(&c0, fogc, cf); mixpx(&c1, fogc, cf);
            for (int x = x0; x < x1; x++) put(x, y, x < xc - hw * 0.25f ? c1 : c0, d);
        }
    }
}

/* An uprooted tree caught part way down: a tapered log from (x, 0) to its tip, 40-64 degrees from upright, with the torn
   root plate at its foot. side: which side of the path it stands on. Most fall toward the path, so they hang over it. */
static void fallen_tree(float z, float dx, unsigned h, float side) {
    float s = F / z, ang = 0.70f + (h % 43) * 0.01f, len = 9.0f + (h >> 6) % 45 * 0.1f;
    float dir = (h >> 12) % 4 ? -side : side;
    float r0 = 0.30f + ((h >> 14) & 7) * 0.025f, r1 = r0 * 0.45f;
    float bx = W / 2 + dx * s, by = HOR + EYE * s;
    float ax = dir * sinf(ang), ay = -cosf(ang), L = len * s;          /* unit axis in screen space */
    int zd = fog_zd(z * 0.65f);                                    /* fogged less than standing trunks, so the slant reads */
    Uint32 fogc = fog_at(clampi((int)bx, 0, W - 1));
    unsigned char d = zq(z);
    int bv = (int)((h >> 17) % 3);
    float tx = bx + ax * L, ty = by + ay * L, R = r0 * s * 1.3f;
    int ya = (int)(ty - R), yb = (int)(by + R);
    if (ya < 0) ya = 0;
    if (yb > H) yb = H;
    if ((bx < tx ? bx : tx) - R >= W || (bx > tx ? bx : tx) + R <= 0) ya = yb;
    for (int y = ya; y < yb; y++) {
        float py = y + 0.5f - by, mid = bx + py * ax / ay, half = R / -ay;
        int xa = (int)(mid - half), xb = (int)(mid + half) + 1;
        if (xa < 0) xa = 0;
        if (xb > W) xb = W;
        if (xa >= xb) continue;
        float hm = (by - y) / s;
        int fa = fog_q(zd, (int)(hm * 10));
        Uint32 *row = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        for (int x = xa; x < xb; x++) {
            float px = x + 0.5f - bx, t = (px * ax + py * ay) / L;
            if (t < 0 || t > 1 || zb[y][x >> 1] < d) continue;
            float rad = (r0 + (r1 - r0) * t) * (1 + 0.6f * (t < 0.08f ? 1 - t / 0.08f : 0)) * s;
            float q = (px * -ay + py * ax) / rad;                      /* -1..1 across the log, + to the right */
            if (q < -1 || q > 1) continue;
            float sh = 0.14f + 0.62f * sqrtf(1 - q * q) * (0.8f + 0.3f * q) + (q > 0.7f ? (q - 0.7f) : 0);
            int e = bark[bv][(int)(t * len * 32) & (BKV - 1)][((int)((q * 0.5f + 0.5f) * 31) + (h >> 3)) & 63];
            const unsigned char *bc = barkc[e & 7];
            Uint32 c = rgb((int)(bc[0] * sh), (int)(bc[1] * sh + 5 * sh * sh), (int)(bc[2] * sh + 16 * sh * sh));
            mixpx(&c, fogc, fa);
            row[flip ? W - 1 - x : x] = c;
        }
    }
    Uint32 wood = rgb(16, 16, 22), soil = rgb(24, 20, 20);
    mixpx(&wood, fogc, fog_q(zd, 20));
    mixpx(&soil, fogc, fog_q(zd, 6));
    for (int b = 0; b < 7; b++) {                                      /* snapped branches along the upper half, and at the tip */
        unsigned q = hashu(h + (unsigned)b * 733);
        float t = b == 6 ? 0.99f : 0.35f + b * 0.1f, l = (0.7f + (q % 16) * 0.1f) * s;
        float a = atan2f(ay, ax) + (b & 1 ? 1.0f : -1.0f) * (0.45f + ((q >> 5) & 7) * 0.12f);
        float x0 = bx + ax * L * t, y0 = by + ay * L * t, x1 = x0 + cosf(a) * l, y1 = y0 + sinf(a) * l;
        limb(x0, y0, x1, y1, 0.11f * s, 0.05f * s, wood, d);
        limb(x1, y1, x1 + cosf(a + 0.6f) * l * 0.6f, y1 + sinf(a + 0.6f) * l * 0.6f, 0.05f * s, 0.02f * s, wood, d);
    }
    float pr = (0.9f + ((h >> 19) & 7) * 0.08f) * s, pcx = bx - dir * 0.25f * s;
    for (int y = (int)(by - pr); y <= (int)by + 2; y++) {             /* the lifted plate of roots and soil */
        float v = (by - y) / pr;
        if (v > 1 || y < 0 || y >= H) continue;
        float w = pr * 0.85f * sqrtf(1 - (v > 0 ? v * v : 0)) * (0.7f + (hashu(h + (unsigned)((v + 2) * 14)) % 100) * 0.004f);
        float c = pcx - dir * v * pr * 0.25f;
        for (int x = (int)(c - w); x <= (int)(c + w); x++) put(x, y, soil, d);
    }
    for (int k = 0; k < 9; k++) {
        unsigned q = hashu(h * 7 + (unsigned)k * 131);
        float a = 3.35f + k * 0.34f, l = pr * (0.9f + (q % 60) * 0.01f);
        float x1 = pcx + cosf(a) * l * 0.8f, y1 = by - pr * 0.3f + sinf(a) * l * 0.8f;
        limb(pcx, by - pr * 0.3f, x1, y1, 0.12f * s, 0.05f * s, wood, d);
        limb(x1, y1, x1 + cosf(a + ((q >> 8) & 1 ? 0.8f : -0.8f)) * l * 0.35f, y1 + sinf(a) * l * 0.35f, 0.05f * s, 0.02f * s, wood, d);
    }
}

/* Trunks on the running path, one candidate per PCELL, only where the forest is complete. Same answer for drawing,
   the player and the zombies. u: world distance, x: metres from the centre line. */
#define PCELL 2.0f
static float treef(float u);
static int path_tree(int c, float *u, float *x, unsigned *hh) {
    unsigned h = hashu((unsigned)c * 2657 + 4242);
    float tu = (c + 0.15f + (h >> 8) % 70 * 0.01f) * PCELL;
    if ((h >> 16) % 100 >= 65 || treef(tu) < 0.99f) return 0;
    *u = tu; *x = ((h >> 3) % 2041) * 0.01f - 10.2f; *hh = h >> 1;
    return 1;
}

/* Loose stalks, trunks, fence panels, zombies and the ammo box share one far-to-near list. */
#define STEP 0.9f        /* stalk spacing along a wall */
#define CFAR 10.0f
#define TALL 1.45f       /* stalk sprites are enlarged to stand as high as the walls */
/* Grave markers (0.28): frames of stones.zs picked by weight, so slabs are common, crosses fairly common, statues rare. */
static const unsigned char STW[24] = {5,5,5,5,4,4,4, 3,2,1,1,2,1, 2, 2,2, 4,4,4,2,2,2,3,4};
static int stone_frame(unsigned h) {
    int tot = 0, r;
    for (int i = 0; i < 24; i++) tot += STW[i];
    r = (int)(h % (unsigned)tot);
    for (int i = 0; i < 24; i++) { if (r < STW[i]) return i % stones.n; r -= STW[i]; }
    return 0;
}
static float stone_scale(int f, unsigned h) {
    if (f == 10 || f == 11 || f == 12 || f == 9 || f == 8) return 0.84f + (h % 3) * 0.06f;      /* statue, tomb, urn, obelisk, ring cross */
    if (f == 20) return 1.0f + (h % 3) * 0.1f;                                                  /* child's stone */
    return 0.85f + (h % 5) * 0.1f;
}
static void blob(int cx, int cy, int rx, int ry, Uint32 col, int amax, unsigned char depth);
/* Candle lantern: a warm halo, a bright core and a pool of light on the ground, flickering. */
static void lantern_glow(int cx, int foot, float s, float z, int id) {
    if (z > 55) return;
    float t = g.time, fl = 0.80f + 0.13f * sinf(t * 9.1f + id * 0.37f) + 0.07f * sinf(t * 23.0f + id), fd = 1.0f - z / 60.0f;
    int cy = foot - (int)(0.2f * s), rp = (int)(2.6f * s);
    unsigned char d = zq(z);
    blob(cx, foot, rp, (int)(rp * (EYE / (z + 2.0f)) * 0.9f) + 1, rgb(255, 150, 60), (int)(52 * fl * fd), d);
    blob(cx, cy, (int)(1.8f * s), (int)(1.5f * s), rgb(255, 160, 70), (int)(44 * fl * fd), d);
    blob(cx, cy, (int)(0.55f * s), (int)(0.5f * s), rgb(255, 200, 120), (int)(120 * fl * fd), d);
}

#define GVN 24
static struct { float u, x, trig; int id, on; } gv[GVN];   /* 0.33: graves with a zombie in them: world distance, world x, z at which it digs out, stone look */
static int gvi;
/* A grave: a fresh mound while the zombie sleeps, an open hole with a heap of earth once it has dug out. */
static void grave_site(int i, float z, float dx) {
    float s = F / z;
    int cx = W / 2 + (int)(dx * s), foot = HOR + (int)(EYE * s);
    unsigned char d = zq(z);
    if (gv[i].u - g.dist > gv[i].trig) {
        blob(cx, foot - (int)(0.10f * s), (int)(0.85f * s), (int)(0.30f * s) + 1, fogged(30, 25, 22, z), 245, d);
        blob(cx - (int)(0.10f * s), foot - (int)(0.22f * s), (int)(0.50f * s), (int)(0.11f * s) + 1, fogged(62, 55, 48, z), 140, d);
    } else {
        blob(cx, foot, (int)(1.0f * s), (int)(0.26f * s) + 1, fogged(36, 30, 26, z), 230, d);
        blob(cx, foot, (int)(0.70f * s), (int)(0.17f * s) + 1, fogged(4, 3, 3, z), 255, d);
        blob(cx + (int)(1.0f * s), foot - (int)(0.05f * s), (int)(0.55f * s), (int)(0.15f * s) + 1, fogged(30, 25, 22, z), 235, d);
    }
}

typedef struct { float z, x; int kind, id; } Item;   /* kind 0 stalk, 1 zombie, 2 ammo box, 3 trunk, 4 fence panel, 5 dead tree, 6 gravestone, 7 giant bare tree, 8 gate part, 12 tomb house, 13 grave prop (frame in id, mirror in bit 8),
   14 grass and posts, 15 hay roll, 16 tractor, 17 scarecrow, 18 falling tree, 19 grave */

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
/* Fog over the sky and the far scenery (0.27): full at the horizon, thinning upward, with a slowly moving uneven top.
   It is drawn after the far layers and before anything that stands nearer, which have their own fog by height. */
#define HAZE_TOP (HOR - 130)
static void horizon_fog(float camx) {
    if (!scene_ok) return;
    float t = g.time;
    for (int y = HAZE_TOP; y <= HOR + nfog; y++) {
        float base = y >= HOR ? 232 : 232 * expf(-(HOR - y) / (F * 0.115f * (0.6f + 0.4f * fog_dm))) * ramp((float)y, HAZE_TOP, HAZE_TOP + 60.0f);
        if (base < 3) continue;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        float rough = y >= HOR ? 0 : ramp((float)(HOR - y), 0, 24);       /* the noise fades out at the horizon line itself */
        int prev = 0;
        for (int x = 0; x <= W; x += 16) {
            int nv = mist_at(x * 0.018f + camx * 0.12f + t * 0.35f, y * 0.055f) - 128;
            int cur = clampi((int)(base * (1 + rough * nv / 90.0f)), 0, 244);
            if (x) {
                Uint32 fc = fog_at(x - 8);
                for (int q = 0; q < 16; q += 2) {
                    int a = prev + (cur - prev) * q / 16, i = flip ? W - 2 - (x - 16 + q) : x - 16 + q;
                    if (a < 3) continue;
                    mixpx(&p[i], fc, a); mixpx(&p[i + 1], fc, a);
                }
            }
            prev = cur;
        }
    }
}

/* The moon's light in the ground fog: the ground palettes end at the plain fog colour, this adds the glow by column. */
static void ground_glow(void) {
    if (!scene_ok) return;
    Uint32 base = rgb(SKY[0], SKY[1], SKY[2]);
    for (int y = HOR + nfog + 1; y < H; y++) {
        int a = fog_q(fog_zd(EYE * F / (y - HOR)), 0);
        if (a < 24) break;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        for (int x = 0; x < W; x += 8) {
            Uint32 g2 = fcol[x >> 3] - base;                  /* every channel of fcol is at least that of base */
            Uint32 add = scale3(g2, a);
            if (!add) continue;
            Uint32 *q = p + (flip ? W - 8 - x : x);
            for (int k = 0; k < 8; k++) q[k] += add;
        }
    }
}

/* Fog clumps (0.27): soft ragged shapes standing on the ground at real distances, sorted with everything else, so
   zombies, trunks and stones can be in front of one, inside it or behind it. */
#define PUFFC 3.5f
#define PUFF_FAR 30.0f
#define PW 128
#define PH 64
#define NPUFF 6
static unsigned char puffa[NPUFF][PH][PW];
static void build_puffs(void) {
    for (int v = 0; v < NPUFF; v++)
        for (int y = 0; y < PH; y++)
            for (int x = 0; x < PW; x++) {
                float dx = (x - 63.5f) / 64.0f, dy = y < 40 ? (40 - y) / 40.0f : (y - 40) / 24.0f;
                float f = 1 - dx * dx - dy * dy;
                if (f <= 0) { puffa[v][y][x] = 0; continue; }
                float nz = 0.55f * vnoise(x / 24.0f, y / 14.0f, 64, 64, 501 + v * 7) + 0.3f * vnoise(x / 11.0f, y / 7.0f, 64, 64, 502 + v * 7)
                         + 0.15f * vnoise(x / 5.0f, y / 4.0f, 64, 64, 503 + v * 7);
                float a = f * sqrtf(f) * ramp(nz, 0.22f, 0.78f) * 1.35f;
                puffa[v][y][x] = (unsigned char)clampi((int)(a * 255), 0, 255);
            }
}
static void puff(float z, float dx, unsigned h) {
    float s = F / z, rx = 1.6f + (h % 100) * 0.018f, top = 0.8f + ((h >> 7) % 100) * 0.011f;
    float cf = cornf(g.dist + z), gm = gmistf(g.dist + z);
    float wx = dx + g.camx;
    float str = (185 + 40 * gm - 75 * cf) * ramp(z, 2.5f, 7) * (1 - ramp(z, PUFF_FAR - 8, PUFF_FAR)) * ramp(14 - fabsf(wx), 0, 3);
    if (str < 4) return;
    int cx = W / 2 + (int)(dx * s), w = (int)(2 * rx * s), hgt = (int)((top + 0.25f) * s);
    int x0 = cx - w / 2, y0 = HOR + (int)((EYE - top) * s);
    if (w < 4 || hgt < 4) return;
    int near = (int)(256 * (1 - ramp(z, 6, 24)));
    Uint32 fc = fog_at(cx) + scale3(0x0E1118, near);          /* near clumps catch a little more light */
    unsigned char d = zq(z);
    int sx = (PW << 16) / w, sy = (PH << 16) / hgt, amax = (int)str, mir = (h >> 3) & 1;
    const unsigned char (*src)[PW] = puffa[(h >> 11) % NPUFF];
    int xa = x0 < 0 ? -x0 & ~1 : 0, ya = y0 < 0 ? -y0 & ~1 : 0;
    for (int y = ya; y < hgt && y0 + y < H - 1; y += 2) {
        const unsigned char *row = src[(y * sy) >> 16];
        int yy = y0 + y;
        Uint32 *a0 = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - yy : yy) * buf->pitch);
        Uint32 *a1 = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 2 - yy : yy + 1) * buf->pitch);
        for (int x = xa; x < w && x0 + x < W - 1; x += 2) {
            int col = x0 + x, tx = (x * sx) >> 16;
            if (col < 0) continue;
            int a = row[mir ? PW - 1 - tx : tx] * amax >> 8;
            if (a < 3 || zb[yy][col >> 1] < d) continue;
            int i = flip ? W - 2 - col : col;
            mixpx(&a0[i], fc, a); mixpx(&a0[i + 1], fc, a); mixpx(&a1[i], fc, a); mixpx(&a1[i + 1], fc, a);
        }
    }
}

/* Far details: crows over the field, and a lit farmhouse or a ruined shed on the horizon. Both belong to the field scenes. */
static void far_details(float camx) {
    float fld = cornf(g.dist + 60);
    if (fld < 0.5f) return;
    float t = g.time;
    crows(camx, 5, 1.0f);
    float cyc = BLOCK * (sc_n < 2 ? 2 : sc_n);
    int seg = (int)floorf(g.dist / cyc), off = (int)(g.dist - seg * cyc);
    float vis = ramp((float)off, 60, 140) * (1 - ramp((float)off, 380, 470)) * fld;
    if (vis <= 0.02f) return;
    int sx = 236 - (int)(camx * 5) + (seg & 1 ? 120 : 0), gy = HOR - 26;
    Uint32 body = rgb(SKY[0] + (int)((14 - SKY[0]) * vis * 0.92f), SKY[1] + (int)((14 - SKY[1]) * vis * 0.92f), SKY[2] + (int)((22 - SKY[2]) * vis * 0.92f));
    Uint32 rimc = rgb(SKY[0] + (int)((62 - SKY[0]) * vis * 0.5f), SKY[1] + (int)((72 - SKY[1]) * vis * 0.5f), SKY[2] + (int)((106 - SKY[2]) * vis * 0.5f));
    Uint32 mcc = rgb(SKY[0] + 18, SKY[1] + 20, SKY[2] + 26);
    if (!(seg & 1)) {                                               /* farmhouse with chimney and a silo */
        sil_draw(&sil_farm, sx - 6, gy - 60, body, rimc, mcc, 14);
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
    } else {                                                        /* ruined shed: broken roof, leaning post */
        sil_draw(&sil_shed, sx - 4, gy - 44, body, rimc, mcc, 12);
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

/* ---- Airdrop crate with a burning green flare (0.24) ----
   A crate lies on the path, a flare burns on it. The flare shows from far away: a green glow, sparks and a smoke column
   that rises above the corn walls. Near the crate there is a green pool of light on the ground (L1 switches off the smoke
   and the pool; the crate, glow and sparks stay, as they are how the player finds it). */
#define BOX_VIS 100.0f                         /* the glow and smoke can be seen from this far */
#define BOX_FAR 60.0f                          /* a new crate appears this far ahead (plus up to 20 m) */
static unsigned char blob_lut[64];
static void build_blob(void) {
    for (int i = 0; i < 64; i++) { float t = 1 - i / 64.0f; blob_lut[i] = (unsigned char)(255 * t * t); }
}
/* The pixel at logical (x, y), whatever the flip. */
static inline Uint32 *pxp(int x, int y) {
    return (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch) + (flip ? W - 1 - x : x);
}
/* A soft ellipse of colour col, strongest (amax/256) in the middle, fading to nothing at the edge. Works on pixel pairs,
   and not where a nearer corn wall stands (zb). */
static void blob(int cx, int cy, int rx, int ry, Uint32 col, int amax, unsigned char depth) {
    if (rx < 1) rx = 1;
    if (ry < 1) ry = 1;
    if (amax < 4) return;
    int y0 = cy - ry < 0 ? 0 : cy - ry, y1 = cy + ry >= H ? H - 1 : cy + ry;
    int x0 = (cx - rx < 0 ? 0 : cx - rx) & ~1, x1 = cx + rx >= W ? W - 2 : cx + rx;
    float ix = 64.0f / ((float)rx * rx), iy = 64.0f / ((float)ry * ry);
    for (int y = y0; y <= y1; y++) {
        float ty = (float)(y - cy) * (y - cy) * iy;
        if (ty >= 64) continue;
        for (int x = x0; x <= x1 && x + 1 < W; x += 2) {
            if (zb[y][x >> 1] < depth) continue;
            float t = ((float)(x + 1 - cx) * (x + 1 - cx)) * ix + ty;
            if (t >= 64) continue;
            int a = blob_lut[(int)t] * amax >> 8;
            if (a < 2) continue;
            mixpx(pxp(x, y), col, a); mixpx(pxp(x + 1, y), col, a);
        }
    }
}

static int trunk_at(float x, float u) {        /* a path trunk within about a metre of this spot? */
    for (int c = (int)floorf(u / PCELL) - 1; c <= (int)floorf(u / PCELL) + 1; c++) {
        float tu, tx; unsigned h;
        if (path_tree(c, &tu, &tx, &h) && fabsf(tu - u) < 1.2f && fabsf(tx - x) < 1.0f) return 1;
    }
    return 0;
}

static void ammobox(float camx) {
    float z = g.boxz, s = F / z, t = g.time;
    int cx = W / 2 + (int)((g.boxx - camx) * s), foot = HOR + (int)(EYE * s);
    unsigned char dq = zq(z);
    float fl = 0.82f + 0.10f * sinf(t * 31) + 0.08f * sinf(t * 13.7f + 1);         /* the flare flickers */
    if (fx && z > 2.0f) {                                   /* green light on the ground around the crate */
        const float RL = 3.4f;
        int ya = HOR + (int)(EYE * F / (z + RL)), yb = z - RL > 0.6f ? HOR + (int)(EYE * F / (z - RL)) : H + 60;
        float near = z < 6 ? (z - 2.0f) / 4.0f : 1;
        blob(cx, (ya + yb) / 2, (int)(RL * s), (yb - ya) / 2, rgb(40, 215, 75), (int)(62 * fl * near), dq);
    }
    if (z < FAR_Z) {
        int fk = 140;                                       /* lit by its own flare, so it fogs less than the rest */
        Uint32 fogc = fog_at(cx);
        if (crate_ok) {
            sprite(&crate, 2, cx + (int)(g.boxside * 1.45f * s), foot, s, z, fk, fogc, dq, g.boxside < 0);
            shadow(cx, foot, s, 0.62f, z);
            sprite(&crate, g.gun ? 0 : 1, cx, foot, s, z, fk, fogc, dq, 0);
        } else {
            rect(cx - (int)(0.3f * s), foot - (int)(0.7f * s), (int)(0.6f * s), (int)(0.35f * s), fogged(190, 150, 40, z));
            rect(cx - (int)(0.3f * s), foot - (int)(0.32f * s), (int)(0.6f * s), (int)(0.08f * s), fogged(60, 45, 20, z));
        }
    }
    float tipx = 0.10f, tiph = 0.74f;                       /* the flare stick on the open crate */
    int gx = cx + (int)(tipx * s), gy = foot - (int)(tiph * s);
    if (fx) {                                               /* smoke: puffs rise, widen and fade, drifting to the right */
        float far = z > 30 ? 1 - 0.4f * (z - 30 > 60 ? 1 : (z - 30) / 60) : 1;
        float near = z < 6 ? (z - 2.5f) / 3.5f : 1;
        if (near < 0) near = 0;
        float hmax = 12.0f - 6.5f * treef(g.dist + z);       /* under the forest canopy the column stops lower */
        for (int k = 0; k < 18; k++) {
            float p = fmodf(t * 0.09f + k / 18.0f, 1);
            float h = tiph + 0.2f + p * hmax, env = (p * 7 > 1 ? 1 : p * 7) * powf(1 - p, 1.2f);
            float r = 0.30f + 0.10f * h;
            float xo = tipx + 0.05f * h + 0.30f * sinf(t * 0.7f + h * 0.55f + g.boxx) * h / 12.0f;
            int pcx = cx + (int)(xo * s), pcy = foot - (int)(h * s), pr = (int)(r * s);
            if (pcy + pr < 0 || pcy - pr >= H || pr < 1) continue;
            if (pr > 70) pr = 70;
            int a = (int)(120 * env * far * near);
            blob(pcx, pcy, (int)(pr * 0.8f), pr, rgb(165 - k * 5, 250 - k * 5, 190 - k * 4), a, dq);
        }
    }
    int hr = (int)(0.32f * s * fl);                          /* halo and white-hot core */
    if (hr < 8) hr = 8;
    if (hr > 80) hr = 80;
    blob(gx, gy, hr * 3, hr * 3 > 120 ? 120 : hr * 3, rgb(50, 255, 90), (int)(46 * fl), dq);   /* wide bloom */
    blob(gx, gy, hr, hr, rgb(60, 255, 100), (int)(170 * fl), dq);
    if (z < 40) {                                            /* the stick itself */
        int sw = (int)(0.03f * s) < 1 ? 1 : (int)(0.03f * s);
        rect(gx - sw / 2, gy, sw, (int)(0.18f * s), rgb(96, 36, 30));
    }
    int cr = (int)(0.10f * s) < 2 ? 2 : (int)(0.10f * s);
    if (cr > 20) cr = 20;
    blob(gx, gy, cr, cr, rgb(235, 255, 225), 256, dq);
    for (int i = 0; i < 7 && z > 3; i++) {                   /* sparks */
        float p = fmodf(t * 0.9f + i * 0.143f, 1), h = tiph + 2.4f * p;
        float xo = tipx + 0.45f * sinf(i * 5.1f + p * 3) * p;
        int sz = (int)(0.025f * s) < 1 ? 1 : (int)(0.025f * s), a = (int)((1 - p) * 255);
        rect(cx + (int)(xo * s), foot - (int)(h * s), sz, sz, rgb(190 * a >> 8, 255 * a >> 8, 120 * a >> 8));
    }
}

static unsigned tractor_spot(int c, float *u, float *sd) {
    unsigned h = hashu((unsigned)c * 9277 + 61);
    *u = c * TRCELL + 34.0f + (h >> 8) % 20; *sd = c == 0 || ((h >> 3) & 1) ? 1.0f : -1.0f;
    return h;
}
static int tractor_near(float u, int side) {
    float tu, sd;
    tractor_spot((int)(u / TRCELL), &tu, &sd);
    return tractor_ok && (int)sd == side && fabsf(u - tu) < 7.0f;
}
static void world(float camx) {
    static Item it[600];
    int n = 0;
    for (int i = 0; i < ZN; i++) if (g.zed[i].hp <= 0 || g.zed[i].st != 1) it[n++] = (Item){g.zed[i].z, 0, 1, i};   /* a buried one shows as its grave only */
    for (int i = 0; i < GVN; i++) {                       /* the graves zombies come out of (and the stone behind each) */
        if (!gv[i].on) continue;
        float z = gv[i].u - g.dist, dx = gv[i].x - camx;
        if (z < 1.0f) { gv[i].on = 0; continue; }
        if (z > FAR_Z + 3 || fabsf(dx) > 0.85f * z + 2.5f || n >= 540) continue;
        it[n++] = (Item){z + 0.05f, dx, 19, i};
        it[n++] = (Item){z + 0.9f, dx + 0.05f, 6, gv[i].id};
    }
    if (g.boxz < BOX_VIS) it[n++] = (Item){g.boxz, 0, 2, 0};
    if (fx) {                                             /* fog clumps, fixed along the path, drifting sideways */
        int c0 = (int)floorf(g.dist / PUFFC), c1 = (int)floorf((g.dist + PUFF_FAR) / PUFFC);
        for (int c = c0; c <= c1; c++)
            for (int j = 0; j < 3; j++) {
                unsigned h = hashu((unsigned)c * 2657 + j * 911 + 4242);
                if ((h >> 5) % 100 >= 70) continue;
                float u = (c + (j + (h >> 8) % 100 * 0.01f) / 3.0f) * PUFFC, z = u - g.dist;
                float wx = fmodf((h >> 16) % 2800 * 0.01f + g.time * (0.25f + (h & 7) * 0.04f), 28.0f) - 14.0f;
                if (z < 2.5f || z > PUFF_FAR || n >= 60 || fabsf(wx - camx) > 0.85f * z + 3.5f) continue;
                it[n++] = (Item){z, wx - camx, 11, (int)(h >> 1)};
            }
    }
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
    if (grass_ok && pylon_ok) {
        for (int c = (int)floorf(g.dist / GRCELL); veg && c <= (int)floorf((g.dist + GRFAR) / GRCELL); c++)
            for (int j = 0; j < 9; j++) {
                unsigned h = hashu((unsigned)c * 6151 + j * 433 + 17);
                if (veg == 1 && (j & 1)) continue;
                float u = (c + (h >> 8) % 100 * 0.01f) * GRCELL, z = u - g.dist;
                float wx = (j - 4) * 2.9f + (h >> 16) % 290 * 0.01f - 1.45f, dx = wx - camx;
                if (z < 1.3f || z > GRFAR || n >= 300 || fabsf(dx) > 0.85f * z + 1.2f || (h >> 4) % 100 >= (unsigned)(pylonf(u) * 80)) continue;
                it[n++] = (Item){z, dx, 14, (int)(((h >> 20) % 6) | ((h & 1) << 8))};
            }
        for (int c = (int)floorf(g.dist / 4.0f); c <= (int)floorf((g.dist + BFAR) / 4.0f); c++)
            for (int sd = -1; sd <= 1; sd += 2) {
                unsigned h = hashu((unsigned)(c * 2 + (sd > 0)) * 7351 + 3);
                float u = c * 4.0f, z = u - g.dist;
                if (z < 1.2f || pylonf(u) < 0.5f) continue;
                float dx = sd * 12.0f - camx;                     /* leaning fence posts */
                if ((h >> 8) % 100 < 80 && z < 45 && fabsf(dx) <= 0.85f * z + 1 && n < 420) it[n++] = (Item){z, dx, 14, 8 + (int)((h >> 3) & 1)};
                dx = sd * (12.8f + (h >> 16) % 90 * 0.1f) - camx;  /* round bales beyond the posts */
                if ((h >> 4) % 100 < 34 && !tractor_near(u, sd) && fabsf(dx) <= 0.85f * z + 2.5f && n < 440) {
                    if (bales_ok) it[n++] = (Item){z, dx + sd * 0.9f, 15, (int)((h >> 5) & 1) | (int)(((h >> 1) & 1) << 8)};
                    else it[n++] = (Item){z, dx, 14, (int)((6 + ((h >> 5) & 1)) | (((h >> 1) & 1) << 8))};
                }
            }
    }
    for (int c = (int)floorf(g.dist / TRCELL) - 1; tractor_ok && pylon_ok && c <= (int)floorf((g.dist + BFAR) / TRCELL); c++) {
        if (c < 0) continue;
        float u, sd; unsigned h = tractor_spot(c, &u, &sd);         /* parked past the posts */
        float z = u - g.dist;
        float dx = sd * (13.0f + (h >> 16) % 10 * 0.1f) - camx;
        if (z < 1.5f || z > BFAR || pylonf(u) < 0.9f || fabsf(dx) > 0.85f * z + 3 || n >= 590) continue;
        it[n++] = (Item){z, dx, 16, (int)((h >> 5) & 1) | (sd > 0 ? 0x100 : 0)};
    }
    for (int c = (int)floorf(g.dist / SCCELL); scare_ok && c <= (int)floorf((g.dist + TFAR) / SCCELL); c++) {
        unsigned h = hashu((unsigned)c * 5413 + 29);                /* up on a pole inside one of the four nearest corn walls */
        float u = (c + 0.2f + (h >> 8) % 60 * 0.01f) * SCCELL, z = u - g.dist;
        if (z < 1.2f || z > TFAR || cornf(u) < 0.99f) continue;
        static const float wx[4] = {-2.5f, 2.5f, -2.5f, 7.5f};
        float dx = wx[(h >> 3) & 3] - camx;
        if (fabsf(dx) > 0.85f * z + 2 || n >= 595) continue;
        it[n++] = (Item){z, dx, 17, (int)((h >> 5) & 1)};
    }
    for (int c = (int)floorf(g.dist / FTCELL); veg && sc_n > 1 && c <= (int)floorf((g.dist + TFAR) / FTCELL); c++) {
        unsigned h = hashu((unsigned)c * 6803 + 911);               /* uprooted trees, well to the side of the path */
        float u = (c + (h >> 8) % 70 * 0.01f) * FTCELL, z = u - g.dist;
        if (z < 1.5f || z > TFAR || (h >> 16) % 100 >= (unsigned)(treef(u) * 90) || n >= 598) continue;
        float sd = (h >> 3) & 1 ? 1.0f : -1.0f;
        float dx = sd * (11.2f + (h >> 24) % 26 * 0.1f) - camx;
        if (fabsf(dx) > 0.8f * z + 9.0f) continue;
        it[n++] = (Item){z, dx, 18, (int)((h >> 1) & 0x7FFFFF) | (sd > 0 ? 0x800000 : 0)};
    }
    if (veg && sc_n > 1) {
        int c0 = (int)floorf(g.dist / TCELL), c1 = (int)floorf((g.dist + TFAR) / TCELL);
        for (int c = c0; c <= c1; c++)
            for (int side = 0; side < 2; side++)
                for (int j = 0; j < 2; j++) {
                    unsigned h = hashu((unsigned)c * 977 + side * 131 + j * 7919 + 12345);
                    float u = (c + (h >> 8) % 100 * 0.01f) * TCELL, z = u - g.dist;
                    if (z < 0.8f || z > TFAR || n >= 240) continue;
                    float tf = treef(u), gf = gravef(u), rest = 1 - tf - gf - pylonf(u);
                    if (rest < 0) rest = 0;
                    int chance = (int)(tf * 55 + gf * 7 + rest * 3.0f);              /* a few dead trees stand over the corn and the graves too */
                    if ((h >> 16) % 100 >= (unsigned)chance) continue;
                    float dx = (side ? 1 : -1) * (XLIM + 1.4f + (h >> 24) * 0.03f + ((h >> 13) % 6 == 0 ? 1.4f : 0)) - camx;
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
                float dx = (j & 1 ? 1 : -1) * (14.0f + (h >> 24) * 0.035f) - camx;
                if (fabsf(dx) <= 0.8f * z + 1.5f) it[n++] = (Item){z, dx, 3, (int)(h >> 1)};
            }
            for (int j = 0; brush_ok && j < 12; j++) {         /* undergrowth: low ferns and shrubs, logs only off the path */
                unsigned h = hashu((unsigned)c * 3571 + j * 977 + 7);
                float u = (c + (h >> 8) % 100 * 0.01f) * TCELL, z = u - g.dist;
                if (z < 1.0f || z > 30 || n >= 470 || (h >> 16) % 100 >= (unsigned)(treef(u) * 75)) continue;
                float wx = ((h >> 4) % 3001) * 0.01f - 15.0f;
                int fr = (h >> 20) % 10;
                if (fabsf(wx) > 11.2f && (h >> 27) % 4 == 0) fr = 10 + (h >> 29) % 2;
                if (fabsf(wx - camx) <= 0.85f * z + 1.2f) it[n++] = (Item){z, wx - camx, 10, fr | (int)((h >> 2) & 0x100)};
            }
        }
        if (fence_ok) {                                       /* one long unbroken fence, 3 m before the forest and FENCE_EXIT m before its end */
            float fu;
            if (next_fence(g.dist + 0.6f, &fu)) {
                float z = fu - g.dist;
                if (z < FFAR)
                    for (int i = -26; i <= 26; i++) {
                        unsigned h = hashu((unsigned)((int)fu * 53 + i + 900));
                        float dx = i * 1.6f - camx;
                        if (fabsf(dx) > 0.8f * z + 1.5f || n >= 460) continue;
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
                    for (int i = -12; i <= 12; i++) {
                        unsigned h = hashu((unsigned)(k * 59 + i + 700));
                        float dx = i * 1.6f - camx;
                        if ((i >= -1 && i <= 1) || h % 100 < 8 || fabsf(dx) > 0.8f * z + 1.5f || n >= 460) continue;
                        it[n++] = (Item){z, dx, 8, (int)(h >> 8) % 10};
                    }
                    for (int sd = -1; sd <= 1; sd += 2) {
                        float dx = sd * 2.4f - camx;
                        if (fabsf(dx) <= 0.8f * z + 1.5f && n < 464) it[n++] = (Item){z, dx, 8, sd < 0 ? 10 : 11};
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
                    if (z < 1.2f || z > SFAR || n >= 440) continue;
                    float wx = ((h >> 3) & 1 ? 1 : -1) * (2.3f + ((h >> 12) & 1023) * (12.7f / 1023.0f));
                    float dx = wx - camx;
                    if (fabsf(dx) > 0.85f * z + 1.5f) continue;
                    it[n++] = (Item){z, dx, 6, (int)(h >> 12)};
                }
            }
            int q0 = (int)floorf(g.dist / GCELL), q1 = (int)floorf((g.dist + TFAR) / GCELL);
            for (int c = q0; c <= q1; c++) {                  /* now and then a huge bare tree beside the path: the landmark of the scene */
                unsigned h = hashu((unsigned)c * 4099 + 31337);
                float u = (c + ((h >> 16) % 100) * 0.01f) * GCELL, z = u - g.dist;
                if ((h >> 8) % 100 >= (unsigned)(gravef(u) * 85) || z < 1.5f || z > TFAR || n >= 440) continue;
                float dx = ((h >> 3) & 1 ? 1 : -1) * (11.5f + ((h >> 24) % 40) * 0.1f) - camx;
                if (fabsf(dx) > 0.8f * z + 6.0f) continue;
                it[n++] = (Item){z, dx, 7, (int)(h >> 1)};
            }
            if (crypt_ok) {                                   /* now and then a tomb house well off the path */
                int k0 = (int)floorf(g.dist / CRCELL), k1 = (int)floorf((g.dist + CRFAR) / CRCELL);
                for (int c = k0; c <= k1; c++) {
                    unsigned h = hashu((unsigned)c * 7717 + 99);
                    float u = (c + ((h >> 16) % 100) * 0.01f) * CRCELL, z = u - g.dist;
                    if ((h >> 8) % 100 >= (unsigned)(gravef(u) * 62) || z < 4 || z > CRFAR || n >= 520) continue;
                    float dx = ((h >> 3) & 1 ? 1 : -1) * (9.8f + ((h >> 24) % 20) * 0.1f) - camx;
                    if (fabsf(dx) > 0.85f * z + 4.0f) continue;
                    it[n++] = (Item){z, dx, 12, (int)(h >> 4)};
                }
            }
            if (props_ok) {                                   /* open graves, fresh mounds, slabs with dead flowers, lanterns */
                int k0 = (int)floorf(g.dist / PRCELL), k1 = (int)floorf((g.dist + SFAR) / PRCELL);
                for (int c = k0; c <= k1; c++) {
                    unsigned h = hashu((unsigned)c * 3331 + 4141);
                    float u = (c + ((h >> 4) % 100) * 0.01f) * PRCELL, z = u - g.dist, gf = gravef(u);
                    unsigned roll = (h >> 8) % 100;
                    int fr = roll < 11 * gf ? 0 : roll < 26 * gf ? 1 : roll < 42 * gf ? 2 : roll < 50 * gf ? 3 : -1;
                    if (fr < 0 || z < 2.0f || z > SFAR || n >= 520) continue;
                    float dx = ((h >> 3) & 1 ? 1 : -1) * (3.4f + ((h >> 16) % 100) * 0.068f) - camx;
                    if (fabsf(dx) > 0.85f * z + 2.0f) continue;
                    it[n++] = (Item){z, dx, 13, fr | (((h >> 25) & 1) << 8)};
                }
                int r0 = (int)floorf(g.dist / RLCELL), r1 = (int)floorf((g.dist + RLFAR) / RLCELL);
                for (int c = r0; c <= r1; c++)                /* a broken iron railing along both sides of the cemetery */
                    for (int sd = -1; sd <= 1; sd += 2) {
                        unsigned h = hashu((unsigned)(c * 2 + (sd > 0)) * 9161 + 55);
                        float u = (c + 0.5f) * RLCELL, z = u - g.dist;
                        if ((h >> 8) % 100 >= (unsigned)(gravef(u) * 70) || z < 6 || z > RLFAR || n >= 540) continue;
                        float dx = sd * 17.0f - camx;
                        if (fabsf(dx) > 0.85f * z + 2.0f) continue;
                        it[n++] = (Item){z, dx, 13, ((h >> 12) % 100 < 70 ? 4 : 5) | (((h >> 20) & 1) << 8)};
                    }
            }
        }
    }
    qsort(it, n, sizeof *it, item_cmp);
    for (int i = 0; i < n; i++) {
        if (it[i].kind == 11) puff(it[i].z, it[i].x, (unsigned)it[i].id);
        else if (it[i].kind == 1) zombie(&g.zed[it[i].id], camx);
        else if (it[i].kind == 2) ammobox(camx);
        else if (it[i].kind == 3 || it[i].kind == 5) { force_dead = it[i].kind == 5; trunk(it[i].z, it[i].x, (unsigned)it[i].id); force_dead = 0; }
        else if (it[i].kind == 9) { force_slim = 1; trunk(it[i].z, it[i].x, (unsigned)it[i].id); force_slim = 0; }
        else if (it[i].kind == 10) {
            float z = it[i].z, s = F / z;
            int fr = it[i].id & 255, foot = HOR + (int)(EYE * s);
            sprite(&brush, fr, W / 2 + (int)(it[i].x * s), foot, s * (fr < 10 ? 1.0f : 1.4f), z, 256, fog_at(W / 2 + (int)(it[i].x * s)), zq(z), it[i].id >> 8);
        }
        else if (it[i].kind == 14) {
            float z = it[i].z, s = F / z;
            int fr = it[i].id & 255, cx = W / 2 + (int)(it[i].x * s);
            sprite(&grass, fr, cx, HOR + (int)(EYE * s), s, z, fr < 6 ? 256 : 120, fog_at(cx), zq(z), it[i].id >> 8);
        }
        else if (it[i].kind >= 15 && it[i].kind <= 17) {
            float z = it[i].z, s = F / z;
            int cx = W / 2 + (int)(it[i].x * s), k = it[i].kind;
            const Sprite *sp = k == 15 ? &bales : k == 16 ? &tractor : &scare;
            sprite(sp, (it[i].id & 255) % sp->n, cx, HOR + (int)(EYE * s), s * (k == 16 ? 1.15f : 1.0f), z, k == 17 ? 110 : k == 16 ? 90 : 130, fog_at(cx), zq(z), it[i].id >> 8);
        }
        else if (it[i].kind == 19) grave_site(it[i].id, it[i].z, it[i].x);
        else if (it[i].kind == 18) fallen_tree(it[i].z, it[i].x, (unsigned)it[i].id, it[i].id & 0x800000 ? 1.0f : -1.0f);
        else if (it[i].kind == 7) { force_dead = force_giant = 1; trunk(it[i].z, it[i].x, (unsigned)it[i].id); force_dead = force_giant = 0; }
        else if (it[i].kind == 6) {
            float z = it[i].z, s = F / z;
            int foot = HOR + (int)(EYE * s);
            unsigned hh = (unsigned)it[i].id * 2654435761u;
            int fr = stone_frame(hh >> 8);
            sprite(&stones, fr, W / 2 + (int)(it[i].x * s), foot, s * stone_scale(fr, hh >> 4), z, 256, fog_at(W / 2 + (int)(it[i].x * s)), zq(z), (hh >> 3) & 1);
        }
        else if (it[i].kind == 12) {
            float z = it[i].z, s = F / z;
            int cx = W / 2 + (int)(it[i].x * s);
            sprite(&tombh, it[i].id % tombh.n, cx, HOR + (int)(EYE * s), s * 1.2f, z, 100, fog_at(cx), zq(z), (it[i].id >> 6) & 1);   /* a landmark: fogged less than stones */
        }
        else if (it[i].kind == 13) {
            float z = it[i].z, s = F / z;
            int fr = it[i].id & 255, cx = W / 2 + (int)(it[i].x * s), foot = HOR + (int)(EYE * s);
            sprite(&props, fr, cx, foot, s * (fr >= 4 ? 1.5f : 1.0f), z, fr == 3 ? 120 : 256, fog_at(cx), zq(z), it[i].id >> 8);
            if (fr == 3) lantern_glow(cx, foot, s, z, it[i].id);
        }
        else if (it[i].kind == 8) {
            float z = it[i].z, s = F / z;
            sprite(&gate, it[i].id, W / 2 + (int)(it[i].x * s), HOR + (int)(EYE * s), s, z, 256, fog_at(W / 2 + (int)(it[i].x * s)), zq(z), 0);
        }
        else if (it[i].kind == 4) {
            float z = it[i].z, s = F / z;
            sprite(&fence, it[i].id % 12, W / 2 + (int)(it[i].x * s), HOR + (int)(EYE * s), s, z, 256, fog_at(W / 2 + (int)(it[i].x * s)), zq(z), 0);
        } else {
            float z = it[i].z, s = F / z;
            float sway = sinf(g.time * 2.3f + it[i].id % 63 * 0.1f) * 0.02f;
            sprite(&corn, it[i].id % 12, W / 2 + (int)((it[i].x + sway) * s), HOR + (int)(EYE * s), s * TALL,
                   z, 256, fog_at(W / 2 + (int)(it[i].x * s)), zq(z), 0);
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
    {'V',"002840"}, {'F',"40000008 0434"}, {'L',"000848"}, {'W',"0018233840"}, {'H',"0008 4048 0434"}, {'+',"2226 1434"}, {'m',"0308 04132428 24334448"}, {',',"1709"},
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

    if (g.msg > 0) {                                             /* what the last crate gave */
        int lum = g.msg > 0.5f ? 235 : (int)(470 * g.msg);
        label_mid(g.msgk ? "+8 ROUNDS" : "PISTOL", 70, F_SMALL, lum);
    }
    if (!g.gun) return;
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

/* ---- Death (0.29): the killer's face lunges at the camera (assets/close.zc, see tools/pack_close.py) and blood hits the screen. ---- */
#define CW 512
static Uint16 *closeup;                  /* 8 faces of CW x CW */
static unsigned char bl_a[H][W], bl_t[H][W], bl_s[H][W];     /* blood: opacity, time it appears (1/50 s), brightness */

static void bl_dot(float cx, float cy, float rx, float ry, int t, unsigned seed) {   /* ragged blob with a dark rim and a wet highlight */
    float ph = (seed % 628) / 100.0f;
    for (int y = (int)(cy - ry * 1.5f); y <= cy + ry * 1.5f; y++)
        for (int x = (int)(cx - rx * 1.5f); x <= cx + rx * 1.5f; x++) {
            if (x < 0 || y < 0 || x >= W || y >= H) continue;
            float dx = (x - cx) / rx, dy = (y - cy) / ry, an = atan2f(dy, dx);
            float r = sqrtf(dx * dx + dy * dy) / (1 + 0.09f * sinf(an * 3 + ph) + 0.06f * sinf(an * 7 + ph * 3) + 0.22f * (vnoise(x * 0.13f, y * 0.13f, 256, 256, seed & 1023) - 0.5f));
            if (r >= 1) continue;
            int a = r > 0.8f ? (int)((1 - r) / 0.2f * 225) : 200 + (int)(30 * r);
            if (a <= bl_a[y][x]) continue;
            float hl = 1 - ((dx + 0.3f) * (dx + 0.3f) + (dy + 0.35f) * (dy + 0.35f)) * 30;
            bl_a[y][x] = a; bl_t[y][x] = t;
            bl_s[y][x] = (int)(42 + 38 * r * (r < 0.82f) + 35 * (hl > 0 ? hl : 0) + 30 * vnoise(x * 0.07f, y * 0.07f, 256, 256, 9));
        }
}

static void build_blood(void) {
    static const short at[9][4] = { /* x, y, radius, delay in 1/50 s; kept off the middle of the face */
        {60, 70, 62, 8}, {575, 120, 74, 10}, {110, 390, 46, 14}, {545, 400, 56, 9}, {330, 22, 40, 18},
        {20, 230, 36, 20}, {620, 290, 34, 24}, {455, 45, 24, 12}, {185, 150, 15, 16} };
    for (int i = 0; i < 9; i++) {
        float cx = at[i][0], cy = at[i][1], R0 = at[i][2];
        unsigned h = hashu(i * 7919 + 5);
        bl_dot(cx, cy, R0 * 0.62f, R0 * 0.55f, at[i][3], h);
        for (int k = 0; k < 7; k++) {                        /* uneven lobes around the middle, so no two splats share a shape */
            unsigned q = hashu(h + 200 + k);
            float an = (q % 628) / 100.0f, d = R0 * (0.35f + ((q >> 10) & 255) / 500.0f), r = R0 * (0.18f + ((q >> 18) & 63) / 260.0f);
            bl_dot(cx + cosf(an) * d, cy + sinf(an) * d, r, r * 0.9f, at[i][3], q);
        }
        for (int k = 0; k < 34; k++) {                       /* spray thrown outward, thinning with distance */
            h = hashu(h + k);
            float an = (h % 628) / 100.0f, d = R0 * (1.05f + ((h >> 10) & 255) / 170.0f), r = 1.2f + ((h >> 18) & 7) * R0 / 70 * (2.6f - d / R0);
            if (r < 1.2f) r = 1.2f;
            bl_dot(cx + cosf(an) * d, cy + sinf(an) * d, r, r, at[i][3], h);
        }
        for (int k = 0; k < (R0 > 30 ? 3 : 1); k++) {        /* drips that run down over a second or two */
            h = hashu(h + 31);
            float x = cx + ((int)(h % 100) - 50) * R0 / 70, len = R0 * (1.2f + ((h >> 8) & 255) / 130.0f), w = 2.5f + ((h >> 16) & 3);
            for (float y = 0; y < len; y += 2) {
                int t = at[i][3] + (int)(y * 0.55f);
                bl_dot(x + sinf(y * 0.04f + k) * 2, cy + y, w * (1 - 0.3f * y / len), 3, t > 255 ? 255 : t, h);
            }
            bl_dot(x + sinf(len * 0.04f + k) * 2, cy + len, w * 1.5f, w * 1.9f, at[i][3] + (int)(len * 0.55f) > 255 ? 255 : at[i][3] + (int)(len * 0.55f), h);
        }
    }
}

static void load_close(void) {
    FILE *f = fopen("assets/close.zc", "rb");
    build_blood();
    if (!f) return;
    closeup = malloc(8 * CW * CW * 2);
    if (closeup && fread(closeup, 2, 8 * CW * CW, f) != 8 * CW * CW) { free(closeup); closeup = NULL; }
    if (closeup) tint(closeup, 8 * CW * CW, 215, 205, 220);
    fclose(f);
}

/* The face rushes in over 0.2 s, then keeps creeping closer and trembling. Bilinear, so the enlargement stays smooth. */
static void death_face(float t, int type, int mir) {
    float k = t < 0.2f ? t / 0.2f : 1, e = 1 - (1 - k) * (1 - k) * (1 - k);
    float sc = 0.75f + 1.0f * e + (t > 0.2f ? 0.12f * (1 - expf(-(t - 0.2f))) : 0);
    float amp = t < 0.9f ? 11 * (1 - t / 0.9f) + 1.5f : 1.5f;
    float cx = W / 2 + sinf(t * 71) * amp, cy = 205 + sinf(t * 53 + 1) * amp * 0.7f;
    const Uint16 *src = closeup + (size_t)type * CW * CW;
    int step = (int)(65536 / sc);
    for (int y = 0; y < H; y++) {
        int v = (int)((190 + (y - cy) / sc) * 65536);
        if (v < 0 || (v >> 16) >= CW - 1) continue;
        const Uint16 *row = src + (v >> 16) * CW;
        int u = (int)((256 - cx / sc) * 65536), fv = (v >> 11) & 31;
        for (int x = 0; x < W; x++, u += step) {
            int uu = mir ? (CW << 16) - 1 - u : u, ix = uu >> 16;
            if (uu < 0 || ix >= CW - 1) continue;
            unsigned a = row[ix], b = row[ix + 1], c = row[ix + CW], d = row[ix + CW + 1], fu = (uu >> 11) & 31;
            unsigned p = (fu < 16) ? (fv < 16 ? a : c) : (fv < 16 ? b : d);
            if (p == 0xF81F) continue;
            if (a != 0xF81F && b != 0xF81F && c != 0xF81F && d != 0xF81F) {
#define SPLIT(q) (((q) | (q) << 16) & 0x07E0F81Fu)
                unsigned top = ((SPLIT(a) * (32 - fu) + SPLIT(b) * fu) >> 5) & 0x07E0F81Fu;
                unsigned bot = ((SPLIT(c) * (32 - fu) + SPLIT(d) * fu) >> 5) & 0x07E0F81Fu;
                unsigned m = ((top * (32 - fv) + bot * fv) >> 5) & 0x07E0F81Fu;
                p = (m | m >> 16) & 0xFFFF;
#undef SPLIT
            }
            *pxp(x, y) = X565(p);
        }
    }
}

static void blood(float t) {
    int now = (int)(t * 50);
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
            if (bl_a[y][x] && bl_t[y][x] <= now) mixpx(pxp(x, y), rgb(bl_s[y][x] + 12, bl_s[y][x] / 14, bl_s[y][x] / 16), bl_a[y][x]);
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
/* The finished picture as seen from an eye higher (or lower) by jh metres: a ground point keeps its distance, so row y takes
   what was drawn at HOR + (y - HOR) / k, k = (EYE + jh) / EYE. Rows above the horizon stay. Works on whole rows, so the rotated build is the same. */
static void hop_view(float jh) {
    float k = (EYE + jh) / EYE;
    if (fabsf(k - 1) < 0.004f) return;
    #define PROW(y) ((Uint8 *)buf->pixels + (flip ? H - 1 - (y) : (y)) * buf->pitch)
    if (k > 1) {
        for (int y = H - 1; y > HOR; y--) { int sy = HOR + (int)((y - HOR) / k); if (sy != y) memcpy(PROW(y), PROW(sy), W * 4); }
    } else {
        for (int y = HOR + 1; y < H; y++) { int sy = HOR + (int)((y - HOR) / k + 0.5f); if (sy > H - 1) sy = H - 1; if (sy != y) memcpy(PROW(y), PROW(sy), W * 4); }
    }
    #undef PROW
}

static void pistol(void) {
    if (!g.gun) return;                                       /* empty-handed until the first crate */
    int hopdy = (int)(hop_h() * 70);                          /* the pistol lags a little when the view springs up */
    int rise = hopdy + (g.draw > 0 ? (int)(g.draw / 0.45f * g.draw / 0.45f * (pis_ok ? pis.h : 300)) : 0);   /* the pistol comes up from below */
    if (pis_ok) {
        int fr = g.mag == 0 ? 6 : 0;                         /* empty: slide stays back */
        int x = W - pis.w + 16 + (int)(sinf(g.time * 4.5f) * 4);
        int y = H - pis.h + 64 + (int)(sinf(g.time * 9) * 4) + rise;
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
    int y = 350 + (int)(sinf(g.time * 9) * 5) + (int)(g.kick * 220) + rise;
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
static float clampx(float x) { return x > XLIM ? XLIM : x < -XLIM ? -XLIM : x; }
static int open_ground_at(float u) { return sc_n > 1 && cornf(u) < 0.5f; }
static int open_ground(void) { return open_ground_at(g.dist + 35); }   /* forest and graveyard: no corn paths */

/* A spot near the player's path or one beside it (ammo box, stress test). */
static float lane_x_at(int side_chance, float u, float spread) {
    if (open_ground_at(u)) return clampx(g.camx + rnd(-spread, spread));
    int k = (int)floorf(g.camx / LANE + 0.5f);
    if (rand() % 100 < side_chance) k += k > 0 ? -1 : k < 0 ? 1 : rand() % 2 * 2 - 1;
    return k * LANE + rnd(-1.4f, 1.4f);
}
static float lane_x(int side_chance) { return lane_x_at(side_chance, g.dist + 35, 4.5f); }

/* Keeps x out of the corn walls: a zombie walks straight, so one inside a wall would stay hidden. */
static float out_of_wall(float x) {
    if (open_ground()) return x;
    float c = floorf(x / LANE + 0.5f) * LANE, d = x - c;
    return c + (d > 1.6f ? 1.6f : d < -1.6f ? -1.6f : d);
}

/* Would a zombie starting at (x, z) walk into a trunk before it reaches the player? */
static int trunk_in_way(float x, float z, float v) {
    float start = g.dist + z, end = start - 1.3f * v * z / (SPEED + v) - 0.5f;
    for (int c = (int)floorf(end / PCELL) - 1; c <= (int)floorf(start / PCELL) + 1; c++) {
        float u, tx; unsigned h;
        if (path_tree(c, &u, &tx, &h) && u > end && u < start + 0.5f && fabsf(tx - x) < 0.7f) return 1;
    }
    return 0;
}

static float first_dist = 0;   /* test hook: first run starts here (--shot N START) */

/* Puts a new zombie between zlo and zhi. One in four starts near the player's line, the rest anywhere within 9 m
   either side. Of up to 8 clear spots, the one farthest from the others wins. */
static void place(Zombie *q, float zlo, float zhi) {
    int r = rand() % 100, tp = 0;
    for (int acc = ZT[0].weight; tp < SPR_TYPES - 1 && r >= acc; ) acc += ZT[++tp].weight;     /* pick a look by its weight */
    float v = rnd(ZT[tp].vlo, ZT[tp].vhi), bx = 0, bz = zhi, best_d = -1;
    int ahead = rand() % 100 < 25;
    for (int t = 0, good = 0; t < 48 && good < 8; t++) {
        if (t == 16 && !good) ahead = 0;          /* a trunk blocks the line near the player: start elsewhere */
        float x = ahead ? g.camx + rnd(-0.6f, 0.6f) : g.camx + rnd(-9, 9), z = rnd(zlo, zhi), m = 1e9f;
        if (x > XLIM + 1) x -= 11;                 /* beyond the edge: wrap to the other side of the player */
        if (x < -XLIM - 1) x += 11;
        x = out_of_wall(x);
        if (trunk_in_way(x, z, v) && (t < 47 || good)) continue;
        good++;
        for (int i = 0; i < ZN; i++) {
            const Zombie *o = &g.zed[i];
            if (o == q || o->hp <= 0) continue;
            float d = fabsf(o->x - x) + 0.6f * fabsf(o->z - z);
            if (d < m) m = d;
        }
        if (m > best_d) best_d = m, bx = x, bz = z;
    }
    memset(q, 0, sizeof *q);
    q->x = bx; q->z = bz; q->hp = 2; q->type = tp; q->v = v;
    q->sz = rnd(0.94f, 1.06f);
    q->wob = rnd(0, 6.28f); q->phase = rnd(0, SPR_WALK); q->mir = rand() & 1;
}

/* A crate far ahead, away from path trunks. The first one is close, near the player's line and carries the pistol. */
static void new_box(int first) {
    float z = first ? 40 : BOX_FAR + rnd(0, 20), x = 0;
    for (int t = 0; t < 10; t++) {
        x = lane_x_at(first ? 0 : 20, g.dist + z, first ? 3.0f : 4.5f);
        if (!trunk_at(x, g.dist + z)) break;
    }
    g.boxz = z; g.boxx = x; g.boxside = rand() & 1 ? 1 : -1;
}

/* place(), and in the graveyard now and then the zombie starts buried in a new grave far ahead. */
static void spawn(Zombie *q, float zlo, float zhi) {
    place(q, zlo, zhi);
    int dug = 0;                                            /* at most 4 are buried or rising at once, so the others keep coming */
    for (int i = 0; i < ZN; i++) if (g.zed[i].hp > 0 && g.zed[i].st && &g.zed[i] != q) dug++;
    if (dug >= 4 || !stones_ok || sc_n < 2 || q->z < 26 || gravef(g.dist + q->z) < 0.9f || rand() % 100 >= 45) return;
    q->st = 1; q->trig = rnd(17, 23);
    gv[gvi].u = g.dist + q->z; gv[gvi].x = q->x; gv[gvi].trig = q->trig; gv[gvi].id = rand() & 0xFFFF; gv[gvi].on = 1;
    gvi = (gvi + 1) % GVN;
}

static void reset(void) {
    memset(&g, 0, sizeof g);
    memset(gv, 0, sizeof gv); gvi = 0;
    g.dist = first_dist; first_dist = 0;
    g.intro = heli && scene_ok && spr_ok ? 0 : -1;
    g.gun = 0; g.mag = 0; g.spare = 0;                      /* empty-handed: the first crate holds the pistol */
    new_box(1);
    for (int i = 0; i < ZN; i++) spawn(&g.zed[i], 12, FAR_Z);
}

static void respawn(Zombie *q) { spawn(q, FAR_Z - 10, FAR_Z); }

/* One step of a living zombie: straight ahead, never sideways. It lurches twice per walk cycle, once per step,
   and slows behind a body on the same line. The animation advances by the distance walked, so feet stay planted. */
static void walk(Zombie *q, float dt) {
    float v = q->v;
    for (int i = 0; i < ZN; i++) {
        const Zombie *o = &g.zed[i];
        float gap = q->z - o->z;
        if (o == q || o->hp <= 0 || fabsf(q->x - o->x) >= 0.7f || gap < 0 || gap >= 1.2f || (gap == 0 && o > q)) continue;
        float lim = gap < 0.9f ? 0.5f * o->v : o->v;
        if (v > lim) v = lim;
    }
    v *= 1 + 0.3f * cosf(q->phase * (4 * 3.14159265f / SPR_WALK));
    if (q->flash > 0) v *= 0.2f;                                 /* staggers when hit */
    q->phase = fmodf(q->phase + v * dt / ZT[q->type].stride * SPR_WALK, SPR_WALK);
    q->z -= (SPEED + v) * dt;
}

static void reload(void) {
    if (g.gun && g.draw <= 0 && g.reload <= 0 && g.mag < MAG && g.spare > 0) g.reload = 1.2f;
}

/* The nearest zombie lined up with the centre dot takes the hit. */
static void fire(void) {
    if (!g.gun || g.draw > 0 || g.cool > 0 || g.reload > 0) return;
    if (g.mag == 0) { reload(); return; }
    g.mag--; g.cool = 0.3f; g.kick = 0.12f;
    Zombie *hit = NULL;
    for (int i = 0; i < ZN; i++) {
        Zombie *q = &g.zed[i];
        if (q->hp > 0 && q->st != 1 && !(q->st == 2 && q->rt < 1.2f) && q->z < 30 && fabsf(q->x - g.camx) < 0.45f && (!hit || q->z < hit->z)) hit = q;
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
    if (g.intro >= 0) { g.intro += dt; if (g.intro >= I_END) g.intro = -1; return; }   /* the run waits */
    if (g.time < 0.7f) dt *= 0.3f + g.time;                                            /* from standing to full speed */
    g.time += dt; g.dist += SPEED * dt;
    g.camx += steer * 4.5f * dt;
    g.camx = clampx(g.camx);
    if (g.cool > 0) g.cool -= dt;
    if (g.kick > 0) g.kick -= dt;
    if (g.hurt > 0) g.hurt -= dt;
    if (g.draw > 0) g.draw -= dt;
    if (g.pick > 0) g.pick -= dt;
    if (g.msg > 0) g.msg -= dt;
    if (g.reload > 0 && (g.reload -= dt) <= 0) {
        int n = MAG - g.mag < g.spare ? MAG - g.mag : g.spare;
        g.mag += n; g.spare -= n;
    }
    if (bump > 0) bump -= dt;
    if (g.hopping) { g.hop += dt; if (g.hop >= HOP_T + HOP_LAND) g.hopping = 0; }          /* the hop over a fence */
    else if (fence_ok) {
        float fu;
        if (next_fence(g.dist, &fu) && fu - g.dist < SPEED * HOP_T * 0.5f) { g.hopping = 1; g.hop = 0; }
    }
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
        if (q->st == 1) { q->z -= SPEED * dt; if (q->z <= q->trig) { q->st = 2; q->rt = 0; } continue; }   /* asleep in the grave until the player is near */
        if (q->st == 2) { q->rt += dt; q->z -= SPEED * dt; if (q->rt >= RISE_T) q->st = 0; continue; }      /* digging out */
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
    g.boxz -= SPEED * dt;
    if (g.boxz < 1.0f) {
        if (fabsf(g.boxx - g.camx) < 0.8f) {
            if (!g.gun) { g.gun = 1; g.mag = MAG; g.draw = 0.45f; g.msgk = 0; }   /* the first crate: pistol, one full magazine */
            else { g.spare += MAG; if (g.spare > MAX_SPARE) g.spare = MAX_SPARE; g.msgk = 1; }
            g.pick = 0.3f; g.msg = 2.0f;
        }
        new_box(0);
    }
}

/* ---- Intro: wake beside the wreck, turn right, run. The turn is a pan across three still-camera views. ---- */
static int heli_w, heli_h;
/* wreck sprite (assets/heli.rgba, from tools/heli_blender.py): ground row in the sprite and on screen, and the fire sources in sprite pixels
   (copy the numbers printed in emit.txt if the model is re-rendered) */
#define HELI_ROW 222
#define HELI_GROUND 278
#define HELI_CAB_X 381
#define HELI_CAB_Y 166
#define HELI_ENG_X 359
#define HELI_ENG_Y 92
#define HELI_ROOF_X 343
#define HELI_ROOF_Y 108
#define HELI_FUEL_X 481
#define HELI_FUEL_Y 226
#define HELI_TAIL_X 204
#define HELI_TAIL_Y 187
static Uint32 pan[3][H][W];                        /* screen coords: 0 wreck, 1 side, 2 the game view */

static void load_heli(void) {
    FILE *f = fopen("assets/heli.rgba", "rb");
    int d[2];
    if (!f) return;
    if (fread(d, 4, 2, f) == 2 && d[0] > 0 && d[0] <= W && d[1] > 0 && d[1] <= 240) {
        heli = malloc((size_t)d[0] * d[1] * 4);
        if (heli && fread(heli, 4, (size_t)d[0] * d[1], f) != (size_t)d[0] * d[1]) { free(heli); heli = NULL; }
        heli_w = d[0]; heli_h = d[1];
        if (heli) {                                                   /* second image: same pixels without the fire light */
            heli_cold = malloc((size_t)d[0] * d[1] * 3);
            if (heli_cold && fread(heli_cold, 3, (size_t)d[0] * d[1], f) != (size_t)d[0] * d[1]) { free(heli_cold); heli_cold = NULL; }
        }
    }
    fclose(f);
}

static void grab(Uint32 *to) {
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) to[y * W + x] = *pxp(x, y);
}

static void intro_view(int wreck, float t) {
    float camx = wreck ? 0 : 37;
    no_moon = 1;
    sky_scene(t); fog_dm = 1; fglow = fx; ground_scene(camx); if (fx) ground_glow();
    no_moon = 0;
    memset(zb, 255, sizeof zb);
    if (fx) { far_ridges(camx); horizon_fog(camx); }
    static const struct { float x, z; int type; } Z[] = {          /* far to near */
        {-7, 17, 1}, {5.5f, 15, 4}, {-2.5f, 13, 6}, {7, 12, 0}, {-6, 10, 3}, {5.6f, 8.2f, 1}, {-4.6f, 7.4f, 0}, {4.2f, 6.2f, 4}, {-3.6f, 5.6f, 5}};
    float walked = 0.15f * t + (t > 2.6f ? 0.8f * (t - 2.6f) : 0);  /* they notice you */
    for (int i = 0; i < 9; i++) {
        if (fx && (i == 2 || i == 5)) puff(i == 2 ? 13 : 9.5f, (i == 2 ? 3.5f : -4.0f) + t * 0.15f, i == 2 ? 1234u : 98765u);
        if (i == 5 && wreck && heli) {                               /* the wreck stands 9 m away, behind the near four */
            float fl = 0.8f + 0.12f * sinf(t * 23) + 0.08f * sinf(t * 11 + 2);
            int x0 = (W - heli_w) / 2, y0 = HELI_GROUND - HELI_ROW;   /* sprite origin on screen */
            for (int k = 0; k < 9; k++) {                            /* smoke: one column from the engine, one from the cabin */
                float a = fmodf(t * 0.11f + k / 9.0f, 1);
                blob(x0 + HELI_ENG_X + (int)(a * 90), y0 + HELI_ENG_Y - (int)(a * 150), 20 + (int)(a * 55), 16 + (int)(a * 38), rgb(14, 14, 18), (int)(190 * (1 - a)), zq(9));
                a = fmodf(t * 0.09f + k / 9.0f + 0.4f, 1);
                blob(x0 + HELI_CAB_X + (int)(a * 70), y0 + HELI_CAB_Y - 30 - (int)(a * 170), 16 + (int)(a * 42), 14 + (int)(a * 32), rgb(16, 15, 18), (int)(130 * (1 - a)), zq(9));
            }
            blob(x0 + 400, HELI_GROUND + 4, 300, 34, rgb(230, 100, 25), (int)(90 * fl), zq(9));   /* firelight on the ground */
            if (heli_cold) {                                         /* fire flicker on the hull: mix the lit and the moon-only image */
                float sa[W], sb[H];
                for (int x = 0; x < heli_w; x++) sa[x] = 0.10f * sinf(t * 13 + x * 0.031f) + 0.05f * sinf(t * 31 - x * 0.017f);
                for (int y = 0; y < heli_h; y++) sb[y] = 0.07f * sinf(t * 17 + y * 0.045f);
                for (int y = 0; y < heli_h; y++)
                    for (int x = 0; x < heli_w; x++) {
                        const unsigned char *p = heli + (y * heli_w + x) * 4;
                        if (!p[3]) continue;
                        const unsigned char *c = heli_cold + (y * heli_w + x) * 3;
                        int kk = (int)(256 * (fl * 0.92f + sa[x] + sb[y] - 0.04f)); kk = clampi(kk, 40, 300);
                        int r = c[0] + (((int)p[0] - c[0]) * kk >> 8), gg = c[1] + (((int)p[1] - c[1]) * kk >> 8), b = c[2] + (((int)p[2] - c[2]) * kk >> 8);
                        mixpx(pxp(x0 + x, y0 + y), rgb(clampi(r, 0, 255), clampi(gg, 0, 255), clampi(b, 0, 255)), p[3] + (p[3] >> 7));
                    }
            } else
                for (int y = 0; y < heli_h; y++)
                    for (int x = 0; x < heli_w; x++) {
                        const unsigned char *p = heli + (y * heli_w + x) * 4;
                        if (p[3]) mixpx(pxp(x0 + x, y0 + y), rgb(p[0], p[1], p[2]), p[3] + (p[3] >> 7));
                    }
            static const short FL[][3] = {{HELI_CAB_X, HELI_CAB_Y, 26}, {HELI_ROOF_X, HELI_ROOF_Y, 20}, {HELI_ENG_X, HELI_ENG_Y, 15},
                                          {HELI_FUEL_X - 28, HELI_FUEL_Y, 11}, {HELI_FUEL_X, HELI_FUEL_Y - 2, 16}, {HELI_FUEL_X + 27, HELI_FUEL_Y + 1, 10},
                                          {HELI_TAIL_X, HELI_TAIL_Y, 10}};
            for (int k = 0; k < 7; k++)
                for (int j = 0; j < 6; j++) {                        /* flame tongues: tall, red at the edge, hot core, rising and shrinking */
                    float a = fmodf(t * 1.9f + j * 0.167f + k * 0.37f, 1), w = 0.6f + 0.4f * sinf(t * 7 + j * 3 + k);
                    int r = (int)(FL[k][2] * (1 - 0.75f * a)), x = x0 + FL[k][0] + (int)(sinf(t * 9 + j * 2 + k) * 4 + (j - 2) * FL[k][2] / 5);
                    int y = y0 + FL[k][1] - (int)(a * FL[k][2] * 2.4f * (0.8f + 0.3f * w));
                    blob(x, y, r * 5 / 6, r * 2, rgb(225, 60 + (int)(70 * (1 - a)), 12), (int)(210 * fl * (1 - a)), zq(9));
                    if (a < 0.65f) blob(x, y + r / 3, r / 2 + 1, r, rgb(255, 190, 80), (int)(220 * fl * (1 - a / 0.65f)), zq(9));
                }
            for (int k = 0; k < 14; k++) {                           /* sparks */
                float a = fmodf(t * 0.6f + k * 0.173f, 1);
                blob(x0 + HELI_ROOF_X - 40 + (k * 29) % 90 + (int)(sinf(t * 3 + k) * 9), y0 + HELI_ROOF_Y - (int)(a * 130), 2, 2, rgb(255, 180, 70), (int)(255 * (1 - a)), zq(9));
            }
        }
        Zombie q = {0};
        q.x = camx + Z[i].x * (1 - walked * 0.05f); q.z = Z[i].z - walked; q.hp = 2; q.sz = 1; q.type = Z[i].type;
        q.phase = fmodf(i * 3.7f + walked * 9, SPR_WALK); q.mir = i & 1;
        zombie(&q, camx);
    }
    if (fx) vignette();
}

static void draw(int fps, const int *t);
static void intro_draw(void) {
    static int ready = 0;                                            /* side and game views made for this turn */
    float t = g.intro;
    if (t < I_TURN) {
        ready = 0;
        intro_view(1, t);
        grab(pan[0][0]);
        float open = t < 0.25f ? 0 : t < 0.65f ? (t - 0.25f) : t < 0.9f ? 0.4f - (t - 0.65f) * 1.6f : (t - 0.9f) / 0.6f;
        int r = t < 1.9f ? (int)((1.9f - t) * 6) : 0;                /* blur, then sharp */
        int dy = (int)(70 * (1 - ramp(t, 1.3f, 2.6f)));              /* lying low, then standing up */
        if (open < 1.3f || r || dy)
            for (int x = 0; x < W; x++) {
                float nx = (x - W / 2) / (float)(W / 2), half = open * 340 * (1 - 0.25f * nx * nx);
                for (int y = 0; y < H; y++) {
                    int sy = clampi(y - dy, 0, H - 1);
                    Uint32 a = pan[0][sy][clampi(x - r, 0, W - 1)], b = pan[0][clampi(sy + r, 0, H - 1)][clampi(x + r, 0, W - 1)];
                    Uint32 c = ((a >> 1) & 0x7F7F7F) + ((b >> 1) & 0x7F7F7F);
                    float e = (half - fabsf((float)(y - H / 2))) / 60;
                    if (open < 1.3f) c = e <= 0 ? 0 : e < 1 ? scale3(c, (int)(e * 256)) : c;
                    *pxp(x, y) = c;
                }
            }
    } else {
        if (!ready) {
            int none[8] = {0}, dbg = debug;
            intro_view(1, I_TURN); grab(pan[0][0]);
            intro_view(0, I_TURN); grab(pan[1][0]);
            g.intro = -1; hide_hud = 1; debug = 0;
            draw(0, none); grab(pan[2][0]);
            g.intro = t; hide_hud = 0; debug = dbg; ready = 1;
        }
        float a = ramp(t, I_TURN, I_END), e = a * a * (3 - 2 * a);
        int off = (int)(e * 2 * W), len = (int)(a * (1 - a) * 260);    /* motion blur follows the turn speed */
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                Uint32 c[3];
                for (int k = 0; k < 3; k++) {
                    int u = clampi(off + x + (k - 1) * len / 2, 0, 3 * W - 1);
                    c[k] = pan[u / W][y][u % W];
                }
                Uint32 m = ((c[0] >> 1) & 0x7F7F7F) + ((c[2] >> 1) & 0x7F7F7F);
                *pxp(x, y) = ((m >> 1) & 0x7F7F7F) + ((c[1] >> 1) & 0x7F7F7F);
            }
    }
    if (paused) label_mid("PAUSED", 200, F_BIG, 235);
}

static void draw(int fps, const int *t) {
    if (g.intro >= 0) { intro_draw(); return; }
    char s[32];
    float camx = g.camx + (bump > 0 ? sinf(bump * 90) * 0.07f : 0) + (g.hurt > 1.1f ? sinf(g.hurt * 90) * 0.12f : 0)   /* shake */
                 + (g.over > 0 && g.over < 0.4f ? sinf(g.over * 90) * 0.08f : 0);
    long long q0 = now_us();
    fog_dm = 1 - 0.25f * pylonf(g.dist + 10) - 0.12f * gmistf(g.dist + 25) - 0.12f * cornf(g.dist + 10);
    fglow = fx;
    if (scene_ok) { sky_scene(g.time); ground_scene(camx); if (fx) { puddle_moon(); ground_glow(); } }
    else { sky(); ground(camx); }
    long long q1 = now_us();
    if (scene_ok && veg) draw_canopy(camx);
    memset(zb, 255, sizeof zb);
    float bwf = bandf(g.dist + 60), bwg = bandg(g.dist + 60), bw = bandall(g.dist + 60);
    if (fx) { far_ridges(camx); far_details(camx); far_lone(camx, bw < 1 ? 0 : cornf(g.dist + 60)); }
    if (corn_ok && bw < 1) far_corn(camx, bw);
    if (bwg > 0 && stones_ok) far_graves(camx, bwg);                  /* behind the trees */
    if (bwf > 0 || bwg > 0) far_forest(camx, bwf, bwg);
    if (fx) horizon_fog(camx);
    if (pylon_ok) pylons(camx);
    if (wall_ok && veg) walls(camx);
    world(camx);
    if (g.hopping) hop_view(hop_h());
    if (fx) vignette();
    long long q2 = now_us();
    if (g.over > 0) {
        death_fade(g.over);
        if (closeup) death_face(g.over, g.zed[g.killer].type, g.zed[g.killer].mir);
        if (fx) vignette();
        blood(g.over);
        if (g.over > 1.5f) {
            char d[32];
            for (int y = 250; y < H; y++) {                /* darken the foot of the picture behind the text */
                int l = 256 - (y - 250) * 4; if (l < 70) l = 70;
                for (int x = 0; x < W; x++) *pxp(x, y) = scale3(*pxp(x, y), l);
            }
            label_mid("GAME OVER", 270, F_TITLE, 240);
            commas(d, (int)g.dist); strcat(d, "m");       label_mid(d, 360, F_BIG, 240);
            strcpy(d, "BEST "); commas(d + 5, best); strcat(d, "m"); label_mid(d, 410, F_MID, 170);
            label_mid("PRESS A", 447, F_MID, 220);
        }
    } else {
        if (g.pick > 0) {                                             /* a short green flash when a crate is taken */
            Uint32 gc = rgb(70, 255, 110);
            int a = (int)(g.pick / 0.3f * 46);
            for (int y = 0; y < H; y++) { Uint32 *p = pxp(0, y); for (int x = 0; x < W; x++) mixpx(flip ? p - x : p + x, gc, a); }
        }
        pistol();
        if (g.hurt > 1.1f) {
            Uint32 red = rgb(150, 20, 20);
            rect(0, 0, W, 14, red); rect(0, H - 14, W, 14, red);
            rect(0, 0, 14, H, red); rect(W - 14, 0, 14, H, red);
        }
        if (!hide_hud) hud();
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
    build_fog();
    scene_ok = load_scene("assets/field.sc", &gr[0], 1);     /* sets the fog colour, so it comes before every palette */
    forest_ok = scene_ok && load_scene("assets/forest.sc", &gr[1], 0);
    grave_ok = scene_ok && load_scene("assets/graveyard.sc", &gr[2], 0);
    pylon_ok = scene_ok && load_scene("assets/forest.sc", &gr[3], 0);   /* forest litter recoloured as dry turf */
    if (pylon_ok)
        for (int i = 0; i < NG - 4; i++) {
            unsigned char *c = gr[3].col[i];
            int l = (c[0] * 3 + c[1] * 5 + c[2] * 2) / 10;
            c[0] = l * 112 / 100 + 6; c[1] = l * 104 / 100 + 4; c[2] = l * 86 / 100 + 4;
        }
    sc_n = 0;
    if (pylon_ok) sc_order[sc_n++] = SC_PYLON;                   /* the run starts in the open field */
    sc_order[sc_n++] = SC_FIELD;                       /* the scenes that loaded, in order */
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
    crypt_ok = spr_ok && grave_ok && load_sheet("assets/crypt.zs", &tombh);
    props_ok = spr_ok && grave_ok && load_sheet("assets/props.zs", &props);
    grass_ok = spr_ok && load_sheet("assets/grass.zs", &grass) && grass.n == 10;
    bales_ok = spr_ok && load_sheet("assets/bales.zs", &bales);
    tractor_ok = spr_ok && load_sheet("assets/tractor.zs", &tractor);
    scare_ok = spr_ok && load_sheet("assets/scarecrow.zs", &scare);
    crate_ok = spr_ok && load_sheet("assets/crate.zs", &crate) && crate.n == 3;
    build_blob();
    build_band();
    build_bark();
    build_forest_band();
    build_ridges();
    build_moon();
    for (int i = 0; i < W / 8 + 2; i++) { float dx = (float)(i * 8 + 4 - MCX); mgl[i] = expf(-dx * dx / (2 * 190.0f * 190.0f)); }
    for (int i = 0; i < W / 8 + 2; i++)
        fcol[i] = rgb(SKY[0] + (int)(mgl[i] * 14), SKY[1] + (int)(mgl[i] * 17), SKY[2] + (int)(mgl[i] * 24));
    build_puffs();
    build_stars();
    build_sil();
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
    if (crypt_ok) { tint_sheet(&tombh, 128, 138, 186); rim_sheet(&tombh, 5, 10, 8); }
    if (props_ok) {                                     /* the lantern (frame 3) keeps its warm light */
        for (int l = 0; l < SPR_LEVELS; l++)
            for (int fr = 0; fr < props.n; fr++) if (fr != 3) tint(props.px[l][fr], props.w[l] * props.h[l], 120, 128, 176);
        rim_sheet(&props, 4, 8, 7);
    }
    if (stones_ok) rim_sheet(&stones, 5, 10, 8);
    if (gate_ok) rim_sheet(&gate, 4, 8, 7);
    if (fence_ok) rim_sheet(&fence, 4, 8, 7);
    if (brush_ok) rim_sheet(&brush, 3, 6, 6);
    if (corn_ok) rim_sheet(&corn, 3, 6, 6);
    if (pis_ok)
        for (int i = 0; i < PIS_FRAMES; i++)
            if (i != 1) tint(pis.px[i], pis.w * pis.h, 140, 145, 185);   /* the flash frame stays bright */
    FILE *f = fopen("best.txt", "r");
    if (f) { if (fscanf(f, "%d", &best) != 1) best = 0; fclose(f); }
    load_heli();
    load_close();
    reset();
    if (shot) g.intro = getenv("INTRO") ? (float)atof(getenv("INTRO")) : -1;   /* test: intro only on request */
    g.camx = cam0;
    if (shot && argc > 5) {                                  /* test: crate at this distance and x, zombies out of the way */
        g.boxz = (float)atof(argv[5]); g.boxx = argc > 6 ? (float)atof(argv[6]) : 0;
        for (int i = 0; i < ZN; i++) g.zed[i].x = cam0 + (i & 1 ? 1 : -1) * (6.0f + i);
    }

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
            if (g.intro >= 0) { if (a) g.intro = -1; continue; }   /* A skips the intro */
            if (g.over > 0) { if (a && g.over > 1.5f) reset(); continue; }
            if (a) fire();
            if (key == SDLK_LCTRL) reload();                       /* B */
        }
        Uint8 *k = SDL_GetKeyState(NULL);
        if (shot && frames == 20 && getenv("DIE")) {       /* test hook: DIE=type, a zombie of that type walks into the player */
            g.zed[0].type = atoi(getenv("DIE")) & 7; g.zed[0].x = g.camx; g.zed[0].z = 1.0f; g.zed[0].hp = 1;
        }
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
        if (shot) next = now;                                  /* test shots run as fast as they can */
        else if (next - now > 0) usleep((useconds_t)(next - now));
        else next = now;
    }
    if (!shot && (int)g.dist > best) { best = (int)g.dist; save_best(); }   /* quitting mid-run keeps the score */
    SDL_FreeSurface(buf);
    SDL_Quit();
    return 0;
}
