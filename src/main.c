/* Step 1 prototype: moving ground, steering, approaching placeholder zombies. */
#include <SDL.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifndef DEFAULT_FLIP
#define DEFAULT_FLIP 0
#endif
#define W 640
#define H 480
#define HOR 200          /* horizon line */
#define F 400.0f         /* focal length in pixels */
#define EYE 1.6f         /* camera height, metres */
#define FAR_Z 45.0f
#define ZN 14
#define SPEED 4.0f       /* run speed, m/s */

typedef struct { float x, z; } Zombie;
static Zombie zed[ZN];
static unsigned char tex[64][64];
static SDL_Surface *buf;
static const int SKY[3] = {120, 128, 132};

static float rnd(float a, float b) { return a + (b - a) * (rand() / (float)RAND_MAX); }

static Uint32 fogged(int r, int g, int b, float z) {
    float f = z / FAR_Z; if (f > 1) f = 1;
    return SDL_MapRGB(buf->format, r + (SKY[0] - r) * f, g + (SKY[1] - g) * f, b + (SKY[2] - b) * f);
}

static void rect(int x, int y, int w, int h, Uint32 c) {
    SDL_Rect r;
    if (x + w <= 0 || y + h <= 0 || x >= W || y >= H) return;
    r.x = x; r.y = y; r.w = w > 0 ? w : 1; r.h = h > 0 ? h : 1;
    SDL_FillRect(buf, &r, c);
}

static void sky(void) {
    for (int y = 0; y <= HOR; y += 4) {
        float t = y / (float)HOR;
        rect(0, y, W, 4, SDL_MapRGB(buf->format, 70 + 50 * t, 78 + 50 * t, 88 + 44 * t));
    }
}

static void ground(float camx, float dist) {
    for (int y = HOR + 1; y < H; y++) {
        float z = EYE * F / (y - HOR);
        Uint32 pal[16];
        for (int i = 0; i < 16; i++) pal[i] = fogged(30 + i * 3, 34 + i * 3, 20 + i * 2, z);
        float step = z / F * 16.0f;                 /* 16 texels per metre */
        int du = (int)(step * 65536);
        unsigned u = (unsigned)(int)((camx * 16.0f - 320 * step + 4096) * 65536);
        int v = (int)((dist + z) * 16.0f) & 63;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + y * buf->pitch);
        for (int x = 0; x < W; x++, u += du) p[x] = pal[tex[v][(u >> 16) & 63]];
    }
}

static void zombie(const Zombie *q, float camx, float time) {
    float s = F / q->z;                              /* pixels per metre */
    int cx = W / 2 + (int)((q->x - camx) * s);
    int foot = HOR + (int)(EYE * s);
    int sway = (int)(sinf(time * 4 + q->x * 3) * 0.06f * s);
    Uint32 skin = fogged(105, 115, 90, q->z), shirt = fogged(45, 48, 55, q->z), leg = fogged(28, 28, 32, q->z);
#define R(dx, up, w, h, c) rect(cx + (int)((dx) * s), foot - (int)((up) * s), (int)((w) * s), (int)((h) * s), c)
    R(-0.22f, 0.85f, 0.17f, 0.85f, leg);
    R(0.05f, 0.85f, 0.17f, 0.85f, leg);
    cx += sway;
    R(-0.27f, 1.50f, 0.54f, 0.68f, shirt);
    R(-0.40f, 1.45f, 0.12f, 0.68f, skin);
    R(0.28f, 1.45f, 0.12f, 0.68f, skin);
    R(-0.14f, 1.80f, 0.28f, 0.29f, skin);
#undef R
}

static void number(int n, int x, int y) {
    static const unsigned short font[10] = {075557,026227,071747,071717,055711,074717,074757,071111,075757,075717};
    char s[12];
    SDL_snprintf(s, sizeof s, "%d", n);
    for (char *c = s; *c; c++, x += 20)
        for (int i = 0; i < 15; i++)
            if (font[*c - '0'] & (1 << (14 - i)))
                rect(x + (i % 3) * 5, y + (i / 3) * 5, 5, 5, SDL_MapRGB(buf->format, 235, 235, 235));
}

static int farther(const void *a, const void *b) {
    float d = ((const Zombie *)b)->z - ((const Zombie *)a)->z;
    return (d > 0) - (d < 0);
}

static void present(SDL_Surface *screen, int flip) {
    if (SDL_MUSTLOCK(screen)) SDL_LockSurface(screen);
    if (!flip) SDL_BlitSurface(buf, NULL, screen, NULL);
    else for (int y = 0; y < H; y++) {              /* 180 degree turn */
        Uint32 *s = (Uint32 *)((Uint8 *)buf->pixels + y * buf->pitch);
        Uint32 *d = (Uint32 *)((Uint8 *)screen->pixels + (H - 1 - y) * screen->pitch);
        for (int x = 0; x < W; x++) d[W - 1 - x] = s[x];
    }
    if (SDL_MUSTLOCK(screen)) SDL_UnlockSurface(screen);
    SDL_Flip(screen);
}

int main(int argc, char **argv) {
    int shot = argc > 1 && !strcmp(argv[1], "--shot");
    if (SDL_Init(SDL_INIT_VIDEO)) return 1;
    SDL_Surface *screen = SDL_SetVideoMode(W, H, 32, SDL_SWSURFACE);
    if (!screen) return 1;
    SDL_ShowCursor(SDL_DISABLE);
    buf = SDL_CreateRGBSurface(SDL_SWSURFACE, W, H, 32, screen->format->Rmask,
                               screen->format->Gmask, screen->format->Bmask, 0);
    if (!buf) return 1;
    for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) tex[y][x] = rand() % 16;
    for (int i = 0; i < ZN; i++) { zed[i].x = rnd(-6, 6); zed[i].z = 10 + i * (FAR_Z - 10) / ZN; }

    float camx = 0, dist = 0, time = 0;
    int run = 1, pause = 0, flip = DEFAULT_FLIP, frames = 0, fps = 0, count = 0;
    Uint32 last = SDL_GetTicks(), mark = last;

    while (run) {
        Uint32 start = SDL_GetTicks();
        float dt = (start - last) / 1000.0f; last = start;
        if (dt > 0.1f) dt = 0.1f;

        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) run = 0;
            if (e.type != SDL_KEYDOWN) continue;
            if (e.key.keysym.sym == SDLK_ESCAPE) run = 0;          /* MENU */
            if (e.key.keysym.sym == SDLK_RETURN) pause = !pause;   /* START */
            if (e.key.keysym.sym == SDLK_RCTRL) flip = !flip;      /* SELECT */
        }
        Uint8 *k = SDL_GetKeyState(NULL);
        if (!pause) {
            camx += (k[SDLK_RIGHT] - k[SDLK_LEFT]) * 3.5f * dt;
            if (camx > 5) camx = 5;
            if (camx < -5) camx = -5;
            dist += SPEED * dt; time += dt;
            for (int i = 0; i < ZN; i++) {
                zed[i].z -= (SPEED + 0.6f) * dt;
                if (zed[i].z < 1.0f) { zed[i].z += FAR_Z - 1; zed[i].x = camx + rnd(-6, 6); }
            }
        }
        qsort(zed, ZN, sizeof *zed, farther);

        sky();
        ground(camx, dist);
        for (int i = 0; i < ZN; i++) zombie(&zed[i], camx, time);
        number((int)dist, 16, 16);
        number(fps, W - 60, 16);
        present(screen, flip);

        count++;
        if (start - mark >= 1000) { fps = count * 1000 / (start - mark); count = 0; mark = start; }
        if (shot && ++frames == 60) { SDL_SaveBMP(buf, "shot.bmp"); run = 0; }
        Uint32 used = SDL_GetTicks() - start;
        if (used < 33) SDL_Delay(33 - used);        /* cap at about 30 fps */
    }
    SDL_FreeSurface(buf);
    SDL_Quit();
    return 0;
}
