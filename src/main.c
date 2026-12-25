/* 0.94: white ammo counter for both guns, flashing red slowly at 2 rounds or fewer. */
/* 1.07: the lupara stays empty while it closes before the throw. */
/* 1.06: sky and cloud at 320x240; lupara empties eject to the right and shells no longer draw through the barrels. */
/* 0.93: lupara sounds, slower reload, more smoke, flash and smoke from the right then the left barrel. */
/* 0.92: more realistic lupara (walnut, silver barrels, engraving), smoke from the open breech, heavier recoil with muzzle climb. */
/* 0.91: the lupara (sawn-off double barrel): spread shot, break-open reload, random crates, carry both and switch with Y. */
/* 1.46: two hanged zombies per tree, higher branches. 1.45: hanging trees in the graveyard. 1.44: more realistic forest trunks: three kinds of bark with relief lighting, ragged outlines, moss thinning upward; all made at start. */
/* 1.53: Hardcore lights the picture before the camera tilts and shakes it; the world is drawn on a larger canvas (704x560) and the screen cut from its middle, so no mirrored edges. 1.36: 50 zombies (was 20), scattered (random place inside corn paths, own aim point, step round slower ones, pairs, deeper respawn band), spawned mostly where the player looks, at most 1 per 14 m of depth on his line, only about a third come for him; far ones cheaper (no cast shadow, half resolution, fewer obstacle checks). 1.35: no text when switching weapons. 1.34: 30 FPS lock setting; pause menu with exit to main menu. 1.33: run area 30 m each side (was 20), scenery widened to match. 1.32: rendered frames for zombies crawling out of the ground and climbing out of angled caskets (rise*.zs); coffins about the graveyard (coffins.zs). 1.30: tilt is a rigid 1:1 rotation (no more column shear); the jump has a gravity arc, head movement, a deep landing with a loss of speed, a dropping gun and a short buzz. 1.15: a calm zombie is seen in profile (shuffling or standing), and turns toward the player through rendered 90, 60 and 30 degree frames. 1.14: far zombies stand or wander, then turn and come for the player. 1.13: a reaching zombie stretches its whole arm, straight from the shoulder (re-rendered reach frames), and starts the attack at 2.5 m, not 5 m. 1.03: loading bar before the menu, assets read by a second thread, smaller zombie sheets. 1.01: the A is centred in its green ring on the main menu. 1.00: smaller PLAY, OPTIONS and EXIT on the main menu. 0.99: only gameplay buttons are mapped (debug, stress test, effects, vegetation and screen flip buttons removed). 0.98: life-size hands without claws, all zombies 1.90 m (no random size), women re-shaped (re-rendered). 0.97: a reaching zombie leans and turns toward the player (re-rendered reach frames, own eye points). 0.89: new Hardcore intro (dark field, failing flashlight, zombies, a dodging run; hi_step, hi_draw). 0.88: the intro turn is a real camera rotation (turn_view), no moving dark edges. 0.87: removed the Hardcore flashlight rim light (it drew white outlines round stalks, trees and stones). 0.86: reload only with an empty magazine and spare rounds; slower (2.25 s): the empty magazine drops out, then a loaded one goes in. 0.83: 20 zombies (was 14), OPTIONS page with adjustable FOV. 0.82: darker Hardcore gun with a lit front half, cast shadows, flashlight rim light. 0.79: tactical flashlight model, darker hardcore death, main menu prompt on GAME OVER. 0.73: hardcore light by distance: only zombies and near things catch the beam, background dark, sky and moon dim. 0.68: headshot sound; the thrown empty pistol no longer spins, it lands on the ground. 0.67: longer cartridges, flush base plate, magazine shape closer to the photo. 0.66: more realistic magazine, loaded and empty frames. 0.65: sound for the player's death scream, hitting a trunk or gravestone, and crossing a corn wall. 0.64: the magazine goes in right at the start, then the slide is racked (reload 0.9 s). 0.63: reload order: the magazine goes in first, then the slide is racked (sound and animation). 0.62: sound (SDL 1.2 audio, a small mixer, the .raw files in assets/sounds): shots, reload, near miss, death, thunder, groans, crows. 0.61: zombies claw and heave themselves out of their graves (stirring earth, a hand, soil falling off, glowing eyes first); lightning over the graveyard; gravestones are solid like trunks. 0.39: more realistic cornfield: walls are four planes 0.43 m apart (two outer faces with separate plants, ears and tassels, two darker inner planes) that break up and thin out in clumps on their own; new stalk art (shaded leaves, ears, tassels, yellowed, dead and broken plants) standing at both wall faces and leaning over the path. 0.38: reload tilts the pistol up and to the side, magazine in full view (9 pistol frames). 0.37: old graveyard (leaning, sunken, overgrown stones, dead turf), graveyard exit gate, forest exit fence moved to 22 m before the end. 0.35: the hop raises the real camera (eyeh) and only the ground is re-projected; new rundown fence art. 0.34: thicker trunks, leaning trees instead of fallen logs, new graveyard tree. 0.33: zombies rise out of graves in the graveyard; one long fence on entering and leaving the forest, with a camera hop over it. */
/* 0.32: bigger hay bales and a tractor in the open field, scarecrows in the corn, falling trees in the forest. */
/* 0.56: near miss: red gradient from the side the zombie passed on (no red frame). 0.46: game over: the player falls onto his back in the grass and looks up at the night sky (camera on the ground, view tipped back, new sky above, grass round the edges). 0.45: game over: the zombie pins the player down and eats him (bites, jaw, blood), other zombies walk in from the sides. 0.44: death close-up: the view tips back, the face drops in from above, higher and tilted (pinned down). 0.42: all zombies upright (re-rendered), per-look head table for the fall frames. 0.41: from 2000 m on, some zombies (hunters) steer toward a player who dodges them. 0.40: new muzzle flash, gore and headshot (head shot off). 0.29: death close-up (assets/close.zc) and blood on screen; no "follow the flare" hint. */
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
#ifndef _GNU_SOURCE
#define _GNU_SOURCE      /* fopencookie(), used by asset_open() */
#endif
#include <SDL.h>
#include <time.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <pthread.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <stdint.h>
#ifdef __ARM_NEON
#include <arm_neon.h>
#endif

#ifndef DEFAULT_FLIP
#define DEFAULT_FLIP 0
#endif
#define SW 640           /* the screen */
#define SH 480
#define SHOR 200         /* horizon line on the screen, also the aim height */
/* 1.51: the world is drawn larger than the screen, so the camera can tilt and shake without running out of picture.
   W, H and HOR are that larger canvas; its middle is the screen. */
#define MX 32            /* extra each side */
#define MY 40            /* extra above and below */
#define W (SW + 2 * MX)
#define H (SH + 2 * MY)
#define HOR (SHOR + MY)
static int opt_tilt = 1, opt_shake = 1, opt_vol = 10;   /* 1.26: settings page; volume 0-10 */
static int opt_vib = 1, opt_fps = 0;                  /* 1.28: vibration, FPS counter */
static int opt_30 = 0, psel = 0;                      /* 1.34: 30 FPS lock; pause menu row */
static float focal = 400.0f;   /* 0.83: set from the FOV option */
#define F focal                /* focal length of the world view, pixels */
#define VF 400.0f              /* the held things (flashlight lens) keep the default, whatever the FOV */
#define SPAN (W / 2 / F)       /* metres to the side per metre ahead at the screen edge */
#define EYE 1.6f         /* camera height, metres */
static float eyeh = EYE;   /* 0.35: eye height used by everything drawn above the ground (EYE plus the hop); ground tables keep EYE */
#define FAR_Z 45.0f
#define GFAR 130.0f      /* 0.36: the ground is drawn out to here, so it runs all the way to the horizon haze */
#define ZN 50            /* 1.36: was 20 */
#define SPEED 4.6f       /* run speed, m/s */
#define MAG 8
#define MAX_SPARE 32
#define FRAME_US 16667   /* 60 fps */
#define XLIM 30.0f       /* the player can steer this far either side of the start line */
#define ZOUT_LO 0.8f     /* 1.12: zombies start this far (min, max) beyond the steering limit, so straight walkers never cross into the run area */
#define ZOUT_HI 8.0f
#define IN_PCT 85        /* 1.14: percent of zombies that start inside the run area (1.36: was 60; the rest only if they can be seen) */
#define IN_WIDE 24.0f    /* ... up to this far to either side of the player (1.36: was 14; narrower for near ones, IN_SPREAD) */
#define IN_SPREAD 0.65f  /* 1.36: half width of the spawn area per metre of depth, at least IN_MIN */
#define IN_MIN 8.0f
#define LINE_X 3.5f      /* 1.36: at most LINE_MAX zombies start within this of the player's line ... */
#define LINE_Z 7.0f      /* ... per this much depth either way. Measured: about as many close ones and hits as with 20 */
#define LINE_MAX 1
#define PAIR_PCT 25      /* 1.36: percent that start next to another one */
#define AIM_PCT 35       /* 1.36: percent that come for the player (about as many as the 20 before) ... */
#define AIM_LO 3.5f      /* ... the others head for their own point this far (min, max) beside him and go past */
#define AIM_HI 8.0f
#define SH_NEAR 11.0f    /* 1.36: cast shadows fade out between these depths (was 16-28, Hardcore 13-19) */
#define SH_FAR 15.5f
#define ZHALF 15.0f      /* 1.36: zombies beyond this are drawn at 320x240 */
#define FAR_CHECK 20.0f  /* 1.36: beyond this a zombie looks for obstacles every 4th step only */
#define ALERT_LO 18.0f   /* a calm zombie notices the player at a depth between these (m) */
#define ALERT_HI 26.0f
#define TURN_T 0.75f     /* 1.15: seconds it stops to turn before it walks (90, 60, 30 degrees, 0.25 s each) */
#define SIDE_STRIDE 0.9f /* 1.15: most metres per shuffle cycle in profile (SIDE_STRIDE in tools/zombie_blender.py) */
#define KILL_X 0.40f     /* a zombie this close to the player's line ends the run */
#define CYCLE_M 2000.0f  /* 0.41: one full scene cycle (field, corn, forest, graveyard); from the end of the first one some zombies hunt */
#define HUNT_SEE 22.0f   /* a hunter reacts to a player who dodged when it is closer than this (m) */
#define HUNT_DODGE 0.7f  /* the player counts as dodging when this far (m) from the hunter's line */
#define HUNT_REACT 0.35f /* seconds a hunter needs to react before it turns toward the player */
#define REACH_Z 2.5f     /* 0.95 (1.13: was 5.0): a zombie this close to a dodging player plants its feet and reaches for him */
#define REACH_MIN 0.30f  /* the player counts as dodging from this far (m) off its line ... */
#define REACH_MAX 1.80f  /* ... up to this far */
#define REACH_T 0.14f    /* 1.13 (was 0.25, shorter as the attack starts closer): seconds for the arm to shoot out */
#define GRAB_X 1.10f     /* passing this close on the reaching side: the hand catches at him */
#define BRUSH_X 0.55f    /* between KILL_X and this it only brushes past: stagger and red side glow */

/* v own walking speed (m/s), wob: personal offset, mir: drawn mirrored. A zombie keeps its x for life. */
typedef struct { float x, z, flash, fall, phase, v, wob, sz, rt, trig, sp, hs, rx, at; int hp, type, mir, st, gib, side, calm, woke; float al, turn, wt, wx, wz;  int box; /* 1.16: lies in a casket */ int gn, var; /* 1.32: its grave slot; which casket angle */ float hd, clr; /* 1.31: heading (rad, 0: at the player, + screen right); time left holding straight after an obstacle */ float aim; /* 1.36: own aim point beside the player (m) */ float su, sx, sr; int sfound; /* 1.36: last obstacle seen ahead */} Zombie;   /* sz: personal size factor; st: 0 walks, 1 buried in a grave, 2 rising (rt s into it); trig: z at which it digs out; gib: 1 when the head was shot off; sp: time to the next neck spurt; hs: 0 for a normal zombie, else the sideways speed of a hunter (0.41); rx: how long a hunter has seen the player dodge */

/* Pre-rendered sprites (see tools/). Each has 4 mip levels; frames 0-15 walk, 16-19 fall, 20-25 reach. */
#define SPR_TYPES 8
/* The eight looks (assets/zombie0..7.zs). vlo..vhi: own walking speed in m/s, stride: metres per walk cycle (must match
   tools/zombie_blender.py, printed there as 'stride'), weight: share of spawns in percent (adds up to 100; women are
   types 2, 5, 6 and 7 = 45%). */
typedef struct { float vlo, vhi, stride; int weight; } ZType;
static const ZType ZT[SPR_TYPES] = {
    {0.60f, 0.95f, 1.009f, 18},   /* 0 man in bloodied shirt */
    {0.45f, 0.65f, 0.807f, 11},   /* 1 man in dark suit and tie (slow) */
    {1.60f, 2.40f, 1.682f, 10},   /* 2 woman in blouse (runner) */
    {1.40f, 2.10f, 1.626f, 10},   /* 3 man in hoodie, hood up (runner) */
    {0.75f, 1.20f, 1.256f, 16},   /* 4 bald man in torn undershirt and jeans (lurching walker) */
    {0.40f, 0.65f, 0.695f, 11},   /* 5 woman in torn dress, barefoot (slow, drags a leg) */
    {0.65f, 1.10f, 1.177f, 14},   /* 6 woman in jacket and jeans, ponytail (walker) */
    {0.38f, 0.55f, 0.617f, 10},   /* 7 older woman in cardigan and skirt (slow) */
};
#define SPR_LEVELS 4
#define SPR_FRAMES 39          /* most frames in a sheet: zombies 39 (SPR_ZOMBIE), stones 24, corn and fence 12 */
#define SPR_ZOMBIE 39
#define SPR_REACH 20           /* 0.96: frames 20-22 reach with the arm on the screen's right, 23-25 with the left: coming up, open, clawing */
#define SPR_WALK 16
#define SPR_SIDE 26            /* 1.15: frames 26-33 shuffle in profile, 34-35 stand, 36-38 turn; unmirrored they face the screen's right */
#define SPR_SIDEW 8
#define SPR_STAND 34
#define SPR_TURN 36
#define SPR_NSIDE 13
#define SPR_SIDEMIP 1          /* profile frames keep only mip levels 2 and 3 (86 rows and down): calm zombies are 18 m or more away */
#define SPR_NREACH 6
typedef struct {
    int w[SPR_LEVELS], h[SPR_LEVELS];
    float cw, ch, foot;                          /* canvas width, height and foot offset, metres */
    Uint16 *px[SPR_LEVELS][SPR_FRAMES];          /* RGB565, 0xF81F = transparent */
    Uint16 *span[SPR_LEVELS][SPR_FRAMES];        /* per row: first visible column, one past the last */
    int n;                                       /* frames in this sheet */
    Uint16 eye[SPR_WALK + SPR_NREACH + SPR_NSIDE][4];   /* zombies: x1, y1, x2, y2 in level 0 pixels; walk, reach, then profile frames */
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
static int corn_ok = 0, fence_ok = 0, stones_ok = 0, gate_ok = 0, veg = 2; /* 2 everything, 1 walls and trunks, 0 none; no button */

/* Pistol frames (assets/pistol.ps): 0 idle, 1 fire, 2 recoil, 3 slide returning, 4 reload mag half out, 5 reload mag going in, 6 empty (slide back),
   7 reload tilt halfway, 8 reload mag clear of the grip. Frames 4, 5 and 8 have the muzzle up and the gun canted, magazine in full view. */
#define PIS_FRAMES 15   /* 0.86: 12 reload pose without magazine, 13 empty magazine alone, 14 loaded magazine alone */
typedef struct { int w, h; Uint16 *px[PIS_FRAMES], *span[PIS_FRAMES]; const float (*muz)[4]; } GunArt;
static int next_gun(void);
static GunArt art_p, art_s, art_k, *art = &art_p;     /* 0.91: pistol and lupara (assets/shotgun.sg, `tools/shotgun_render.py`); `art` is the one being drawn */
#define SG_FRAMES 10     /* 0 cocked, 1 one hammer down, 2 both down, 3 half open, 4 open, 5 open empty, 6 two shells, 7 one shell, 8 whole gun (throw), 9 half open empty */
static int sg_ok = 0, sk_ok = 0;
#define SK_MAG 20          /* 1.38: Skorpion magazine, and what its crate gives */
#define SK_COOL 0.085f     /* about 700 rounds a minute while A is held */
#define SK_CHANCE 25       /* percent of crates, after the first */
static int pis_ok = 0;
typedef struct {
    Zombie zed[ZN];
    float camx, dist, time, hurt, cool, reload, kick, boxx, boxz, over;
    float hside;                             /* 0.56: near miss: which side the zombie passed on (+1 right, -1 left) times how close (0.6-1) */
    int boxpend;                             /* 0.54: the next crate is still far off: its lane is chosen when it comes within BOX_VIS */
    float draw, pick, msg;                   /* pistol rising (s left), green pickup flash, message fade */
    float intro;                             /* seconds into the wake-up intro; below 0: playing */
    int mag, spare, killer;
    float run0;                              /* 0.89: metres covered in the Hardcore intro, not counted in the score */
    float stg, stg_dir, stg_mag, stg_from, stg_pv;   /* 1.23: stagger: seconds since the hit (0: none), shove side (+1 right), strength, lean carried over, shove speed (m/s) */
    float vx;                                /* 1.25: sideways speed (m/s): steering builds up and dies away */
    float lean, leanv;                       /* 1.25: camera bank, -1..1 (+ steering right), and its rate */
    float gox, goy, govx, govy;              /* 1.25: how far the held gun trails the body (pixels), and its speed */
    float hop; int hopping;                  /* 0.33: seconds into the hop over a fence; hopping 0 when not hopping */
    float since, spl; unsigned fseed, splseed; int splk;   /* 0.40: seconds since the last shot, its random seed; blood on the screen (time left, seed, blobs) */
    float toss;                              /* 0.52: seconds into throwing the empty pistol away (0 = not throwing) */
    float tu, tx;                            /* 0.68: where the thrown pistol lands: distance along the run and sideways, metres */
    float chk;                               /* 0.60: seconds into checking the empty magazine before the throw (0 = not checking) */
    int wpn, twpn, have, smag[3], sspare[3], boxw;       /* 0.91: weapon in hand (0 pistol, 1 lupara), bits of those carried, ammo of the holstered one, what the next crate holds */
    float hint;                                   /* 1.09: seconds left of the other-weapon hint */
    int gun, msgk, boxside;                  /* gun: 0 empty-handed until the first crate; msgk: 0 pistol, 1 rounds; boxside: which side the parachute lies */
} Game;

static Game g;
/* ---- 0.33: the hop over a fence ----
   The player springs over each fence automatically: HOP_T s in the air (the fence passes under the camera in the middle),
   then a short dip as the knees give on landing. The eye rises by hop_h() metres (eyeh); objects are drawn from that height and
   hop_view() re-projects only the ground for it (0.35: it used to stretch the whole picture). */
#define HOP_T 0.70f
#define HOP_DOWN 0.20f        /* the crouch before the take-off */
#define TOSS_T 1.45f           /* 0.68: seconds from the jerk back until the pistol on the ground has been passed */
#define TOSS_LAND 0.62f        /* it hits the ground */
#define TOSS_Z 4.5f            /* this far ahead */
#define TOSS_X 1.4f            /* and this far to the right */
#define HOP_LAND 0.70f
#define HOP_H 0.75f           /* eye rise at the top of the jump, m */
#define HOP_CROUCH 0.22f      /* how far the knees load before the take-off, m */
#define HOP_SINK 0.42f        /* how far the weight sinks on landing, m */
#define HOP_HIT 0.13f         /* seconds from touch-down to the bottom of it */
/* 1.23: a hit that costs balance (graze, trunk, gravestone), in place of the old shake. The body is shoved away, leans and sinks,
   catches itself with a step, swings back past upright and settles. */
#define STG_T 1.05f      /* seconds, hit to settled */
#define STG_ROLL 0.09f   /* radians of lean at full strength (5 degrees) */
#define STG_PUSH 4.2f    /* shove speed (m/s) at full strength from a zombie; it covers about a sixth of this in metres */
#define STG_SOLID 3.0f   /* the same off a trunk or stone, on top of being held clear of it */
static float ease(float a) { a = a < 0 ? 0 : a > 1 ? 1 : a; return a * a * (3 - 2 * a); }
static float stg_lean(float t) {      /* signed, in units of full strength; + is toward the shove */
    static const float K[][2] = {{0, 0}, {0.17f, 1}, {0.55f, -0.10f}, {0.80f, 0}, {STG_T, 0}};
    if (g.stg <= 0 || t <= 0 || t >= STG_T) return 0;
    int i = 0; while (t > K[i + 1][0]) i++;
    float v = K[i][1] + (K[i + 1][1] - K[i][1]) * ease((t - K[i][0]) / (K[i + 1][0] - K[i][0]));
    return v * g.stg_mag + g.stg_from * (1 - ease(t / 0.17f));
}
static float stg_dip(float t) {       /* 0-1 times strength: how far the weight has sunk */
    if (g.stg <= 0 || t <= 0) return 0;
    return g.stg_mag * (t < 0.22f ? ease(t / 0.22f) : 1 - ease((t - 0.22f) / 0.65f));
}
static float stg_step(void) {         /* the foot that catches him, 0-1 times strength */
    float a = (g.stg - 0.42f) / 0.16f;
    return g.stg > 0 && a > 0 && a < 1 ? g.stg_mag * sinf(a * 3.14159265f) : 0;
}
/* 1.28: the Miyoo Mini's vibration motor is GPIO 48, on when low. It is only on or off, so a harder hit buzzes longer. */
static int vib_fd = -1;
static long long vib_off;                    /* when to stop (us); 0: the motor is off */
static long long vib_clock(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000000LL + t.tv_nsec / 1000; }
static void gpio_put(const char *path, const char *v) {
    int fd = open(path, O_WRONLY);
    if (fd < 0) return;
    if (write(fd, v, strlen(v)) < 0) {}
    close(fd);
}
static void vib_set(int on) {
    if (vib_fd >= 0 && write(vib_fd, on ? "0" : "1", 1) < 0) {}
    if (getenv("VIBLOG")) printf("vib %s\n", on ? "on" : "off");          /* test hook */
}
static void vib_open(void) {
    gpio_put("/sys/class/gpio/export", "48");                              /* fails harmlessly if already exported */
    gpio_put("/sys/class/gpio/gpio48/direction", "high");                  /* output, starting with the motor off */
    vib_fd = open("/sys/class/gpio/gpio48/value", O_WRONLY);
}
static void vib_pulse(int ms) {
    if (!opt_vib) return;
    long long end = vib_clock() + ms * 1000LL;
    if (!vib_off) vib_set(1);
    if (end > vib_off) vib_off = end;
}
static void vib_step(void) { if (vib_off && vib_clock() >= vib_off) { vib_set(0); vib_off = 0; } }
static void vib_close(void) { vib_set(0); vib_off = 0; if (vib_fd >= 0) close(vib_fd); vib_fd = -1; }
static void stagger(float dir, float mag, float speed) {
    vib_pulse(90 + (int)(150 * mag));      /* 1.28: graze, trunk, gravestone */
    float carry = stg_lean(g.stg) * g.stg_dir * dir;      /* already off balance: go on from there, no snap */
    g.stg = 0.0001f; g.stg_dir = dir; g.stg_mag = mag; g.stg_from = carry; g.stg_pv = speed * mag;
}
static float hop_h(void) {
    if (!g.hopping) return 0;
    float t = g.hop - HOP_DOWN;
    if (t < 0) return -HOP_CROUCH * sinf(g.hop / HOP_DOWN * 3.14159265f);
    if (t < HOP_T) { float p = t / HOP_T; return HOP_H * 4 * p * (1 - p); }
    t -= HOP_T;                                  /* comes down at the speed of the fall, stops hard, pushes up slowly */
    if (t < HOP_HIT) return -HOP_SINK * sinf(t / HOP_HIT * 1.5707963f);
    return -HOP_SINK * (1 - ease((t - HOP_HIT) / (HOP_LAND - HOP_HIT)));
}
/* 1.30: smooth curves through {seconds since the jump began, value} points */
static float hop_curve(const float (*k)[2], int n) {
    if (!g.hopping || g.hop <= k[0][0] || g.hop >= k[n - 1][0]) return 0;
    int i = 0; while (g.hop > k[i + 1][0]) i++;
    return k[i][1] + (k[i + 1][1] - k[i][1]) * ease((g.hop - k[i][0]) / (k[i + 1][0] - k[i][0]));
}
static float hop_pitch(void) {   /* the head, in pixels the picture moves down (+: looking up). Touch-down is at 0.90 */
    static const float K[][2] = {{0, 0}, {0.11f, -10}, {0.38f, 16}, {0.84f, -12}, {1.01f, -40}, {1.36f, 4}, {1.60f, 0}};
    return hop_curve(K, 7);
}
static float hop_gun(void) {     /* the held gun, pixels down: it lags on the way up, floats on the way down, drops on landing */
    static const float K[][2] = {{0, 0}, {0.11f, 12}, {0.20f, -3}, {0.36f, 24}, {0.62f, 0}, {0.86f, -14}, {1.06f, 46}, {1.40f, 6}, {1.60f, 0}};
    return hop_curve(K, 9) * (g.wpn == 1 ? 1.0f : 0.75f);
}
static float pace = 1;           /* 1.30: share of the run speed: the landing checks him, then he picks it up again */
#define RUN (SPEED * pace)
static float hop_pace(void) {
    float t = g.hop - HOP_DOWN - HOP_T;
    if (!g.hopping || t < 0) return 1;
    return 1 - 0.45f * (t < 0.08f ? ease(t / 0.08f) : 1 - ease((t - 0.08f) / (HOP_LAND - 0.08f)));
}
/* ---- 1.25: weight ---- */
#define STEER_V 4.5f         /* top sideways speed, m/s */
#define STEER_ON 32.0f       /* m/s^2 gaining speed (0.14 s to full) */
#define STEER_OFF 42.0f      /* m/s^2 stopping or turning back */
#define CAM_BANK 0.065f      /* radians of tilt at full steering (3.7 degrees) */
#define CAM_K 90.0f          /* the tilt's spring: stiffness */
#define CAM_C 19.0f          /* and damping (critical: it settles without swinging back) */
#define STRIDE 1.7f          /* metres per step */
#define GUN_IN 12            /* the guns rest this much further right, to leave room to swing left */
typedef struct { float k, c, side, sag, lag, bob, sway; } Heft;
/* spring stiffness and damping, pixels trailed and sagged at full steering, step lag (m), step bob and sway (px) */
static const Heft HEFT[2] = {{170, 16, 18, 6, 0.18f, 6, 4}, {85, 10, 25, 10, 0.36f, 10, 6}};   /* pistol, lupara */
static unsigned hashu(unsigned a);
/* Height of the body through the steps, -1 (foot just planted) to 0.7: it falls faster and faster, stops dead, and is pushed up. */
static float gait(float dist) {
    float s = dist / STRIDE, p = s - floorf(s), h;
    int n = (int)floorf(s);
    if (p >= 0.12f && p < 0.65f) h = -1 + 1.7f * ease((p - 0.12f) / 0.53f);
    else { float q = (p < 0.12f ? p + 0.35f : p - 0.65f) / 0.47f; h = 0.7f - 1.7f * q * q; }
    float a = (hashu((unsigned)n) % 1000) / 999.0f, b = (hashu((unsigned)n + 1) % 1000) / 999.0f;
    return h * (0.85f + 0.3f * (a + (b - a) * p));              /* no two steps quite alike */
}
static float step_weight(void) {                 /* 0 standing or jumping, 1 running: no footfalls in the air */
    float w = 1;
    if (g.hopping) w = g.hop < HOP_DOWN ? 1 - ease(g.hop / HOP_DOWN) : ease((g.hop - HOP_DOWN - HOP_T - 0.25f) / (HOP_LAND - 0.25f));
    return fminf(1, g.time) * w;
}
static void weight_step(float dt) {
    const Heft *h = &HEFT[g.wpn == 1 ? 1 : 0];
    float n = g.vx / STEER_V, tx = -h->side * n, ty = h->sag * fabsf(n);
    for (int i = 0; i < 2; i++) {                /* two half steps keep the springs steady if frames are long */
        float d = fminf(dt * 0.5f, 0.02f);
        g.leanv += ((n - g.lean) * CAM_K - g.leanv * CAM_C) * d;  g.lean += g.leanv * d;
        g.govx += ((tx - g.gox) * h->k - g.govx * h->c) * d;      g.gox += g.govx * d;
        g.govy += ((ty - g.goy) * h->k - g.govy * h->c) * d;      g.goy += g.govy * d;
    }
}
static void gun_carry(int wpn, int *x, int *y) {             /* where the held gun sits relative to its rest place */
    const Heft *h = &HEFT[wpn == 1 ? 1 : 0];
    float on = step_weight(), d = g.dist - h->lag;
    *x = GUN_IN + (int)lroundf(g.gox + on * h->sway * sinf(d / STRIDE * 3.14159265f));
    *y = (int)lroundf(g.goy - on * h->bob * gait(d));
}
#define I_TURN 3.5f
#define I_END 4.9f      /* 0.88: the turn lasts 1.4 s (was 0.8) */
static unsigned char *heli, *heli_cold;                      /* wreck lit by the fire (RGBA) and by the moon only (RGB) */
static Sprite brush;             /* assets/brush.zs: 0-5 shrubs, 6-9 ferns, 10-11 fallen logs */
static int brush_ok = 0, force_slim = 0;
static float bump = 0;
static long long split[3];      /* microseconds this second: ground and sky, sprites, pistol and HUD */
static unsigned char tex[64][64];
static Uint32 pal[H - HOR][16];
static SDL_Surface *buf;                /* what is being drawn on: the screen picture, or the canvas */
static SDL_Surface *canvas;             /* 1.51: the larger world picture (W x H) */
static int flip = DEFAULT_FLIP, best = 0, stress = 0, fx = 1, paused = 0, debug = 0;   /* fx: mist, vignette, far details (no button) */
static int SKY[3] = {42, 42, 62};          /* fog colour; assets/field.sc sets it (same value for the day phase) */

static long long now_us(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000000LL + t.tv_nsec / 1000;
}

/* ---- 1.02: packed assets. The card is the slow part of start-up, and most sprite pixels are the transparent key, so the large
   files are stored LZ4-compressed (tools/pack_assets.py): "ZLZ4", u32 size, u32 packed size, one LZ4 block. asset_open()
   unpacks into memory and hands back an ordinary FILE, so the loaders read it as before; a plain file is returned as it is. ---- */
static int lz4_unpack(const unsigned char *in, size_t n, unsigned char *out, size_t size) {
    const unsigned char *ip = in, *ie = in + n;
    unsigned char *op = out, *oe = out + size;
    while (ip < ie) {
        unsigned tok = *ip++, b;
        size_t len = tok >> 4;
        if (len == 15) do { if (ip >= ie) return 0; b = *ip++; len += b; } while (b == 255);
        if (len > (size_t)(ie - ip) || len > (size_t)(oe - op)) return 0;
        memcpy(op, ip, len); op += len; ip += len;
        if (ip >= ie) break;                                   /* the last sequence is literals only */
        if (ie - ip < 2) return 0;
        size_t off = ip[0] | (size_t)ip[1] << 8; ip += 2;
        if (!off || off > (size_t)(op - out)) return 0;
        len = tok & 15;
        if (len == 15) do { if (ip >= ie) return 0; b = *ip++; len += b; } while (b == 255);
        len += 4;
        if (len > (size_t)(oe - op)) return 0;
        const unsigned char *m = op - off;
        while (len > off) { memcpy(op, m, off); op += off; len -= off; off *= 2; }   /* a repeating run: double the copy each time */
        memcpy(op, m, len); op += len;
    }
    return op == oe;
}
typedef struct { unsigned char *d; size_t n, at; } Unpacked;
static ssize_t un_read(void *c, char *to, size_t len) {
    Unpacked *u = c;
    if (len > u->n - u->at) len = u->n - u->at;
    memcpy(to, u->d + u->at, len); u->at += len;
    return (ssize_t)len;
}
static int un_seek(void *c, off64_t *off, int whence) {
    Unpacked *u = c;
    off64_t to = *off + (whence == SEEK_CUR ? (off64_t)u->at : whence == SEEK_END ? (off64_t)u->n : 0);
    if (to < 0 || to > (off64_t)u->n) return -1;
    u->at = (size_t)to; *off = to;
    return 0;
}
static int un_close(void *c) { Unpacked *u = c; free(u->d); free(u); return 0; }
static FILE *asset_read(const char *name) {
    FILE *f = fopen(name, "rb");
    if (!f) return NULL;
    unsigned char hd[12];
    if (fread(hd, 1, 12, f) != 12 || memcmp(hd, "ZLZ4", 4)) { rewind(f); return f; }
    Uint32 size = hd[4] | hd[5] << 8 | hd[6] << 16 | (Uint32)hd[7] << 24;
    Uint32 packed = hd[8] | hd[9] << 8 | hd[10] << 16 | (Uint32)hd[11] << 24;
    Unpacked *u = NULL;
    unsigned char *in = NULL;
    if (size && size <= 64u << 20 && packed && packed <= 64u << 20) {
        u = calloc(1, sizeof *u); in = malloc(packed);
        if (u) u->d = malloc(size);
    }
    int ok = u && u->d && in && fread(in, 1, packed, f) == packed && lz4_unpack(in, packed, u->d, size);
    fclose(f); free(in);
    if (ok) {
        u->n = size;
        cookie_io_functions_t io = { un_read, NULL, un_seek, un_close };
        FILE *m = fopencookie(u, "rb", io);
        if (m) return m;
    }
    if (u) { free(u->d); free(u); }
    fprintf(stderr, "asset: cannot unpack %s\n", name);
    return NULL;
}

/* 1.03: a second thread reads and unpacks the assets in the order main() takes them, at most two files ahead (memory is
   short on the device), so card reading runs beside table building. Keep PRE_NAMES in the order of the loads in main().
   A name that is not listed, or a thread that cannot start, just means asset_open() reads the file itself. */
static const char *PRE_NAMES[] = { "menu.mn", "field.sc", "forest.sc", "graveyard.sc", "zombie0.zs", "zombie1.zs", "zombie2.zs",
    "zombie3.zs", "zombie4.zs", "zombie5.zs", "zombie6.zs", "zombie7.zs", "pistol.ps", "corn.zs", "fence.zs", "stones.zs",
    "gate.zs", "crypt.zs", "props.zs", "grass.zs", "bales.zs", "tractor.zs", "scarecrow.zs", "shotgun.sg", "skorpion.sk", "crate.zs",
    "brush.zs", "rise0.zs", "rise1.zs", "rise2.zs", "rise3.zs", "rise4.zs", "rise5.zs", "rise6.zs", "rise7.zs", "coffins.zs", "wall.cw", "heli.rgba", "close.zc", "pin.zc" };
#define PRE_N ((int)(sizeof PRE_NAMES / sizeof *PRE_NAMES))
static struct { FILE *f; long bytes; int done, taken; } pre[PRE_N];
static pthread_mutex_t pre_mx = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t pre_cv = PTHREAD_COND_INITIALIZER;
static pthread_t pre_th;
static int pre_on, pre_limit = 2, pre_quit;
static long pre_total, pre_got;
static void (*pre_tick)(int permille);
static void *pre_run(void *arg) {
    (void)arg;
    for (int i = 0; i < PRE_N; i++) {
        pthread_mutex_lock(&pre_mx);
        while (i >= pre_limit && !pre_quit) pthread_cond_wait(&pre_cv, &pre_mx);
        int quit = pre_quit;
        pthread_mutex_unlock(&pre_mx);
        if (quit) break;
        char path[64];
        snprintf(path, sizeof path, "assets/%s", PRE_NAMES[i]);
        FILE *f = asset_read(path);
        pthread_mutex_lock(&pre_mx);
        pre[i].f = f; pre[i].done = 1;
        pthread_cond_broadcast(&pre_cv);
        pthread_mutex_unlock(&pre_mx);
    }
    return NULL;
}
static void pre_start(void) {
    for (int i = 0; i < PRE_N; i++) {
        char path[64];
        snprintf(path, sizeof path, "assets/%s", PRE_NAMES[i]);
        FILE *f = fopen(path, "rb");
        if (!f) continue;
        if (!fseek(f, 0, SEEK_END)) pre[i].bytes = ftell(f);
        pre_total += pre[i].bytes;
        fclose(f);
    }
    pre_on = !pthread_create(&pre_th, NULL, pre_run, NULL);
}
static FILE *asset_open(const char *name) {
    int i = 0;
    while (i < PRE_N && strcmp(name + 7, PRE_NAMES[i])) i++;      /* past "assets/" */
    if (!pre_on || i == PRE_N || pre[i].taken) return asset_read(name);
    pthread_mutex_lock(&pre_mx);
    pre_limit = i + 3;
    pthread_cond_broadcast(&pre_cv);
    while (!pre[i].done) pthread_cond_wait(&pre_cv, &pre_mx);
    FILE *f = pre[i].f;
    pre[i].taken = 1;
    pthread_mutex_unlock(&pre_mx);
    pre_got += pre[i].bytes;
    if (pre_tick && pre_total) pre_tick((int)(pre_got * 900LL / pre_total));
    return f;
}
static void pre_stop(void) {
    if (!pre_on) return;
    pthread_mutex_lock(&pre_mx);
    pre_quit = 1;
    pthread_cond_broadcast(&pre_cv);
    pthread_mutex_unlock(&pre_mx);
    pthread_join(pre_th, NULL);
    for (int i = 0; i < PRE_N; i++) if (pre[i].f && !pre[i].taken) fclose(pre[i].f);
    pre_on = 0;
}

static float rnd(float a, float b) { return a + (b - a) * (rand() / (float)RAND_MAX); }

/* ---- 0.62: sound ----
   SDL 1.2 audio only (no SDL_mixer, so the build and the link line are unchanged). The sounds are 16-bit mono 44.1 kHz files in
   the .raw files in assets/sounds (made by tools/make_sounds.py from the mp3 files) and are loaded whole at start (1.4 MB). A small mixer in the
   audio callback plays up to SND_VOICES at once: each voice has its own left and right volume (pan), a pitch (linear interpolation),
   and an optional wait (so thunder can come after the flash and the magazine click can land when the magazine goes in).
   If the audio device cannot be opened, or a file is missing, the game runs silent as before. */
#define SND_RATE 44100
#define SND_BUF 1024          /* callback size in frames: 23 ms. If the v4 crackles raise to 2048 (adds 23 ms of delay) */
#define SND_VOICES 12
enum { SN_FIRE, SN_RELOAD, SN_MAGIN, SN_CROW, SN_NEAR, SN_THUNDER, SN_CATCH, SN_GROAN, SN_YELL, SN_STUMBLE, SN_CORN, SN_HEAD, SN_CLICK, SN_SGFIRE, SN_SGOPEN, SN_SGSHELL, SN_SKFIRE, SN_SKSLIDE, SN_N };
static const struct { const char *file; float gain; } SNF[SN_N] = {      /* gain evens out the loudness of the files */
    {"fire", 0.90f}, {"reload", 0.80f}, {"magin", 1.00f}, {"crow", 1.50f}, {"nearmiss", 1.50f}, {"thunder", 1.60f}, {"catch", 0.80f}, {"groan", 1.10f},
    {"yell", 0.90f}, {"stumble", 0.75f}, {"corn", 1.40f},                /* 0.65: the player's scream, a trunk or stone hit, a corn wall crossed */
    {"headshot", 1.15f},                                                   /* 0.68: a zombie's head blown off */
    {"click", 0.8f},
    {"sgfire", 1.60f}, {"sgopen", 1.00f}, {"sgshell", 1.25f},           /* 0.93: the lupara */
    {"skfire", 0.70f}, {"skslide", 1.10f},                               /* 1.39: the Skorpion */
};
#define SK_VOICES 4       /* most Skorpion shots sounding at once, so automatic fire leaves voices for everything else */
typedef struct { const short *d; int n, id, wait; unsigned long long pos; unsigned step; int vl, vr; } SVoice;     /* pos and step are 16.16 sample positions (pos is 64 bit: 32 bit would wrap after 1.5 s) */
static short *sn_d[SN_N];
static int sn_n[SN_N];
static SVoice sv[SND_VOICES];
static int snd_ok, snd_dev, snd_hold;                      /* usable, a real device is open, paused */
static float snd_master = 0.85f;
static int snd_trace;                                      /* test only (SNDDUMP set): print every sound that is started */
static float grn_t = 2.5f, crow_t = 6.0f;                    /* time to the next groan and the next crow call */

static void snd_mix(void *ud, Uint8 *stream, int len) {
    (void)ud;
    short *out = (short *)stream;
    int n = len / 4;                                       /* stereo frames */
    if (snd_hold) { memset(stream, 0, len); return; }
    while (n > 0) {
        int c = n > 512 ? 512 : n, acc[1024];
        memset(acc, 0, c * 2 * sizeof(int));
        for (int v = 0; v < SND_VOICES; v++) {
            SVoice *s = &sv[v];
            int i = 0;
            if (!s->d) continue;
            if (s->wait > 0) { if (s->wait >= c) { s->wait -= c; continue; } i = s->wait; s->wait = 0; }
            for (; i < c; i++) {
                unsigned long long ip = s->pos >> 16;
                if (ip + 1 >= (unsigned long long)s->n) { s->d = NULL; break; }
                int a = s->d[ip], b = s->d[ip + 1];
                int m = a + (((b - a) * (int)((s->pos >> 8) & 255)) >> 8);
                acc[2 * i] += (m * s->vl) >> 8; acc[2 * i + 1] += (m * s->vr) >> 8;
                s->pos += s->step;
            }
        }
        for (int i = 0; i < 2 * c; i++) {                  /* soft knee above 3/4 scale, hard stop at full scale */
            int x = acc[i];
            if (x > 24576) x = 24576 + ((x - 24576) >> 2); else if (x < -24576) x = -24576 + ((x + 24576) >> 2);
            out[i] = (short)(x > 32767 ? 32767 : x < -32768 ? -32768 : x);
        }
        out += 2 * c; n -= c;
    }
}

/* Play sound `id`: vol 0-1, pan -1 (left) to 1 (right), pitch 1 = as recorded, delay in seconds. The pan is the picture's left and right
   (the flipped device build turns the picture, not the world, so it needs nothing here). */
static int snd_playing(int id);
static void snd(int id, float vol, float pan, float pitch, float delay) {
    if (!snd_ok || id < 0 || id >= SN_N || !sn_d[id] || vol < 0.01f) return;
    if (pan < -1) pan = -1; else if (pan > 1) pan = 1;
    if (snd_trace) printf("snd %-8s vol %.2f pan %+.2f pitch %.2f delay %.2f\n", SNF[id].file, vol, pan, pitch, delay);
    float k = vol * SNF[id].gain * snd_master * (opt_vol / 10.0f) * 256.0f * 1.4142f;
    int vl = (int)(k * sqrtf((1 - pan) * 0.5f)), vr = (int)(k * sqrtf((1 + pan) * 0.5f));
    if (SND_VOICES < 1) return;
    SDL_LockAudio();
    int pick = -1, rest = 0x7fffffff;
    for (int v = 0; v < SND_VOICES; v++) {                 /* a free voice, else the one nearest to its end */
        if (!sv[v].d) { pick = v; break; }
        int left = sv[v].n - (int)(sv[v].pos >> 16);
        if (left < rest) { rest = left; pick = v; }
    }
    if (id == SN_SKFIRE && snd_playing(id) >= SK_VOICES) {   /* 1.39: the new shot replaces the oldest one */
        unsigned long long far = 0;
        for (int v = 0; v < SND_VOICES; v++) if (sv[v].d && sv[v].id == id && sv[v].pos >= far) { far = sv[v].pos; pick = v; }
    }
    SVoice *s = &sv[pick];
    s->d = sn_d[id]; s->n = sn_n[id]; s->id = id; s->pos = 0; s->vl = vl; s->vr = vr;
    s->step = (unsigned)(65536.0f * (pitch < 0.3f ? 0.3f : pitch > 3 ? 3 : pitch));
    s->wait = delay > 0 ? (int)(delay * SND_RATE) : 0;
    SDL_UnlockAudio();
}
static int snd_playing(int id) {                           /* voices of this sound that are playing or waiting */
    int c = 0;
    for (int v = 0; v < SND_VOICES; v++) if (sv[v].d && sv[v].id == id) c++;
    return c;
}
static void snd_stop_all(void) {
    SDL_LockAudio();
    for (int v = 0; v < SND_VOICES; v++) sv[v].d = NULL;
    SDL_UnlockAudio();
}
/* dump: test only (a file name): no device, the caller pulls the mixer itself, one frame at a time, and writes the result */
static void snd_init(int dump) {
    int ok = 0;
    for (int i = 0; i < SN_N; i++) {
        char p[128]; snprintf(p, sizeof p, "assets/sounds/%s.raw", SNF[i].file);
        FILE *f = asset_open(p);
        if (!f) continue;
        fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
        short *d = sz > 4 ? (short *)malloc((size_t)sz) : NULL;
        if (d && fread(d, 1, (size_t)sz, f) == (size_t)sz) { sn_d[i] = d; sn_n[i] = (int)(sz / 2); ok++; }
        else free(d);
        fclose(f);
    }
    if (!ok) { printf("sound: no files in assets/sounds, running silent\n"); return; }
    if (dump) { snd_ok = 1; return; }
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0) { printf("sound: audio init failed: %s\n", SDL_GetError()); return; }
    SDL_AudioSpec want;
    memset(&want, 0, sizeof want);
    want.freq = SND_RATE; want.format = AUDIO_S16SYS; want.channels = 2; want.samples = SND_BUF; want.callback = snd_mix;
    if (SDL_OpenAudio(&want, NULL) < 0) { printf("sound: cannot open the audio device: %s\n", SDL_GetError()); return; }
    snd_ok = snd_dev = 1;
    SDL_PauseAudio(0);
    printf("sound: device open, %d Hz stereo, %d frames per buffer\n", SND_RATE, SND_BUF);
}
static void snd_close(void) {
    if (snd_dev) SDL_CloseAudio();
    snd_ok = snd_dev = 0;
    for (int i = 0; i < SN_N; i++) { free(sn_d[i]); sn_d[i] = NULL; }
}
/* ---- 0.84/0.85: work whose pieces (screen rows, or columns for the corn walls) do not depend on each other is shared between
   the two cores. The main thread and one worker take bands of PAR_BAND until none are left. 0.85: if the worker has not woken
   by the time the main thread runs out of bands, the main thread goes on without it, so a late wake-up costs nothing.
   With one core, or if the worker cannot be made, the main thread does it all. ONECORE=1 in the environment forces that. ---- */
#define PAR_BAND 8
#define PAR_MIN_PX 12000          /* smaller jobs than about this many pixels are not worth waking the worker for */
typedef void (*RowFn)(int y0, int y1, const void *arg);
static struct {
    RowFn fn; const void *arg; int next, end, on, open, busy; unsigned seq;
    pthread_mutex_t mu; pthread_cond_t go, done;
} par = { .mu = PTHREAD_MUTEX_INITIALIZER, .go = PTHREAD_COND_INITIALIZER, .done = PTHREAD_COND_INITIALIZER };
static void par_take(void) {
    for (;;) {
        int y = __sync_fetch_and_add(&par.next, PAR_BAND);
        if (y >= par.end) return;
        par.fn(y, y + PAR_BAND < par.end ? y + PAR_BAND : par.end, par.arg);
    }
}
static void *par_worker(void *u) {
    (void)u;
    unsigned seen = 0;
    pthread_mutex_lock(&par.mu);
    for (;;) {
        while (!par.open || par.seq == seen) pthread_cond_wait(&par.go, &par.mu);
        seen = par.seq; par.busy = 1;
        pthread_mutex_unlock(&par.mu);
        par_take();
        pthread_mutex_lock(&par.mu);
        par.busy = 0;
        pthread_cond_signal(&par.done);
    }
    return NULL;
}
static void par_init(void) {
    pthread_t th;
    const char *one = getenv("ONECORE");
    if ((one && *one == '1') || sysconf(_SC_NPROCESSORS_ONLN) < 2) return;
    if (pthread_create(&th, NULL, par_worker, NULL)) return;
    pthread_detach(th);
    par.on = 1;
}
static void par_rows(RowFn fn, int y0, int y1, const void *arg) {
    if (y0 >= y1) return;
    if (!par.on || y1 - y0 <= PAR_BAND) { fn(y0, y1, arg); return; }
    pthread_mutex_lock(&par.mu);
    par.fn = fn; par.arg = arg; par.next = y0; par.end = y1; par.open = 1; par.seq++;
    pthread_cond_signal(&par.go);
    pthread_mutex_unlock(&par.mu);
    par_take();
    pthread_mutex_lock(&par.mu);
    par.open = 0;
    while (par.busy) pthread_cond_wait(&par.done, &par.mu);
    pthread_mutex_unlock(&par.mu);
}

/* 1.04: the finished picture is copied to the screen and flipped on its own thread while the next one is drawn, so that work no
   longer waits in front of the drawing. Two pictures take turns: the one being shown is never drawn into (present() waits for
   the last one first). On in the device build; SYNCFLIP=1 or ONECORE=1 turns it off; ASYNCFLIP=1 turns it on elsewhere. */
#ifndef ASYNC_FLIP
#define ASYNC_FLIP 0
#endif
static struct {
    pthread_t th; pthread_mutex_t mu; pthread_cond_t cv; SDL_Surface *screen, *job, *spare; int on, quit; long long us;
} pr = { .mu = PTHREAD_MUTEX_INITIALIZER, .cv = PTHREAD_COND_INITIALIZER };
static void show(SDL_Surface *frame) { SDL_BlitSurface(frame, NULL, pr.screen, NULL); SDL_Flip(pr.screen); }
static void *pr_run(void *u) {
    (void)u;
    pthread_mutex_lock(&pr.mu);
    for (;;) {
        while (!pr.job && !pr.quit) pthread_cond_wait(&pr.cv, &pr.mu);
        if (!pr.job) break;
        SDL_Surface *f = pr.job;
        pthread_mutex_unlock(&pr.mu);
        long long t = now_us();
        show(f);
        t = now_us() - t;
        pthread_mutex_lock(&pr.mu);
        pr.us += t; pr.job = NULL;
        pthread_cond_broadcast(&pr.cv);
    }
    pthread_mutex_unlock(&pr.mu);
    return NULL;
}
static void pr_start(SDL_Surface *screen) {
    const char *one = getenv("ONECORE"), *sync = getenv("SYNCFLIP"), *as = getenv("ASYNCFLIP");
    pr.screen = screen;
    if ((one && *one == '1') || (sync && *sync == '1') || !(ASYNC_FLIP || (as && *as == '1'))) return;
    if (sysconf(_SC_NPROCESSORS_ONLN) < 2 && !(as && *as == '1')) return;
    pr.spare = SDL_CreateRGBSurface(SDL_SWSURFACE, SW, SH, 32, buf->format->Rmask, buf->format->Gmask, buf->format->Bmask, 0);
    if (pr.spare && !pthread_create(&pr.th, NULL, pr_run, NULL)) pr.on = 1;
}
static void present(void) {                  /* show buf; on return buf is a picture that is free to draw into */
    if (!pr.on) { long long t = now_us(); show(buf); pr.us += now_us() - t; return; }
    pthread_mutex_lock(&pr.mu);
    while (pr.job) pthread_cond_wait(&pr.cv, &pr.mu);
    SDL_Surface *next = pr.spare;
    pr.spare = pr.job = buf;
    buf = next;
    pthread_cond_broadcast(&pr.cv);
    pthread_mutex_unlock(&pr.mu);
}
static void pr_stop(void) {
    if (!pr.on) return;
    pthread_mutex_lock(&pr.mu);
    pr.quit = 1;
    pthread_cond_broadcast(&pr.cv);
    pthread_mutex_unlock(&pr.mu);
    pthread_join(pr.th, NULL);          /* a picture still waiting is shown first */
    pr.on = 0;
}
static inline Uint32 rgb(int r, int gr, int b) {        /* 1.05: SDL_MapRGB for our 32-bit picture, without the library call */
    const SDL_PixelFormat *f = buf->format;
    return (Uint32)(Uint8)r << f->Rshift | (Uint32)(Uint8)gr << f->Gshift | (Uint32)(Uint8)b << f->Bshift;
}

static inline void mixpx(Uint32 *q, Uint32 fc, int a) {             /* blend toward fc by a/256 */
    Uint32 p = *q, inv = 256 - a;
    *q = ((((p & 0xFF00FF) * inv + (fc & 0xFF00FF) * a) >> 8) & 0xFF00FF) | ((((p & 0xFF00) * inv + (fc & 0xFF00) * a) >> 8) & 0xFF00);
}
static inline Uint32 scale3(Uint32 c, int f) {                     /* c * f/256 per channel, f 0-256, 0x00RRGGBB */
    return ((((c & 0xFF00FF) * f) >> 8) & 0xFF00FF) | ((((c & 0xFF00) * f) >> 8) & 0xFF00);
}
#ifdef __ARM_NEON
#include <arm_neon.h>
/* 0.90: the same arithmetic as mixpx() and scale3(), several pixels at a time (bit-identical) */
static inline void mix2(Uint32 *q, Uint32 fc, int a) {             /* mixpx on q[0] and q[1]; a must be 1-255 */
    uint16x8_t t = vmull_u8(vld1_u8((const uint8_t *)q), vdup_n_u8((uint8_t)(256 - a)));
    t = vmlal_u8(t, vreinterpret_u8_u32(vdup_n_u32(fc)), vdup_n_u8((uint8_t)a));
    vst1_u8((uint8_t *)q, vand_u8(vshrn_n_u16(t, 8), vreinterpret_u8_u32(vdup_n_u32(0xFFFFFF))));
}
static inline void scale4(Uint32 *q, uint16x8_t lo, uint16x8_t hi) {  /* 4 pixels, factors 0-256 per byte */
    uint8x16_t p = vld1q_u8((const uint8_t *)q);
    lo = vmulq_u16(vmovl_u8(vget_low_u8(p)), lo); hi = vmulq_u16(vmovl_u8(vget_high_u8(p)), hi);
    p = vcombine_u8(vshrn_n_u16(lo, 8), vshrn_n_u16(hi, 8));
    vst1q_u8((uint8_t *)q, vandq_u8(p, vreinterpretq_u8_u32(vdupq_n_u32(0xFFFFFF))));
}
#else
static inline void mix2(Uint32 *q, Uint32 fc, int a) { mixpx(q, fc, a); mixpx(q + 1, fc, a); }
#endif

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
    if (x + w > buf->w) w = buf->w - x;
    if (y + h > buf->h) h = buf->h - y;
    if (w <= 0 || h <= 0) return;
    SDL_Rect r = { flip ? buf->w - x - w : x, flip ? buf->h - y - h : y, w, h };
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
#define GRFAR 24.0f     /* 1.20: was 17; the last GRFADE m grow up from the ground, so nothing pops in */
#define GRFADE 5.0f
#define GRLOW 12.0f     /* 1.20: low filler tufts grow in between this and 3 m closer */
#define GRHALF 4.5f     /* 1.20: wild grass beyond this is drawn at 320x240 */
#define GRWIND 0.05f    /* 1.20: how far the tips sway (m) */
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
/* 1.43: 8 x 8 ordered dither against colour and light banding. An offset of -2..+1 levels per pixel, about one step of a 6-bit screen. */
static const unsigned char BAYER[8][8] = {
    { 0,32, 8,40, 2,34,10,42}, {48,16,56,24,50,18,58,26}, {12,44, 4,36,14,46, 6,38}, {60,28,52,20,62,30,54,22},
    { 3,35,11,43, 1,33, 9,41}, {51,19,59,27,49,17,57,25}, {15,47, 7,39,13,45, 5,37}, {63,31,55,23,61,29,53,21} };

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
static float gravef(float u)  { return scenef(SC_GRAVE, u, -2, 12, -6, -1); }        /* gravestones and giant trees: from the entrance gate to the exit gate */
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

/* The next graveyard gate ahead of `from`, on the way in or (0.37) on the way out. */
static int next_gate(float from, float *u) {
    float gu = 0;
    int have = next_entry(from, SC_GRAVE, SC_FOREST, &gu) || next_entry(from, SC_GRAVE, SC_FIELD, &gu);
    for (int m = (int)(from / BLOCK); m <= (int)(from / BLOCK) + 1; m++) {
        float x = m * BLOCK - FENCE_BACK;
        if (m > 0 && sc_order[(m - 1) % sc_n] == SC_GRAVE && x > from && (!have || x < gu)) { gu = x; have = 1; }
    }
    *u = gu;
    return have;
}
#define GATE_HALF 2.1f   /* 1.17: half width of the open way between the pillars */

/* 0.33: the next fence ahead of `from`: one long wooden fence 3 m before the forest is entered and FENCE_EXIT m before it is left.
   The player hops it (see hop_h). */
#define FENCE_EXIT 22.0f
#define FENCE_CORN 10.0f   /* 1.18: m after the field boundary; the first corn comes at about 12 m */
static int next_fence(float from, float *u) {
    int n0 = (int)floorf(from / BLOCK), found = 0;
    float best = 1e30f;
    if (n0 < 1) n0 = 1;
    for (int n = n0; n < n0 + 2 * sc_n + 3; n++) {
        int a = sc_order[n % sc_n], b = sc_order[(n - 1) % sc_n];
        float c = a == SC_FOREST && b != SC_FOREST ? n * BLOCK - FENCE_BACK : b == SC_FOREST && a != SC_FOREST ? n * BLOCK - FENCE_EXIT
                  : a == SC_FIELD && b != SC_FIELD && b != SC_GRAVE ? n * BLOCK + FENCE_CORN : -1;   /* 1.18: never on top of the graveyard gate */
        if (c > from && c < best) { best = c; found = 1; }
    }
    if (found) *u = best;
    return found;
}

/* Reads one scene file into a Ground. The main scene (field) also provides the sky and the fog colour. */
static int load_scene(const char *name, Ground *gd, int main_scene) {
    FILE *f = asset_open(name);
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
        hd[5] != GLV || hd[6] != SKW || hd[7] != SHOR + 1 || hd[8] != SKCOL || hd[9] < 1) goto bad;
    long need = 24 + NG * 3 + (long)SKW * (SHOR + 1) + 3 + (SHOR + 1) * 6;
    for (int lv = 0; lv < GLV; lv++) for (int lu = 0; lu < GLU; lu++) need += (long)(GW >> lu) * (GH >> lv);
    if (size < need) goto bad;
    unsigned char *p = blob + 24;
    memcpy(gd->col, p, NG * 3); p += NG * 3;
    for (int lv = 0; lv < GLV; lv++)
        for (int lu = 0; lu < GLU; lu++) { gd->tex[lv][lu] = p; p += (GW >> lu) * (GH >> lv); }
    const unsigned char *tex_end = p, *sky_img = p, *fog, *clr;
    p += SKW * (SHOR + 1);
    fog = p; p += 3;                                         /* phase 0: fog colour, then the sky row colours */
    clr = p;
    for (long i = 0; i < (long)SKW * (SHOR + 1); i++) if (sky_img[i] >= SKCOL) goto bad;
    for (const unsigned char *q = gd->tex[0][0]; q < tex_end; q++) if (*q >= NG) goto bad;   /* every level, so no stray index can read outside a palette */
    if (main_scene) {
        /* 1.51: the canvas has more sky rows than the art, so the art is stretched evenly over them (horizon to horizon) */
        static unsigned char tall[(HOR + 1) * SKW];
        for (int y = 0; y <= HOR; y++) {
            int sr = (y * SHOR + HOR / 2) / HOR;
            memcpy(tall + y * SKW, sky_img + (long)sr * SKW, SKW);
            memcpy(skyclr[y], clr + sr * 6, 6);
        }
        skyimg = tall;
        for (int i = 0; i < 3; i++) SKY[i] = fog[i] + (i == 0 ? 8 : i == 1 ? 10 : 13);     /* fog is a little paler than the file value */
    }
    gd->blob = blob;
    return 1;
bad:
    free(blob);
    return 0;
}

/* Rebuilds everything that depends on the fog colour. Row tables first, then the fogged palettes. */
static void build_scene(void) {
    nfog = (int)(EYE * F / GFAR);                             /* ground rows 1..nfog (beyond GFAR m) are plain fog; 0.36: was FAR_Z (45 m), which made a flat band */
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
            f *= 0.86f + 0.12f * ramp(EYE * F / r, 25.0f, 120.0f);   /* 0.36: far ground is never quite plain fog, so it does not vanish before the horizon */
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
#define MCX (405 + MX)          /* moon centre on the screen, pixels */
#define MCY (28 + MY)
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

/* Sky: the cloud image and the moon's glow are drawn at 320x240 (1.06: one colour per 2 x 2 block), the moon's light is
   dimmed smoothly by the cloud and brightens the cloud edges that face the moon, and stars show through where the cloud is
   thin. The moon disc and the stars are small and stay at full height. */
static int no_moon = 0, hide_hud = 0;
static int hard;                 /* 0 normal, 1 hardcore; kept across reset() */
static int no_vig;          /* 0.88: set while a view for the intro turn is made: no screen-fixed shading or held items */
static int pan_have;        /* 0.88: which of those views are made (bits) */
static float sky_off;       /* 0.88: sky time shift for a side view */
#ifdef __ARM_NEON
/* 1.37: sky_rows() for eight 2 x 2 blocks, with the same sums. q: the leftmost of the 16 screen pixels they cover. */
static inline void sky_block8(const Uint32 *c, const unsigned char *s, const unsigned char *sn, int side, const Uint32 *moonp,
                              Uint32 *q, int row2) {
    uint32x4_t a = vdupq_n_u32(0), b = a;
    a = vld1q_lane_u32(c + s[0], a, 0); a = vld1q_lane_u32(c + s[1], a, 1); a = vld1q_lane_u32(c + s[2], a, 2); a = vld1q_lane_u32(c + s[3], a, 3);
    b = vld1q_lane_u32(c + s[4], b, 0); b = vld1q_lane_u32(c + s[5], b, 1); b = vld1q_lane_u32(c + s[6], b, 2); b = vld1q_lane_u32(c + s[7], b, 3);
    if (moonp) {
        uint8x8x4_t m = vld4_u8((const uint8_t *)moonp);              /* blue, green, red, unused */
        uint8x8_t v = vld1_u8(s), e = vqsub_u8(v, vhadd_u8(vld1_u8(s + side), vld1_u8(sn))), top = vdup_n_u8(0xFC);
        uint16x8_t f = vminq_u16(vmlal_u8(vsubq_u16(vdupq_n_u16(256), vmull_u8(v, vdup_n_u8(3))), e, vdup_n_u8(70)), vdupq_n_u16(256));
        uint8x8_t lit = vorr_u8(vorr_u8(vtst_u8(m.val[0], top), vtst_u8(m.val[1], top)), vtst_u8(m.val[2], top));
        uint8x8_t mb = vand_u8(vshrn_n_u16(vmulq_u16(vmovl_u8(m.val[0]), f), 8), lit);
        uint8x8_t mg = vand_u8(vshrn_n_u16(vmulq_u16(vmovl_u8(m.val[1]), f), 8), lit);
        uint8x8_t mr = vand_u8(vshrn_n_u16(vmulq_u16(vmovl_u8(m.val[2]), f), 8), lit);
        uint8x8x2_t bg = vzip_u8(mb, mg), r0 = vzip_u8(mr, vdup_n_u8(0));
        uint16x4x2_t lo = vzip_u16(vreinterpret_u16_u8(bg.val[0]), vreinterpret_u16_u8(r0.val[0]));
        uint16x4x2_t hi = vzip_u16(vreinterpret_u16_u8(bg.val[1]), vreinterpret_u16_u8(r0.val[1]));
        a = vaddq_u32(a, vreinterpretq_u32_u16(vcombine_u16(lo.val[0], lo.val[1])));
        b = vaddq_u32(b, vreinterpretq_u32_u16(vcombine_u16(hi.val[0], hi.val[1])));
    }
    if (flip) {                                                      /* the picture is drawn turned 180 degrees */
        uint32x4_t ra = vrev64q_u32(a), rb = vrev64q_u32(b);
        a = vcombine_u32(vget_high_u32(rb), vget_low_u32(rb));
        b = vcombine_u32(vget_high_u32(ra), vget_low_u32(ra));
    }
    uint32x4x2_t l = vzipq_u32(a, a), r = vzipq_u32(b, b);            /* each block is two pixels wide */
    vst1q_u32(q, l.val[0]); vst1q_u32(q + 4, l.val[1]); vst1q_u32(q + 8, r.val[0]); vst1q_u32(q + 12, r.val[1]);
    if (row2) { q += row2; vst1q_u32(q, l.val[0]); vst1q_u32(q + 4, l.val[1]); vst1q_u32(q + 8, r.val[0]); vst1q_u32(q + 12, r.val[1]); }
}
#endif
static void dither_row(Uint32 *p, int y) {      /* 1.43: p: one whole screen row */
    unsigned char up[32], down[32];
    for (int i = 0; i < 32; i++) {
        int d = (BAYER[y & 7][i / 4] >> 4) - 2;
        up[i] = (i & 3) < 3 && d > 0 ? d : 0; down[i] = (i & 3) < 3 && d < 0 ? -d : 0;
    }
    int x = 0;
#ifdef __ARM_NEON
    uint8x16_t u0 = vld1q_u8(up), u1 = vld1q_u8(up + 16), d0 = vld1q_u8(down), d1 = vld1q_u8(down + 16);
    for (; x + 8 <= W; x += 8) {
        uint8_t *q = (uint8_t *)(p + x);
        vst1q_u8(q, vqsubq_u8(vqaddq_u8(vld1q_u8(q), u0), d0));
        vst1q_u8(q + 16, vqsubq_u8(vqaddq_u8(vld1q_u8(q + 16), u1), d1));
    }
#endif
    unsigned char *q = (unsigned char *)p;
    for (int i = x * 4; i < W * 4; i++) { int v = q[i] + up[i & 31] - down[i & 31]; q[i] = v < 0 ? 0 : v > 255 ? 255 : v; }
}
static void sky_rows(int b0, int b1, const void *arg) {      /* 1.06: block rows, two screen rows each */
    int base = *(const int *)arg;
    for (int b = b0; b < b1; b++) {
        int y = b * 2, two = y < HOR;                            /* the last block of the sky is one row high */
        const Uint32 *c = skypal[y];
        const unsigned char *s = skyimg + y * SKW;
        int yn = y + (y < MCY ? 1 : -1);
        const unsigned char *sn = skyimg + clampi(yn, 0, HOR) * SKW;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        int row2 = (flip ? -buf->pitch : buf->pitch) / 4;   /* the second row of the block, in pixels */
        for (int x = 0; x < W / 2; ) {
#ifdef __ARM_NEON
            int xn = (base + x) & (SKW - 1), side = x < MCX / 2 ? 1 : -1;
            /* 1.37: eight blocks at once. The cloud bytes must not wrap round the image and must all be on one side of the moon. */
            if (x + 8 <= W / 2 && xn >= 1 && xn + 9 <= SKW && (side < 0 || x + 8 <= MCX / 2)) {
                sky_block8(c, s + xn, sn + xn, side, no_moon ? NULL : moon[y] + x, p + (flip ? W - 16 - 2 * x : 2 * x), two ? row2 : 0);
                x += 8;
                continue;
            }
#endif
            int xi = (base + x) & (SKW - 1);
            int v = s[xi];
            Uint32 col = c[v], m = no_moon ? 0 : moon[y][x];
            if (m & 0xFCFCFC) {
                int e = v - ((s[(xi + (x < MCX / 2 ? 1 : -1)) & (SKW - 1)] + sn[xi]) >> 1);   /* thicker than the side that faces the moon */
                int f = 256 - v * 3 + (e > 0 ? e * 70 : 0);
                if (f > 256) f = 256;
                col += scale3(m, f);
            }
            int i = flip ? W - 2 - 2 * x : 2 * x;
            p[i] = p[i + 1] = col;
            if (two) p[i + row2] = p[i + row2 + 1] = col;
            x++;
        }
        for (int r = y; r <= y + two; r++) {                     /* the moon disc: clouds dim it, the glow is under it */
            int j = r - (MCY - MR - 1);
            if (no_moon || j < 0 || j >= 2 * MR + 3) continue;
            Uint32 *q0 = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - r : r) * buf->pitch);
            for (int k = 0; k < MPW; k++) {
                int a = mda[j][k];
                if (!a) continue;
                int x = MCX / 2 - MPW / 2 + k, v = s[(base + x) & (SKW - 1)];
                a = a * (256 - v * 3) >> 8;
                int ii = flip ? W - 2 - 2 * x : 2 * x;
                Uint32 dc = mdc[j][k];
                for (int q = 0; q < 2; q++) mixpx(&q0[ii + q], dc, a);
            }
        }
        if (!hard)                                              /* Hardcore dithers in the flashlight pass */
            for (int r = y; r <= y + two; r++) dither_row((Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - r : r) * buf->pitch), r);
    }
}
static void sky_scene(float t) {
    int base = (SKW / 2 - 160 + (int)(t * SKY_DRIFT)) & (SKW - 1);
    par_rows(sky_rows, 0, HOR / 2 + 1, &base);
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
typedef struct { float camx; int one; } GroundArg;
static void ground_rows(int r0, int r1, const void *arg) {
    float camx = ((const GroundArg *)arg)->camx, w[4];
    int one = ((const GroundArg *)arg)->one;
    for (int r = r0; r < r1; r++) {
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
static void ground_scene(float camx) {
    rect(0, HOR + 1, W, nfog, rgb(SKY[0], SKY[1], SKY[2]));
    /* Whole view inside one scene (no boundary within the ground's reach, plus the 5 m blend): skip the per-row weights. */
    int nbd = (int)floorf((g.dist + FAR_Z + 6.0f) / BLOCK), one = -1;
    if (sc_n < 2) one = sc_order[0];
    else if (nbd * BLOCK < g.dist - 3.0f) one = sc_order[nbd % sc_n];
    GroundArg a = { camx, one };
    par_rows(ground_rows, nfog + 1, H - HOR, &a);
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
        FILE *f = asset_open(name);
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
                if (hd[0] == SPR_ZOMBIE && fr >= SPR_SIDE && l < SPR_SIDEMIP) {   /* 1.15: never seen this close: not kept */
                    free(px); free(sg); sp->px[l][fr] = sp->span[l][fr] = NULL; continue;
                }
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

/* 1.32: pictures cropped to their contents (assets/rise0-7.zs, coffins.zs; tools/pack_rise.py). ox: middle of the crop right of the
   anchor, m; hx, hy: head right of the anchor and above the ground, m; eyes the same. */
#define RG_N 18                 /* frames out of the ground */
#define RC_N 14                 /* frames out of the casket, for each of its two angles */
#define RISE_N (RG_N + 2 * RC_N)
#define COF_N 14                /* coffins.zs: 0, 1 the two riser caskets, 2.. scenery */
typedef struct { Sprite s; float ox, hx, hy, ex[2], ey[2]; int headx, heady; } Cut;
static Cut rcut[SPR_TYPES][RISE_N], ccut[COF_N];
static int rise_ok;
static int load_cuts(const char *name, Cut *c, int want) {
    FILE *f = asset_open(name);
    if (!f) return 0;
    char magic[4]; unsigned short hd[5];
    if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "RS01", 4) || fread(hd, 2, 5, f) != 5 || hd[0] != want || !hd[3]) { fclose(f); return 0; }
    float ppm = hd[3], below = hd[4] / 1000.0f;
    for (int i = 0; i < want; i++, c++) {
        unsigned short m[10];
        if (fread(m, 2, 10, f) != 10 || !m[2] || !m[3] || m[2] > 1024 || m[3] > 1024) { fclose(f); return 0; }
        Sprite *sp = &c->s;
        sp->n = 1; sp->cw = m[2] / ppm; sp->ch = m[3] / ppm; sp->foot = below - (hd[2] - m[1] - m[3]) / ppm;
        for (int l = 0; l < SPR_LEVELS; l++) {
            int w = m[2] >> l, h = m[3] >> l;
            if (w < 1) w = 1;
            if (h < 1) h = 1;
            sp->w[l] = w; sp->h[l] = h;
            Uint16 *px = malloc(w * h * 2), *sg = malloc(h * 4);
            if (!px || !sg || fread(px, 2, w * h, f) != (size_t)(w * h)) { fclose(f); return 0; }
            for (int y = 0; y < h; y++) {
                const Uint16 *row = px + y * w;
                int lo = 0, hi = w;
                while (lo < hi && row[lo] == 0xF81F) lo++;
                while (hi > lo && row[hi - 1] == 0xF81F) hi--;
                sg[y * 2] = lo; sg[y * 2 + 1] = hi;
            }
            sp->px[l][0] = px; sp->span[l][0] = sg;
        }
        c->ox = (m[0] + m[2] * 0.5f - hd[1] * 0.5f) / ppm;
        c->hx = (m[4] - hd[1] * 0.5f) / ppm; c->hy = (hd[2] - m[5]) / ppm - below;
        c->headx = m[4] - m[0]; c->heady = m[5] - m[1];
        for (int e = 0; e < 2; e++) {
            c->ex[e] = m[6 + e * 2] ? (m[6 + e * 2] - hd[1] * 0.5f) / ppm : 0;
            c->ey[e] = m[6 + e * 2] ? (hd[2] - m[7 + e * 2]) / ppm - below : -9;
        }
    }
    fclose(f);
    return 1;
}
static void load_rise(void) {
    rise_ok = load_cuts("assets/coffins.zs", ccut, COF_N);
    for (int t = 0; rise_ok && t < SPR_TYPES; t++) {
        char name[64];
        snprintf(name, sizeof name, "assets/rise%d.zs", t);
        rise_ok = load_cuts(name, rcut[t], RISE_N);
    }
}

/* 0.37: old stones have settled: tip every variant a little about its foot (some one way, some the other, a few badly). */
static void lean_sheet(Sprite *sp) {
    static const signed char deg[8] = {-7, 4, -3, 9, 2, -11, 6, -4};
    for (int fr = 0; fr < sp->n; fr++) {
        float a = deg[fr % 8] * 0.0174533f, ca = cosf(a), sa = sinf(a);
        for (int l = 0; l < SPR_LEVELS; l++) {
            int w = sp->w[l], h = sp->h[l];
            float px0 = w * 0.5f, py0 = h - sp->foot / sp->ch * h;
            Uint16 *src = sp->px[l][fr], *dst = malloc(w * h * 2), *sg = sp->span[l][fr];
            if (!dst) return;
            for (int y = 0; y < h; y++) {
                int lo = w, hi = 0;
                for (int x = 0; x < w; x++) {
                    float dx = x - px0, dy = y - py0;
                    int u = (int)floorf(px0 + dx * ca + dy * sa + 0.5f), v = (int)floorf(py0 - dx * sa + dy * ca + 0.5f);
                    Uint16 c = (unsigned)u < (unsigned)w && (unsigned)v < (unsigned)h ? src[v * w + u] : 0xF81F;
                    dst[y * w + x] = c;
                    if (c != 0xF81F) { if (x < lo) lo = x; hi = x + 1; }
                }
                sg[y * 2] = hi ? lo : 0; sg[y * 2 + 1] = hi;
            }
            sp->px[l][fr] = dst; free(src);
        }
    }
}

static int load_sprites(void) {
    for (int t = 0; t < SPR_TYPES; t++) {
        char name[64];
        snprintf(name, sizeof name, "assets/zombie%d.zs", t);
        if (!load_sheet(name, &spr[t]) || spr[t].n != SPR_ZOMBIE) return 0;
    }
    return 1;
}

static int load_gun(const char *path, GunArt *a, int nf) {
    FILE *f = asset_open(path);
    if (!f) return 0;
    unsigned short hd[3]; char magic[4];
    if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "PS01", 4) || fread(hd, 2, 3, f) != 3 ||
        hd[0] != nf || hd[1] < 1 || hd[1] > W || hd[2] < 1 || hd[2] > H) { fclose(f); return 0; }
    a->w = hd[1]; a->h = hd[2];
    for (int fr = 0; fr < nf; fr++) {
        Uint16 *px = malloc(a->w * a->h * 2), *sg = malloc(a->h * 4);
        if (!px || !sg || fread(px, 2, a->w * a->h, f) != (size_t)(a->w * a->h)) { fclose(f); return 0; }
        for (int y = 0; y < a->h; y++) {
            const Uint16 *row = px + y * a->w;
            int lo = 0, hi = a->w;
            while (lo < hi && row[lo] == 0xF81F) lo++;
            while (hi > lo && row[hi - 1] == 0xF81F) hi--;
            sg[y * 2] = lo; sg[y * 2 + 1] = hi;
        }
        a->px[fr] = px; a->span[fr] = sg;
    }
    fclose(f);
    return 1;
}

#define X565(c) ((((Uint32)(c) & 0xF800) << 8) | (((Uint32)(c) & 0x07E0) << 5) | (((Uint32)(c) & 0x1F) << 3))

static Sprite grass;
/* 1.20: smooth 0-1 noise over the field (x, u in world metres): where the wild grass grows thick */
static float grass_patch(float x, float u) {
    float fx = x / 5.0f + 1000.0f, fu = u / 6.0f;
    int ix = (int)fx, iu = (int)fu;
    fx -= ix; fu -= iu;
    float v[4];
    for (int k = 0; k < 4; k++) v[k] = (hashu((unsigned)(ix + (k & 1)) * 7919u + (unsigned)(iu + (k >> 1)) * 104729u) >> 7 & 255) / 255.0f;
    float a = v[0] + (v[1] - v[0]) * fx, b = v[2] + (v[3] - v[2]) * fx;
    float t = (a + (b - a) * fu - 0.5f) * 1.7f + 0.55f;
    return t < 0 ? 0 : t > 1 ? 1 : t;
}
static Sprite bales, tractor, scare;       /* assets/bales.zs, tractor.zs, scarecrow.zs (tools/farm_gen.py) */
static int bales_ok = 0, tractor_ok = 0, scare_ok = 0;
#define TRCELL 110.0f   /* open field: one tractor per this many metres */
#define SCCELL 20.0f    /* corn: one scarecrow per this many metres */
#define FTCELL 6.0f     /* forest: falling-tree candidates */
static unsigned char zb[H][W / 2];  /* corn wall depth per pixel pair, metres * 8; 255 = no wall */
static const float MUZT[15][4] = {      /* per pistol frame: muzzle x, y in the sprite, and the unit vector the barrel points along on screen (`pistol_render.py X 2 --muzzle`) */
    {101.4f, 148.9f, -0.845f, -0.534f},   /* 0 idle */
    {102.5f, 137.0f, -0.800f, -0.600f},   /* 1 fire */
    {104.0f, 116.2f, -0.751f, -0.660f},   /* 2 recoil */
    {102.5f, 137.0f, -0.800f, -0.600f},   /* 3 slide returning */
    {200.6f,  42.5f, -0.435f, -0.900f},   /* 4-8: reload, no flash */
    {200.6f,  42.5f, -0.435f, -0.900f},
    {101.4f, 148.9f, -0.845f, -0.534f},   /* 6 empty */
    {140.7f,  80.9f, -0.609f, -0.793f},
    {200.6f,  42.5f, -0.435f, -0.900f},
    {200.6f,  42.5f, -0.435f, -0.900f}, {200.6f,  42.5f, -0.435f, -0.900f}, {200.6f,  42.5f, -0.435f, -0.900f},      /* 9-11: loaded magazine */
    {200.6f,  42.5f, -0.435f, -0.900f}, {200.6f,  42.5f, -0.435f, -0.900f}, {200.6f,  42.5f, -0.435f, -0.900f},      /* 12-14: gun and magazine apart */
};
static const float MUZK[15][4] = {      /* the Skorpion (`skorpion_render.py X 2 --muzzle`) */
    {84.6f,141.5f,-0.837f,-0.547f}, {85.3f,127.5f,-0.792f,-0.610f}, {86.6f,100.9f,-0.751f,-0.660f}, {85.3f,127.5f,-0.792f,-0.610f}, {187.2f,33.3f,-0.419f,-0.908f}, {187.2f,33.3f,-0.419f,-0.908f}, {84.6f,141.5f,-0.837f,-0.547f}, {127.3f,69.5f,-0.598f,-0.801f}, {187.2f,33.3f,-0.419f,-0.908f}, {187.2f,33.3f,-0.419f,-0.908f}, {187.2f,33.3f,-0.419f,-0.908f}, {187.2f,33.3f,-0.419f,-0.908f}, {187.2f,33.3f,-0.419f,-0.908f}, {187.2f,33.3f,-0.419f,-0.908f}, {187.2f,33.3f,-0.419f,-0.908f}
};
static const float MUZS[SG_FRAMES][4] = {     /* the same for the lupara (printed by `shotgun_render.py`) */
    {136.6f, 137.7f, -0.676f, -0.737f}, {136.6f, 137.7f, -0.676f, -0.737f}, {136.6f, 137.7f, -0.676f, -0.737f},
    {136.8f, 99.9f, -0.638f, -0.770f}, {156.4f, 70.1f, -0.570f, -0.822f}, {156.4f, 70.1f, -0.570f, -0.822f},
    {156.4f, 70.1f, -0.570f, -0.822f}, {156.4f, 70.1f, -0.570f, -0.822f}, {37.1f, 157.3f, -0.976f, -0.218f},
    {136.8f, 99.9f, -0.638f, -0.770f},      /* 9: as frame 3 */
};
static unsigned char lz[H][W];      /* 0.73: depth of what each pixel shows, metres * 8; 255 = no object (ground or sky). For the flashlight */
static unsigned char zq(float z) { return z * 8 > 254 ? 254 : (unsigned char)(z * 8); }

/* Night grading is applied once to the loaded pixels, so it costs nothing per frame. */
typedef struct { Uint16 *p; int n, r, gr, b; } TintArg;
#define TINT_CHUNK 1024
static void tint_rows(int y0, int y1, const void *arg) {
    const TintArg *A = arg;
    Uint16 *p = A->p;
    int r = A->r, gr = A->gr, b = A->b, end = y1 * TINT_CHUNK < A->n ? y1 * TINT_CHUNK : A->n;
    for (int i = y0 * TINT_CHUNK; i < end; i++) {
        unsigned c = p[i];
        if (c == 0xF81F) continue;
        c = ((c >> 11) * r >> 8) << 11 | (((c >> 5) & 63) * gr >> 8) << 5 | ((c & 31) * b >> 8);
        p[i] = c == 0xF81F ? c ^ 1 : c;
    }
}
static void tint(Uint16 *p, int n, int r, int gr, int b) {
    TintArg a = { p, n, r, gr, b };
    par_rows(tint_rows, 0, (n + TINT_CHUNK - 1) / TINT_CHUNK, &a);   /* 1.02: both cores; small pictures stay on one */
}
static void tint_sheet(Sprite *sp, int r, int gr, int b) {
    for (int l = 0; l < SPR_LEVELS; l++)
        for (int fr = 0; fr < sp->n; fr++) if (sp->px[l][fr]) tint(sp->px[l][fr], sp->w[l] * sp->h[l], r, gr, b);
}

/* Moonlight from behind the scene (0.23): the moon is ahead and high, so the edges of things that face up (and a little right)
   catch cold light. Added once to the loaded pixels, in every mip level: a one-pixel edge, so it costs nothing per frame. */
/* 0.87: the edge is for moonlight only. The flashlight turned it into a white outline, so every changed pixel is noted
   and Hardcore puts the plain colour back (rim_set()). */
typedef struct { Uint16 *p, plain, moon; } RimPx;
static RimPx *rimpx;
static int rim_n, rim_cap, rim_on = 1;
static void rim_set(int on) {
    if (on == rim_on) return;
    rim_on = on;
    for (int i = 0; i < rim_n; i++) *rimpx[i].p = on ? rimpx[i].moon : rimpx[i].plain;
}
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
                    if (rim_n == rim_cap) {
                        int cap = rim_cap ? rim_cap * 2 : 65536;
                        RimPx *q = realloc(rimpx, (size_t)cap * sizeof *q);
                        if (q) rimpx = q, rim_cap = cap;
                    }
                    Uint16 moon = (Uint16)(c == 0xF81F ? c ^ 1 : c);
                    if (rim_n < rim_cap) rimpx[rim_n++] = (RimPx){ &px[y * w + x], px[y * w + x], moon };
                    px[y * w + x] = moon;
                }
        }
}

/* Scaled sprite draw: picks the smallest mip level that is still big enough, samples nearest,
   visits only the visible span of each row, blends toward the fog colour by fa/256, and writes
   rotated if the picture is flipped. */
static void shadow(int cx, int foot, float s, float rm, float z);
static float torch_lean;         /* the beam and the thrown shadows swing a little with the steering */
static int torch_pow = 256;      /* 0.89: the lamp's output, x/256 (below 256 only in the Hardcore intro) */
static int torch_shx, torch_shy, torch_low;   /* 0.89: shaking the flashlight (pixels); how far the body is still below its place */
static float lie_k(float t);
static void cast_sprite(const Sprite *sp, int fr, int cx, float s, float z, int mir);
static Uint32 fcol[W / 8 + 2];           /* fog colour by screen column: brighter toward the moon (0.27) */
static int fglow = 1;
static float mgl[W / 8 + 2];             /* moon glow by 8-px column, 0-1 */
static inline Uint32 fog_at(int x) {
    if (!fglow) return rgb(SKY[0], SKY[1], SKY[2]);
    return fcol[x < 0 ? 0 : x >= W ? W / 8 - 1 : x >> 3];
}
static unsigned hashu(unsigned a);
/* 1.04: corn and forest trees are drawn at 320x240: one colour per 2 x 2 screen block. (bx, by) is the block; each of its two
   rows still tests the depth buffer, so anything nearer hides it as before. */
static inline void put2(int bx, int by, Uint32 c, unsigned char d) {
    for (int y = by * 2; y < by * 2 + 2; y++) {
        if (zb[y][bx] < d) continue;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch) + (flip ? W - 2 - 2 * bx : 2 * bx);
        p[0] = p[1] = c; lz[y][2 * bx] = lz[y][2 * bx + 1] = d;
    }
}
static int spr_half = 0;         /* set by world() round the corn plants */
static int tr_half = 0;          /* set by world() round the forest trees */
/* 0.40: a hole in the next sprite drawn (level 0 pixels, before mirroring): the head that was shot off. The upper part is cut clean,
   the lower part of the circle is filled with torn red neck. */
static int hole_on = 0, hole_x, hole_y, hole_rx, hole_ry;
static int sclip = 100000;       /* 0.33: sprite rows from this screen row down are not drawn (a zombie coming out of the ground) */
typedef struct {
    const Sprite *sp; const Uint16 *src, *spans; const int *xmap;
    int sw, l, x0, y0, xa, xb, xs, ys, zd, hstep, step, foot, fk, mir, sway, dh; Uint32 fogc; unsigned char depth;
} SprArg;
static void sprite_rows(int y0r, int y1r, const void *arg) {
    const SprArg *A = arg;
    const Sprite *sp = A->sp; const Uint16 *src = A->src, *spans = A->spans; const int *xmap = A->xmap;
    int sw = A->sw, l = A->l, x0 = A->x0, y0 = A->y0, xa = A->xa, xb = A->xb, xs = A->xs, ys = A->ys, zd = A->zd, hstep = A->hstep;
    int step = A->step, foot = A->foot, fk = A->fk, mir = A->mir; Uint32 fogc = A->fogc; unsigned char depth = A->depth;
    for (int y = y0r; y < y1r; y++) {
        int sy = (int)(((long long)y * ys) >> 16);
        int a = spans[sy * 2], b = spans[sy * 2 + 1];
        if (a >= b) continue;                                  /* nothing visible in this row */
        if (mir) { int t = a; a = sw - b; b = sw - t; }
        /* destination columns that can land inside [a, b), with a column of margin each side */
        int lo = (int)((((long long)a << 16) + xs - 1) / xs) - 1, hi = (int)((((long long)b << 16) - 1) / xs) + 2;
        if (lo < xa) lo = xa;
        if (hi > xb) hi = xb;
        int yy = y0 + y, xo = x0;
        if (A->sway) {                                         /* 1.20: wind: rows move more the higher they are */
            int up = A->dh - y;
            xo += (int)((long long)A->sway * up * up / ((long long)A->dh * A->dh));
            if (lo < -xo) lo = -xo;
            if (hi > W - xo) hi = W - xo;
        }
        if (lo >= hi) continue;
        const Uint16 *row = src + sy * sw;
        int xx = xo + lo;
        unsigned rfa = fk < 0 ? (unsigned)-fk : (unsigned)(fog_q(zd, ((foot - yy) * hstep) >> 16) * fk) >> 8;
        unsigned inv = 256 - rfa, frb = (fogc & 0xFF00FF) * rfa, fg = (fogc & 0xFF00) * rfa;
        Uint32 *d = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - yy : yy) * buf->pitch) + (flip ? W - 1 - xx : xx);
        if (hole_on) {
            int hyl = hole_y >> l, ryl = (hole_ry >> l) + 1, rxl = (hole_rx >> l) + 1, hxl = (mir ? sp->w[0] - hole_x : hole_x) >> l, hdy = sy - hyl;
            if (hdy >= -ryl && hdy <= ryl) {
                float tt = (float)hdy / ryl, half = rxl * sqrtf(1 - tt * tt) * (0.86f + (hashu((unsigned)(sy * 31 + l * 7)) & 255) / 1500.0f);
                int hlo = hxl - (int)half, hhi = hxl + (int)half;
                for (int x = lo; x < hi; x++, d += step) {
                    unsigned c = row[xmap[x]];
                    if (c == 0xF81F || zb[yy][(xo + x) >> 1] < depth) continue;
                    int u = xmap[x];
                    Uint32 p;
                    if (u > hlo && u < hhi) {
                        if (hdy * 10 < ryl * 3) continue;                          /* the head is gone */
                        unsigned n = hashu((unsigned)(u * 73 + sy * 131 + l));
                        int r = 62 + (int)(n & 31) + hdy * 44 / ryl + ((n >> 8) % 23 == 0 ? 70 : 0);   /* torn neck, a few wet highlights */
                        p = ((Uint32)r << 16) | ((Uint32)(4 + ((n >> 5) & 7)) << 8) | 9;
                    } else p = X565(c);
                    Uint32 rb = (((p & 0xFF00FF) * inv + frb) >> 8) & 0xFF00FF;
                    Uint32 gg = (((p & 0xFF00) * inv + fg) >> 8) & 0xFF00;
                    *d = rb | gg;
                    lz[yy][xo + x] = depth;
                }
                continue;
            }
        }
        if (rfa == 0) {
            for (int x = lo; x < hi; x++, d += step) { unsigned c = row[xmap[x]]; if (c != 0xF81F && zb[yy][(xo + x) >> 1] >= depth) { *d = X565(c); lz[yy][xo + x] = depth; } }
        } else {
            for (int x = lo; x < hi; x++, d += step) {
                unsigned c = row[xmap[x]];
                if (c == 0xF81F || zb[yy][(xo + x) >> 1] < depth) continue;
                Uint32 p = X565(c);
                Uint32 rb = (((p & 0xFF00FF) * inv + frb) >> 8) & 0xFF00FF;
                Uint32 gg = (((p & 0xFF00) * inv + fg) >> 8) & 0xFF00;
                *d = rb | gg;
                lz[yy][xo + x] = depth;
            }
        }
    }
}
/* rows here are block rows (screen row / 2); the source is sampled at the middle of each block; no head hole (plants only) */
static void sprite_half_rows(int b0, int b1, const void *arg) {
    const SprArg *A = arg;
    const Sprite *sp = A->sp; const int *xmap = A->xmap;
    int sw = A->sw, x0 = A->x0, y0 = A->y0, xa = A->xa, xb = A->xb, xs = A->xs, ys = A->ys, zd = A->zd, fk = A->fk, mir = A->mir;
    (void)sp;
    for (int by = b0; by < b1; by++) {
        int yy = by * 2 + 1, y = yy - y0;
        int sy = (int)(((long long)y * ys) >> 16);
        int a = A->spans[sy * 2], b = A->spans[sy * 2 + 1];
        if (a >= b) continue;
        if (mir) { int t = a; a = sw - b; b = sw - t; }
        int lo = (int)((((long long)a << 16) + xs - 1) / xs) - 1, hi = (int)((((long long)b << 16) - 1) / xs) + 2;
        if (lo < xa) lo = xa;
        if (hi > xb) hi = xb;
        int xo = x0;
        if (A->sway) {
            int up = A->dh - y;
            xo += (int)((long long)A->sway * up * up / ((long long)A->dh * A->dh));
            if (lo < -xo) lo = -xo;
            if (hi > W - xo) hi = W - xo;
        }
        if (lo >= hi) continue;
        const Uint16 *row = A->src + sy * sw;
        unsigned rfa = fk < 0 ? (unsigned)-fk : (unsigned)(fog_q(zd, ((A->foot - yy) * A->hstep) >> 16) * fk) >> 8;
        unsigned inv = 256 - rfa, frb = (A->fogc & 0xFF00FF) * rfa, fg = (A->fogc & 0xFF00) * rfa;
        for (int bx = (xo + lo) >> 1, end = (xo + hi) >> 1; bx < end; bx++) {
            unsigned c = row[xmap[bx * 2 + 1 - xo]];
            if (c == 0xF81F) continue;
            Uint32 p = X565(c);
            if (rfa) p = ((((p & 0xFF00FF) * inv + frb) >> 8) & 0xFF00FF) | ((((p & 0xFF00) * inv + fg) >> 8) & 0xFF00);
            put2(bx, by, p, A->depth);
        }
    }
}
static float spr_tall = 1.0f;     /* 1.19: stretches the next sprite upward, width unchanged */
static int spr_sway = 0;          /* 1.20: moves the top of the next sprite sideways (pixels), its foot stays */
static void sprite(const Sprite *sp, int frame, int cx, int foot, float s, float z, int fk, Uint32 fogc, unsigned char depth, int mir) {
    static int xmap[1024];          /* fk: fog strength /256; negative: a flat tint of -fk (hit flash) */
    int dw = (int)(sp->cw * s + .5f), dh = (int)(sp->ch * s * spr_tall + .5f);
    if (dw < 2 || dh < 2 || dw > 1000) return;
    int x0 = cx - dw / 2, y0 = foot + (int)(sp->foot * s * spr_tall) - dh;
    int xa = x0 < 0 ? -x0 : 0, xb = x0 + dw > W ? W - x0 : dw;
    int ya = y0 < 0 ? -y0 : 0, yb = y0 + dh > H ? H - y0 : dh;
    if (y0 + yb > sclip) yb = sclip - y0;
    if (spr_sway) xa = 0, xb = dw;                                 /* 1.20: each row is clipped where it lands */
    if (xa >= xb || ya >= yb || x0 + dw + abs(spr_sway) <= 0 || x0 - abs(spr_sway) >= W) return;
    int l = 0, need = spr_half ? (dh + 1) / 2 : dh;               /* at half resolution a smaller mip level is enough */
    while (l + 1 < SPR_LEVELS && sp->h[l + 1] >= need) l++;
    while (l + 1 < SPR_LEVELS && !sp->px[l][frame]) l++;          /* 1.15: a profile frame has only its small levels */
    const Uint16 *src = sp->px[l][frame], *spans = sp->span[l][frame];
    int sw = sp->w[l], sh = sp->h[l];
    int xs = (sw << 16) / dw, ys = (sh << 16) / dh;
    for (int x = xa; x < xb; x++) xmap[x] = (int)(((long long)x * xs) >> 16), xmap[x] = mir ? sp->w[l] - 1 - xmap[x] : xmap[x];
    int zd = fog_zd(z), hstep = (int)(z / F * 10 * 65536);
    int step = flip ? -1 : 1;
    SprArg A = { sp, src, spans, xmap, sw, l, x0, y0, xa, xb, xs, ys, zd, hstep, step, foot, fk, mir, spr_sway, dh, fogc, depth };
    if (spr_half) {
        int b0 = (y0 + ya) >> 1, b1 = (y0 + yb) >> 1;
        if ((xb - xa) * (yb - ya) >= PAR_MIN_PX) par_rows(sprite_half_rows, b0, b1, &A);
        else sprite_half_rows(b0, b1, &A);
    } else if ((xb - xa) * (yb - ya) >= PAR_MIN_PX) par_rows(sprite_rows, ya, yb, &A);
    else sprite_rows(ya, yb, &A);
}

#define R(dx, up, w, h, c) rect(cx + (int)((dx) * s), foot - (int)((up) * s), (int)((w) * s), (int)((h) * s), c)
static Uint16 *closeup;
static void blob(int cx, int cy, int rx, int ry, Uint32 col, int amax, unsigned char depth);
static void thick_line(int x0, int y0, int x1, int y1, int r, Uint32 col, int a);
#define RISE_T 4.0f      /* seconds a zombie takes to crawl out of its grave and stand (1.32: was 3.0) */
#define BOX_T 3.2f       /* 1.32: seconds to sit up and climb out of a casket (its rt runs RISE_T / BOX_T as fast) */
#define CRAWL_M 0.8f     /* 1.32: ground it covers while crawling out */
#define RISE_BODY 0.35f   /* 0.61: the first part is only the earth moving and a hand; the body comes up after this */
#define STIR_T 1.0f      /* 0.61: the grave heaves for this long before the digging starts */
/* 0.61: Soil round a zombie that is coming up. Lumps of loose earth lie along the lip of the grave and hide the line where the figure
   is cut off; clods are thrown up when the hand breaks through and again as the body heaves; soil clings to the cloth and falls off as
   it climbs out. re: 0 buried, 1 out; feet: screen row of the feet (below the ground line while it rises); body: its screen height. */
static void grave_dirt(int cx, int ground, int feet, float s, float body, float re, const Zombie *q) {
    float t = q->rt, z = q->z;
    unsigned char d = zq(z);
    Uint32 soil = fogged(34, 28, 24, z), lit = fogged(84, 74, 64, z), clod = fogged(58, 50, 43, z), wet = fogged(42, 35, 30, z);
    int al = (int)(240 * (1 - re * re * re));
    for (int i = 0; al > 8 && i < 7; i++) {
        unsigned h = hashu((unsigned)i * 131 + 7);
        float ox = ((int)(h & 255) / 127.5f - 1) * 0.62f, r = 0.22f + ((h >> 8) & 63) / 63.0f * 0.14f, hy = 0.07f + ((h >> 14) & 31) / 31.0f * 0.08f;
        blob(cx + (int)(ox * s), ground - (int)(hy * 0.4f * s), (int)(r * s) + 1, (int)(hy * s) + 1, i & 1 ? soil : wet, al, d);
        blob(cx + (int)((ox - 0.03f) * s), ground - (int)(hy * 0.9f * s), (int)(r * 0.55f * s) + 1, (int)(hy * 0.45f * s) + 1, lit, al * 9 / 20, d);
    }
    for (int i = 0; i < 18; i++) {                                      /* clods thrown up: when the hand breaks out and as the body heaves */
        unsigned h = hashu((unsigned)i * 7919 + 13);
        float tt = t - 0.25f - ((h >> 16) & 31) * 0.055f, vx = ((h & 255) / 127.5f - 1) * 1.3f, vy = 1.4f + ((h >> 8) & 255) / 255.0f * 2.4f;
        if (tt < 0) continue;
        float up = vy * tt - 4.9f * tt * tt;
        if (up < 0) continue;                                           /* back on the ground */
        int sz = (int)(0.05f * s * (1 + ((h >> 24) & 3) * 0.4f)), x = cx + (int)(vx * tt * s), y = ground - (int)((up + 0.1f) * s);
        if (sz < 2) sz = 2;
        if (x > 0 && x < W - 4 && y > 0 && y < H - 4 && zb[y][x >> 1] >= d) rect(x, y, sz, sz, (h >> 5) & 1 ? clod : soil);
    }
    if (re < 0.97f) {
        float sh = body * re;                                           /* height of the part that is out of the ground */
        for (int i = 0; sh > 5 && i < 4; i++) {                         /* soil smeared on the cloth, fading as it is shaken off */
            unsigned h = hashu((unsigned)i * 977 + 3);
            int y = feet - (int)(body * (0.18f + 0.22f * i)), x = cx + (int)(((int)(h & 255) / 127.5f - 1) * 0.16f * s);
            if (y < ground - 3) blob(x, y, (int)(0.15f * s) + 1, (int)(0.09f * s) + 1, soil, (int)(125 * (1 - re)), d);
        }
        for (int i = 0; sh > 8 && i < 10; i++) {                        /* soil falling off the shoulders */
            float ph = t * 2.7f + i * 0.37f;
            int k = (int)ph;
            float f = ph - k;
            unsigned h = hashu((unsigned)i * 97 + (unsigned)k * 13);
            float hy = ((h >> 4) & 255) / 255.0f * sh * 0.85f;
            int x = cx + (int)(((int)(h & 255) / 127.5f - 1) * 0.30f * s), y = ground - (int)(hy * (1 - f * f));
            if (x > 0 && x < W - 3 && y > 0 && y < ground - 1 && zb[y][x >> 1] >= d) rect(x, y, 2, 2, (h >> 9) & 1 ? clod : soil);
        }
    }
}
/* 0.40: where the head is, in level 0 sprite pixels (before mirroring). Walking frames: from the eyes. Falling frames (16-19):
   the HEADPX lines printed by tools/zombie_blender.py (0.98: all looks are one height, so they differ only by a pixel). */
static const short HFALL[SPR_TYPES][4][2] = {
    {{125, 65}, {125, 106}, {121, 171}, {119, 253}},
    {{124, 65}, {124, 106}, {120, 171}, {118, 253}},
    {{125, 65}, {125, 106}, {121, 171}, {119, 253}},
    {{125, 65}, {125, 106}, {121, 171}, {119, 253}},
    {{126, 65}, {126, 106}, {122, 171}, {120, 253}},
    {{124, 65}, {124, 106}, {120, 171}, {118, 253}},
    {{125, 65}, {125, 106}, {121, 171}, {119, 253}},
    {{124, 65}, {124, 106}, {119, 171}, {118, 253}},
};
/* 1.31: heading limits (rad) and turn rate (rad/s) */
#define HD_STEER 0.35f    /* angling in toward the player */
#define HD_AVOID 0.52f    /* most that the front view walks at */
#define HD_PIVOT 0.60f
#define HD_PROFILE 0.96f
#define HD_ACROSS 1.5708f
#define HD_RATE 1.4f
#define SKIRT_LOOK 4.5f   /* starts to turn this early (m) */
#define SKIRT_SIDE 1.0f   /* fastest walk across (m/s) */
static int reach_frame(const Zombie *q);
/* 1.32: the picture of a zombie that is lying in its casket or getting up; how far through (0-1) in *pp */
static const Cut *rise_cut(const Zombie *q, float *pp) {
    float t0 = q->box ? 0 : RISE_BODY, p = q->st == 1 ? 0 : (q->rt - t0) / (RISE_T - t0);
    p = p < 0 ? 0 : p > 1 ? 1 : p;
    if (pp) *pp = p;
    int n = q->box ? RC_N : RG_N, i = (int)(p * n);
    if (i >= n) i = n - 1;
    return &rcut[q->type][q->box ? RG_N + q->var * RC_N + i : i];
}
/* 1.15: the profile or turning frame of a living zombie that has not yet come round, else -1. */
static int side_frame(const Zombie *q) {
    if (q->st != 0 || q->side || g.over > 0) return -1;
    if (!q->calm && q->turn <= 0) {      /* 1.31: walking across: profile; in between: the 60 degree pivot */
        float a = fabsf(q->hd);
        return a > HD_PROFILE ? SPR_SIDE + (int)q->phase % SPR_WALK / (SPR_WALK / SPR_SIDEW) : a > HD_PIVOT ? SPR_TURN + 1 : -1;
    }
    if (q->calm) {
        if (q->wx != 0) return SPR_SIDE + (int)q->phase % SPR_WALK / (SPR_WALK / SPR_SIDEW);
        return SPR_STAND + (((int)(g.time * 0.45f + q->wob)) % 3 == 0);        /* now and then the head hangs */
    }
    if (q->turn > 0) { int k = (int)((TURN_T - q->turn) * 3 / TURN_T); return SPR_TURN + (k < 0 ? 0 : k > 2 ? 2 : k); }
    return -1;
}
/* 1.31: a zombie walking across is mirrored by the way it heads, else by its own mir */
static int zmir(const Zombie *q) { return !q->calm && q->turn <= 0 && side_frame(q) >= 0 ? q->hd < 0 : q->mir; }
/* where a frame's eyes are stored (fall frames have none: frame 0 stands in) */
static int eye_index(int fr) {
    return fr < SPR_WALK ? fr : fr >= SPR_SIDE ? SPR_WALK + SPR_NREACH + fr - SPR_SIDE : fr >= SPR_REACH ? SPR_WALK + fr - SPR_REACH : 0;
}
static void head_px(const Zombie *q, int *x, int *y) {
    const Sprite *sp = &spr[q->type];
    if (q->hp > 0) {
        int fr = side_frame(q);
        fr = eye_index(fr >= 0 ? fr : q->side && q->st == 0 ? reach_frame(q) : (int)q->phase % SPR_WALK);   /* the leaning or turned head */
        *x = (sp->eye[fr][0] + sp->eye[fr][2]) / 2; *y = (sp->eye[fr][1] + sp->eye[fr][3]) / 2 - 1;
    } else {
        int d = (int)(q->fall * 4 / 0.6f);
        if (d > 3) d = 3;
        *x = HFALL[q->type][d][0]; *y = HFALL[q->type][d][1];
    }
}
/* The same point in the world: x across (like Zombie.x), y metres above the ground. */
static void head_world(const Zombie *q, float *wx, float *wy) {
    if (q->st == 2 && rise_ok) { const Cut *c = rise_cut(q, NULL); *wx = q->x + (q->mir ? -c->hx : c->hx); *wy = c->hy; return; }
    int hx, hy;
    head_px(q, &hx, &hy);
    const Sprite *sp = &spr[q->type];
    if (zmir(q)) hx = sp->w[0] - hx;
    *wx = q->x + (hx - sp->w[0] * 0.5f) * sp->ch / sp->h[0] * q->sz;
    *wy = q->sz * (sp->ch * (1 - (float)hy / sp->h[0]) - sp->foot);
}
static void limb(float xa, float ya, float xb, float yb, float t0, float t1, Uint32 c, unsigned char d);
static Uint32 *pxp(int x, int y);
/* 0.96: the reach is pre-rendered (tools/zombie_blender.py). q->side is the side on the screen; a mirrored sprite swaps the arms, so it
   takes the other set. The arm comes up over the first half of REACH_T, then the hand opens and claws. */
static int reach_frame(const Zombie *q) {
    int set = (q->side > 0) != (q->mir != 0) ? 0 : 3;
    int stage = q->at < REACH_T * 0.5f ? 0 : q->at < REACH_T ? 1 : 1 + (((int)((q->at - REACH_T) * 5.0f + q->wob)) & 1);
    return SPR_REACH + set + stage;
}
static void draw_cut(const Cut *c, int cx, int ground, float s, float z, int mir, int fk, Uint32 fogc) {
    sprite(&c->s, 0, cx + (int)((mir ? -c->ox : c->ox) * s), ground, s, z, fk, fogc, zq(z), mir);
}
/* 1.32: lying in the casket, sitting up and climbing out, or crawling out of the ground and standing. (cx, ground, z): its anchor. */
static void riser(const Zombie *q, int cx, int ground, float z) {
    float s = F / z, p;
    const Cut *c = rise_cut(q, &p);
    if (q->st == 2 && !q->box && q->rt < RISE_BODY) return;     /* only the earth moves */
    int fk = 256;
    Uint32 fogc = fog_at(cx);
    if (q->flash > 0) { fogc = rgb(150, 30, 25); fk = -150; }
    if (!q->box) shadow(cx, ground, s, 0.55f * p, z);
    if (q->gib && q->hp <= 0) { hole_on = 1; hole_x = q->mir ? c->s.w[0] - c->headx : c->headx;   /* the hole code mirrors it back */ hole_y = c->heady; hole_rx = 10; hole_ry = 12; }
    draw_cut(c, cx, ground, s, z, q->mir, fk, fogc);
    hole_on = 0;
    if (!q->box && p < 0.5f) grave_dirt(cx, ground, ground, s, 0, p * 2, q);
    if (q->hp > 0 && q->st == 2 && z > 3 && z < 28) {                  /* pale eyes that carry through the fog */
        int size = z < 9 ? 3 : 2, lum = 225 - (int)(z * 4);
        Uint32 col = rgb(lum, lum + 15, lum - 20);
        for (int e = 0; e < 2; e++) {
            if (c->ey[e] < 0.12f) continue;                              /* still under the ground, or the face is turned away */
            int x = cx + (int)((q->mir ? -c->ex[e] : c->ex[e]) * s) - size / 2, y = ground - (int)(c->ey[e] * s) - 1;
            if (x >= 0 && x + size <= W && y >= 0 && y < H - 1 && zb[y][x >> 1] >= zq(z)) rect(x, y, size, 2, col);
        }
    }
}
static void zombie(const Zombie *q, float camx) {
    if (g.over > 0 && closeup && q == &g.zed[g.killer]) return;   /* drawn as the close-up instead */
    if (rise_ok && q->st != 0) {
        if (q->st == 2 || q->box) riser(q, W / 2 + (int)((q->x - camx) * F / q->z), HOR + (int)(eyeh * F / q->z), q->z);
        return;
    }
    if (spr_ok) {
        float s = F / q->z;
        int d = (int)(q->fall * 4 / 0.6f);
        int fr = q->hp > 0 ? (int)q->phase % SPR_WALK : SPR_WALK + (d > 3 ? 3 : d);
        if (q->side && q->hp > 0 && q->st == 0 && g.over <= 0) fr = reach_frame(q);
        int sf = q->hp > 0 ? side_frame(q) : -1;
        if (sf >= 0) fr = sf;
        int fk = 256, cx = W / 2 + (int)((q->x - camx) * s);
        Uint32 fogc = fog_at(cx);
        if (q->flash > 0) { fogc = rgb(150, 30, 25); fk = -150; }
        const Sprite *sp = &spr[q->type];
        int foot = HOR + (int)(eyeh * s), ground = foot;
        float ss = s * q->sz;                                  /* personal size: the feet stay on the ground line */
        shadow(cx, ground, s, 0.48f, q->z);
        if (!(g.over > 0 && lie_k(g.over) > 0.01f)) cast_sprite(sp, fr, cx, ss, q->z, zmir(q));
        if (q->gib && q->hp <= 0) { int hx, hy; head_px(q, &hx, &hy); hole_on = 1; hole_x = hx; hole_y = hy; hole_rx = 21; hole_ry = 24; }   /* no head */
        spr_half = q->z > ZHALF && !hole_on;                  /* 1.36: the head hole needs full resolution */
        sprite(sp, fr, cx, foot, ss, q->z, fk, fogc, zq(q->z), zmir(q));
        spr_half = 0;
        hole_on = 0;
        if (q->hp > 0 && q->z > 3 && q->z < 28) {             /* pale eyes that carry through the fog */
            float m = sp->ch * ss / sp->h[0];                 /* screen pixels per sprite pixel */
            int size = q->z < 9 && (sf < 0 || sf >= SPR_TURN) ? 3 : 2, lum = 225 - (int)(q->z * 4);
            Uint32 c = rgb(lum, lum + 15, lum - 20);
            for (int e = 0; e < 2; e++) {
                int ef = eye_index(fr), px = sp->eye[ef][e * 2], py = sp->eye[ef][e * 2 + 1];
                if (zmir(q)) px = sp->w[0] - px;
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
    int foot = HOR + (int)(eyeh * s);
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
static unsigned char *wtex[4][3];     /* 0.39: variants 0-1 outer faces, 2-3 darker inner planes */
static Uint32 wpal[4][34][32];       /* [shade: 0 normal, 1 moonlit top, 2 dark foot, 3 side away from the moon][0..31 fog levels, 32 and 33 darkened for very close corn] */
static int wall_ok = 0;

static unsigned hashu(unsigned a) { a ^= a >> 16; a *= 0x7feb352dU; a ^= a >> 15; a *= 0x846ca68bU; return a ^ (a >> 16); }
static void build_stars(void) {
    nstar = 0;
    for (unsigned i = 0; nstar < NSTAR && i < 3000; i++) {
        unsigned h = hashu(i * 2654435u + 77u);
        int x = (int)(h % (W / 2)), y = 3 + (int)((h >> 9) % (HOR - 34));
        float dx = x * 2 - MCX, dy = y - MCY;
        if (dx * dx + dy * dy < 75.0f * 75.0f) continue;                       /* none in the moon's glare */
        star[nstar].x = (short)x; star[nstar].y = (short)y;
        star[nstar].b = (unsigned char)(120 + (h >> 18) % 90 + ((h >> 26) % 6 == 0 ? 45 : 0));
        star[nstar].ph = (unsigned char)((h >> 4) & 63);
        nstar++;
    }
}

/* 0.39: a wall is four planes 0.43 m apart (g = 0 its left face, 3 its right face, whichever side you look from), so the stalks
   parallax against each other. Every plane breaks on its own, and next to a break it thins out in clumps instead of ending in a straight cut. */
#define WPL 4
static const float POFF[WPL] = {0.62f, 0.21f, -0.21f, -0.62f};      /* offsets from the middle of the wall, near to far for a column on the right */
static int plane_cell_gap_calc(int k, int pg, int cell) {
    float um = (cell + 0.5f) * 2.5f;
    if (pylonf(um) > 0.5f) return 1;
    unsigned h = hashu((unsigned)cell * 977 + k + 64 + (unsigned)pg * 7919u);
    return (int)(h % 100) < (pg == 0 || pg == 3 ? 16 : 9) || (int)((h >> 8) % 100) >= (int)(cornf(um) * 100.0f + 0.5f);
}
/* the answer only depends on (wall, plane, 2.5 m cell) and is asked for every screen column, so remember the last ones */
static __thread struct { int k, pg, cell; signed char v; } pgc[256];   /* 0.85: one per thread */
static int plane_cell_gap(int k, int pg, int cell) {
    unsigned i = ((unsigned)cell * 7u + (unsigned)(k + 64) * 13u + (unsigned)pg * 3u) & 255u;
    if (pgc[i].v && pgc[i].k == k && pgc[i].pg == pg && pgc[i].cell == cell) return pgc[i].v > 0;
    int r = plane_cell_gap_calc(k, pg, cell);
    pgc[i].k = k; pgc[i].pg = pg; pgc[i].cell = cell; pgc[i].v = r ? 1 : -1;
    return r;
}
static int plane_gap(int k, int pg, float u) { return plane_cell_gap(k, pg, (int)(u / 2.5f)); }
static int plane_thin(int k, int pg, float u) {          /* 1: this 14 cm clump of the plane is missing */
    int cell = (int)(u / 2.5f);
    float loc = u - cell * 2.5f, d;
    if (loc < 0.55f) { if (!plane_cell_gap(k, pg, cell - 1)) return 0; d = loc; }
    else if (loc > 1.95f) { if (!plane_cell_gap(k, pg, cell + 1)) return 0; d = 2.5f - loc; }
    else return 0;
    unsigned h = hashu((unsigned)(int)floorf(u * 7.0f) * 2971u + (unsigned)(k + 64) * 31u + (unsigned)pg * 7u);
    return (int)(h % 100) >= (int)(d / 0.55f * 100.0f);
}

static int load_walls(void) {
    unsigned char hd[4 + 96];
    FILE *f = asset_open("assets/wall.cw");
    if (!f) return 0;
    if (fread(hd, 1, sizeof hd, f) != sizeof hd || memcmp(hd, "CW02", 4)) { fclose(f); return 0; }
    for (int v = 0; v < 4; v++)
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
    Uint32 lc = rgb(24, 26, 38);
    for (int x = 0; x < W; x += 2) {
        int u = x + scroll + 4096, c = u / 14, t = (u % 14) * 256 / 14;
        int h0 = 6 + (int)(hashu(c * 31 + 5) % 17), h1 = 6 + (int)(hashu((c + 1) * 31 + 5) % 17);
        int h = (h0 * (256 - t) + h1 * t) / 256 + (int)(hashu(u / 2 + 99) % 4);
        for (int y = HOR - h; y <= HOR + 2; y++) {
            int a = (int)((y > HOR - 4 ? 110 : 255) * vis * (0.4f + 0.6f * ramp((float)(HOR - y), 0.0f, 10.0f)));   /* 0.36: the base fades out */
            mixpx(pxp(x, y), lc, a);
            mixpx(pxp(x + 1, y), lc, a);
        }
    }
}

static void wall_cols(int c0, int c1, const void *arg) {
    float camx = *(const float *)arg;
    unsigned char got[H / 2];                                /* 1.04: the walls are 320x240: rows go in pairs */
    for (int col = c0; col < c1; col++) {
        int sx = col * 2 + 1 - W / 2, dir = sx > 0 ? 1 : -1, left = H / 2;
        int px = flip ? W - 2 - col * 2 : col * 2;
        memset(got, 0, sizeof got);
        int k0 = (int)floorf(camx / LANE) - (dir > 0 ? 1 : -1);
        for (int n = 0; n < 5 && left > 0; n++) {             /* walls outward from the camera */
            int k = k0 + dir * n;
            for (int f = 0; f < WPL; f++) {                   /* near plane first */
                int pg = dir > 0 ? f : WPL - 1 - f, outer = pg == 0 || pg == 3;
                float rel = (k + 0.5f) * LANE - dir * POFF[f] - camx;
                float z = rel * F / sx;
                if (z < 0.3f || z > WFAR) continue;
                float u = g.dist + z;
                if (plane_gap(k, pg, u) || plane_thin(k, pg, u)) continue;
                float per_row = z * 64 / F, per_col = z * 128 / (sx * dir);
                float t = per_row > per_col / 2 ? per_row : per_col / 2;
                int l = t < 1.5f ? 0 : t < 3 ? 1 : 2, var = (outer ? 0 : 2) + ((k + pg) & 1);
                int tx = (((int)(u * 64) + k * 317 + pg * 511) & (TW - 1)) >> l;
                const unsigned char *src = wtex[var][l] + tx * (TH >> l);
                int fl = z < 1.2f ? 32 : z < 2.2f ? 33 : -1, zd = fog_zd(z);
                float ftop = HOR + (eyeh - WTALL) * F / z, fbot = HOR + eyeh * F / z;
                int ya = ftop < 0 ? 0 : (int)ftop, yb = fbot > H ? H : (int)fbot;
                int b0 = ya >> 1, b1 = yb >> 1, yc = b0 * 2 + 1;          /* block rows; yc: the row sampled in the first */
                int dv = (int)(per_row * 131072) >> l;
                int v = (int)((yc - ftop) * per_row * 65536) >> l, vmax = ((TH >> l) << 16) - 1;
                int hs = (int)(z / F * 20 * 65536), hh = (int)((fbot - yc) * z / F * 10 * 65536);   /* height in 0.1 m */
                unsigned char d = zq(z);
                int ltop = (int)ftop + (int)(0.55f * F / z) + 1, dbot = (int)fbot - (int)(1.1f * F / z), sbase = dir > 0 ? 3 : 0;
                for (int by = b0; by < b1; by++, v += dv, hh -= hs) {
                    if (got[by]) continue;
                    int y = by * 2 + 1;
                    int c = src[(v < 0 ? 0 : v > vmax ? vmax : v) >> 16];
                    if (!c) continue;
                    Uint32 p = wpal[y < ltop ? 1 : y >= dbot ? 2 : sbase][fl >= 0 ? fl : fog_q(zd, hh >> 16) >> 3][c];
                    Uint32 *q = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch) + px;
                    q[0] = q[1] = p;
                    q = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - y : y - 1) * buf->pitch) + px;   /* the row above */
                    q[0] = q[1] = p;
                    zb[y - 1][col] = zb[y][col] = d;
                    lz[y - 1][2 * col] = lz[y - 1][2 * col + 1] = lz[y][2 * col] = lz[y][2 * col + 1] = d;
                    got[by] = 1; left--;
                }
            }
        }
    }
}

static void walls(float camx) { par_rows(wall_cols, 0, W / 2, &camx); }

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
    for (int x = 0; x < BW; x++) cm[x] = bw <= 0 || hashu(x / 2) % 100 >= (unsigned)(bw * 100);   /* 0.55: 2-column steps (was 8), no wide blocks */
    int base = (int)(camx * 5) & (BW - 1);                   /* far away: slides only a few pixels per metre */
    for (int j = 0; j < BH; j++) {
        int y = BTOP + j;
        /* 0.55: the band used to be solid down to HOR + 48 with a hard flat bottom edge, which showed as a dark block under the
           horizon. Now it is full down to HOR + 2 and melts away by HOR + 14, so its foot sinks into the ground haze. */
        int ra = j <= 30 ? 256 : j >= 42 ? 0 : (42 - j) * 256 / 12;
        if (!ra) break;
        ra = ra * ra >> 8;                                   /* ease-out: soft foot */
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        int i = flip ? W - 2 : 0, d = flip ? -2 : 2;
        for (int x = 0; x < W / 2; x++, i += d) {
            int xi = (base + x) & (BW - 1), v = band[j][xi];
            if (!v || !cm[xi]) continue;
            if (ra >= 256) p[i] = p[i + 1] = bpal[v];
            else { mixpx(&p[i], bpal[v], ra); mixpx(&p[i + 1], bpal[v], ra); }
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
#define SCELL 4.2f       /* gravestones: cell length along the path, slots per cell, and how far they are drawn */
#define SSLOT 26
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

/* 1.44: bark of the forest trunks only (bark_half_rows), all made at start so a frame costs what it did. Three kinds: 0 ridged
   (oak), 1 scaly plates (pine), 2 pale and smooth (beech). Each is a height field lit from the right and above, so ridges and
   plates have a bright and a shadowed side. 256 rows = 8 m before it repeats. The second copy is softened, for far trunks. */
#define FBKV 256
#define FBK_FAR 13.0f                            /* metres: beyond this the soft copy, less sparkle when running */
static unsigned char fbark[2][3][FBKV][64];      /* bits 0-2 brightness; bit 3 moss, bit 4 thinner moss higher up */
static float fedge[FBKV];                        /* ragged outline: width factor offset, about +-0.07, 24 entries per metre */
static const unsigned char fbarkc[3][8][3] = {
    {{7,6,8},{12,10,11},{19,16,16},{27,23,22},{36,31,28},{46,40,35},{57,50,43},{70,62,54}},          /* oak: grey-brown */
    {{9,6,8},{15,10,11},{23,15,14},{32,21,18},{42,28,22},{52,35,27},{63,44,34},{76,56,44}},          /* pine: red-brown */
    {{14,14,17},{23,23,26},{32,32,35},{41,41,43},{50,50,51},{59,59,58},{69,69,66},{81,80,75}}};      /* beech: pale grey */
static const unsigned char fmossc[4][3] = {{10,15,10},{17,24,14},{26,35,19},{37,47,25}};

/* x in texels round the trunk (wraps at 64), y in texels up it (wraps at FBKV) */
static float fnoise(int x, int y, int px, int py, unsigned seed) {
    return vnoise(x * px / 64.0f, y * py / (float)FBKV, px, py, seed);
}
static float bark_height(int bv, int x, int y) {
    float grain = fnoise(x, y, 32, 96, 5u + bv);
    if (bv == 0) {                              /* long ridges that wander, merge and split, broken here and there */
        float c = x * 10 / 64.0f + (fnoise(x, y, 8, 14, 101) - 0.5f) * 2.1f + (fnoise(x, y, 16, 40, 102) - 0.5f) * 0.7f;
        float d = fabsf(c - floorf(c) - 0.5f) * 2;               /* 0 middle of a ridge, 1 bottom of a furrow */
        float h = clampi((int)((1 - d) * 420), 0, 256) / 256.0f;
        if (fnoise(x, y, 20, 56, 103) < 0.24f) h *= 0.35f;       /* cross cracks */
        return h * 0.82f + grain * 0.3f;
    }
    if (bv == 1) {                              /* tall irregular plates with deep gaps between them */
        float wx = x + (fnoise(x, y, 16, 24, 201) - 0.5f) * 5, wy = y + (fnoise(x, y, 8, 40, 202) - 0.5f) * 9;
        float d1 = 1e9f, d2 = 1e9f;
        int gx = (int)floorf(wx / 8), gy = (int)floorf(wy / 25.6f);
        unsigned id = 0;
        for (int j = gy - 1; j <= gy + 1; j++)
            for (int i = gx - 1; i <= gx + 1; i++) {
                unsigned q = hashu((unsigned)(((i % 8) + 8) % 8) * 131u + (unsigned)(((j % 10) + 10) % 10) * 977u + 7u);
                float px = (i + 0.15f + (q & 255) / 365.0f) * 8, py = (j + 0.1f + ((q >> 8) & 255) / 320.0f) * 25.6f;
                float dx = wx - px, dy = (wy - py) * 0.36f, dd = sqrtf(dx * dx + dy * dy);
                if (dd < d1) { d2 = d1; d1 = dd; id = q; } else if (dd < d2) d2 = dd;
            }
        float e = (d2 - d1) / 2.4f; if (e > 1) e = 1;
        float flake = fnoise(x, y, 8, 80, 203 + (id & 3));       /* thin layers peeling off a plate */
        return e * (0.62f + 0.2f * ((id >> 16) & 255) / 255.0f + 0.22f * (flake > 0.55f)) + grain * 0.16f;
    }
    float h = 0.55f + 0.3f * fnoise(x, y, 8, 20, 301) + 0.16f * grain;
    if (fnoise(x, y, 10, 110, 302) > 0.73f) h -= 0.4f;           /* short horizontal pores */
    for (int k = 0; k < 6; k++) {                                /* knots: a dark eye in a raised collar */
        unsigned q = hashu(k * 71u + 13u);
        float du = fabsf((float)(x - (int)(q % 64))); if (du > 32) du = 64 - du;
        float dv = fabsf((float)(y - (int)((q >> 8) % FBKV))); if (dv > FBKV / 2) dv = FBKV - dv;
        float dd = sqrtf(du * du * 0.6f + dv * dv * 2.2f);
        if (dd < 2.6f) h = 0.05f; else if (dd < 5.0f) h += 0.35f;
    }
    return h;
}
static void build_forest_bark(void) {
    static float hf[FBKV][64];
    for (int bv = 0; bv < 3; bv++) {
        for (int y = 0; y < FBKV; y++) for (int x = 0; x < 64; x++) hf[y][x] = bark_height(bv, x, y);
        float relief = bv == 2 ? 2.2f : 3.0f;
        for (int y = 0; y < FBKV; y++)
            for (int x = 0; x < 64; x++) {
                float side = hf[y][(x + 63) & 63] - hf[y][(x + 1) & 63];          /* > 0: faces the moon, on the right */
                float up = hf[(y + FBKV - 1) % FBKV][x] - hf[(y + 1) % FBKV][x];  /* > 0: faces up */
                float L = (bv == 2 ? 0.6f : 0.9f) + (bv == 2 ? 4.4f : 3.6f) * hf[y][x] + relief * side + 1.3f * up;
                if (bv == 2 && fnoise(x, y, 6, 18, 303) > 0.68f) L += 1.3f;       /* lichen blotches */
                L += (fnoise(x, y, 4, 9, 304 + bv) - 0.5f) * 1.8f;                /* damp and dry areas */
                int lv = clampi((int)(L + 0.5f), 0, 7);
                float m = fnoise(x, y, 7, 22, 401) * 0.65f + fnoise(x, y, 24, 96, 402) * 0.35f + (0.5f - hf[y][x]) * 0.12f;
                int moss = m > 0.57f ? 0x18 : m > 0.47f ? 0x10 : 0;
                fbark[0][bv][y][x] = (unsigned char)(lv | moss);
            }
        for (int y = 0; y < FBKV; y++)
            for (int x = 0; x < 64; x++) {
                int sum = 0;
                for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++)
                    sum += (fbark[0][bv][(y + j + FBKV) % FBKV][(x + i + 64) & 63] & 7) * (2 - (i != 0)) * (2 - (j != 0));
                int c = fbark[0][bv][y][x];
                fbark[1][bv][y][x] = (unsigned char)((c & 0x18) | (((c & 7) * 16 + sum + 16) / 32));
            }
    }
    for (int i = 0; i < FBKV; i++)
        fedge[i] = (vnoise(i / 16.0f, 0.5f, 16, 1, 501) - 0.5f) * 0.07f + (vnoise(i / 4.0f, 0.5f, 64, 1, 502) - 0.5f) * 0.08f;
}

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

/* Draws the treeline: bw says how much of it is there (trees appear one by one as the forest nears).
   1.04: 320x240, and its block rows are shared by the two cores (the list of trees is made first). */
typedef struct { const unsigned char *m; int x0, top, w, hgt, l; } FarT;
typedef struct { const FarT *t; int n; } FarArg;
static void far_forest_rows(int b0, int b1, const void *arg) {
    const FarArg *A = arg;
    for (int by = b0; by < b1; by++) {
        int y = by * 2 + 1;
        Uint32 *p0 = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - y : y - 1) * buf->pitch);
        Uint32 *p1 = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        for (int k = 0; k < A->n; k++) {                          /* far layers first, so nearer ones cover them */
            const FarT *t = &A->t[k];
            int j = y - t->top;
            if (j < 0 || j >= t->hgt) continue;
            int x0 = t->x0, w = t->w, l = t->l;
            int xa = x0 < 0 ? -x0 : 0, xb = x0 + w > W / 2 ? W / 2 - x0 : w;
            Uint32 c = frow[l][y], rim = y < HOR - 50 ? frim[l] : c;
            const unsigned char *mr = t->m + j * w;
            for (int x = xa; x < xb; x++) {
                if (!mr[x]) continue;
                int col = x0 + x, i2 = flip ? W - 2 - col * 2 : col * 2;
                p0[i2] = p0[i2 + 1] = p1[i2] = p1[i2 + 1] = (x + 1 >= w || !mr[x + 1]) && l > 0 ? rim : c;
            }
        }
    }
}
static void far_forest(float camx, float bwf, float bwg) {
    static FarT list[400];
    int n = 0, ymin = H, ymax = 0;
    for (int l = 0; l < NPL; l++) {
        int base = (int)(camx * plpar[l]) & (FBW - 1), w = plw[l], hgt = plh[l];
        for (int i = 0; i < pln[l]; i++) {
            const PTree *t = &ptree[l][i];
            float bw = t->type >= 6 ? (bwf > bwg * 0.8f ? bwf : bwg * 0.8f) : bwf;      /* pines only in the forest, bare trees in both */
            if (hashu(l * 77 + i * 13 + 3) % 100 >= (unsigned)(bw * 100)) continue;
            const unsigned char *m = pmask[l][t->type];
            if (!m) continue;
            int xp = (t->x - base) & (FBW - 1);
            int top = HOR + plbase[l] + t->dy - hgt;
            for (int rep = 0; rep < 2; rep++) {
                int x0 = xp - rep * FBW - w / 2;
                if (x0 >= W / 2 || x0 + w <= 0 || n >= 400) continue;
                list[n++] = (FarT){ m, x0, top, w, hgt, l };
                if (top < ymin) ymin = top;
                if (top + hgt > ymax) ymax = top + hgt;
            }
        }
    }
    if (!n) return;
    FarArg A = { list, n };
    par_rows(far_forest_rows, ymin < 0 ? 0 : ymin >> 1, ymax > H ? H / 2 : ymax >> 1, &A);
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
/* One limb: three slightly bent pieces that taper, a side twig half way, then a fork at the end. Limbs are short and thick at
   the base (0.34; the old ones were thin sticks up to 84 px long) and every generation is clearly shorter and thinner. */
static void ft_branch(float x, float y, float a, float len, float th, int depth, unsigned seed) {
    unsigned h = hashu(seed);
    float cx = x, cy = y, t = th;
    for (int sg = 0; sg < 3; sg++) {
        float w = (((h >> (sg * 5)) & 31) / 31.0f - 0.5f) * 0.55f;
        a += w + (1.5708f - a) * 0.07f;                             /* limbs drift a little toward the sky */
        float nx = cx + cosf(a) * len / 3, ny = cy - sinf(a) * len / 3;
        ft_limb(cx, cy, nx, ny, t, t * 0.85f);
        cx = nx; cy = ny; t *= 0.85f;
        if (sg == 1 && depth >= 2 && len > 10)                       /* a side twig */
            ft_branch(cx, cy, a + ((h >> 17) & 1 ? 0.85f : -0.85f), len * 0.5f, t * 0.7f, depth - 2, h * 2246822519u + 3u);
    }
    if (depth <= 0 || len < 6.0f) { ft_limb(cx, cy, cx + cosf(a) * 4, cy - sinf(a) * 4, 1.5f, 1.0f); return; }
    for (int i = 0; i < 2; i++) {
        float da = (i ? 1.0f : -1.0f) * (0.35f + ((h >> (20 + i * 4)) & 7) * 0.07f);
        ft_branch(cx, cy, a + da, len * (0.58f + ((h >> (12 + i * 3)) & 7) * 0.02f), t * 0.78f, depth - 1, h * 2654435761u + (unsigned)i * 977u + 1);
    }
}
static void build_ftree(void) {
    memset(ftree, 0, sizeof ftree);
    /* trunk: wide root flare, then a thick bole that tapers and bends a little. x 150 is the axis */
    ft_limb(150, 199, 151, 190, 38, 30);
    ft_limb(151, 190, 147, 160, 27, 22);
    ft_limb(147, 160, 152, 125, 22, 18);
    ft_limb(152, 125, 148, 92, 18, 14);
    ft_limb(148, 92, 153, 62, 14, 10);
    ft_limb(153, 62, 150, 36, 10, 6.5f);
    /* main limbs: spread out from the trunk at different heights, alternating sides, lower ones longer */
    ft_branch(140, 158, 2.85f, 38, 8.0f, 4, 101);
    ft_branch(158, 150, 0.30f, 44, 8.5f, 4, 202);
    ft_branch(142, 124, 2.55f, 40, 7.0f, 4, 303);
    ft_branch(158, 112, 0.65f, 38, 7.0f, 4, 404);
    ft_branch(144, 90, 2.20f, 34, 6.0f, 4, 505);
    ft_branch(156, 76, 0.95f, 34, 5.5f, 4, 606);
    ft_branch(150, 36, 1.95f, 32, 5.0f, 4, 707);                   /* crown */
    ft_branch(151, 36, 1.20f, 34, 5.0f, 4, 808);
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
    int ox = 300 - (int)(camx * 4), oy = HOR - 3 - FTH;      /* trunk axis at about x 450, right of the path, with the moon behind its left limbs */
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
    lz[y][x] = d;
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
/* 0.82: cast shadows. The caster's own outline is projected onto the ground: in normal play by the moon (ahead, high, a little
   right: the shadow comes toward the player and to the left), in Hardcore by the flashlight (low on the left: the shadow is thrown
   away behind the thing and to the right). The Hardcore light point is set further left and higher than the real lens, on purpose:
   from the true spot the shadow hides almost wholly behind its caster. Only one height of the outline lands on each ground row, so
   a row is a single lookup along one row of a small soft mask. */
#define SHM_W 48
#define SHM_H 72
#define MOON_KX (-0.45f)          /* ground offset per metre of height */
#define MOON_KZ (-0.95f)
#define TS_X (-0.95f)             /* shadow light in Hardcore: metres from the eye, height above the ground */
#define TS_H 2.35f
static unsigned char sm[H][W / 2];                  /* shadow already laid on each pixel pair, so two never stack */
typedef struct { const Uint16 *key; unsigned char a[SHM_H][SHM_W]; } ShMask;
static const ShMask *sh_mask(const Sprite *sp, int fr) {
    static ShMask *tab[1024];
    int base = 0;
    while (base + 1 < SPR_LEVELS && !sp->px[base][fr]) base++;
    const Uint16 *key = sp->px[base][fr];
    if (!key) return NULL;
    unsigned i = (unsigned)(((uintptr_t)key >> 4) * 2654435761u) % 1024, n = 0;
    while (tab[i] && tab[i]->key != key) { i = (i + 1) % 1024; if (++n == 1024) return NULL; }
    if (tab[i]) return tab[i];
    ShMask *m = calloc(1, sizeof *m);
    if (!m) return NULL;
    m->key = key;
    int w = sp->w[base], h = sp->h[base];
    static unsigned short hit[SHM_H][SHM_W], tot[SHM_H][SHM_W];
    static unsigned char t[SHM_H][SHM_W];
    memset(hit, 0, sizeof hit); memset(tot, 0, sizeof tot);
    for (int x = 0, x1; x < w; x = x1) {                 /* 1.05: run by run; no division per texel */
        int mx = 2 + x * (SHM_W - 4) / w;
        for (x1 = x + 1; x1 < w && 2 + x1 * (SHM_W - 4) / w == mx; x1++) {}
        for (int y = 0; y < h; y++) {
            int my = 2 + y * (SHM_H - 4) / h, n1 = 0;
            const Uint16 *row = key + y * w;
            for (int i = x; i < x1; i++) n1 += row[i] != 0xF81F;
            tot[my][mx] += x1 - x; hit[my][mx] += n1;
        }
    }
    for (int y = 0; y < SHM_H; y++)
        for (int x = 0; x < SHM_W; x++) t[y][x] = tot[y][x] ? hit[y][x] * 255 / tot[y][x] : 0;
    for (int y = 1; y < SHM_H - 1; y++)                 /* 3x3 blur: the soft edge */
        for (int x = 1; x < SHM_W - 1; x++)
            m->a[y][x] = (4 * t[y][x] + 2 * (t[y - 1][x] + t[y + 1][x] + t[y][x - 1] + t[y][x + 1])
                          + t[y - 1][x - 1] + t[y - 1][x + 1] + t[y + 1][x - 1] + t[y + 1][x + 1]) / 16;
    return tab[i] = m;
}
static inline void sh_put(int x2, int y, int a, unsigned char d) {      /* x2: pixel pair; a: darkness /256 */
    if (zb[y][x2] < d) return;
    int old = sm[y][x2];
    if (a <= old) return;
    int f = ((256 - a) << 8) / (256 - old);
    sm[y][x2] = (unsigned char)a;
    for (int x = 2 * x2; x < 2 * x2 + 2; x++) {
        int dz = lz[y][x];
        if (dz != 255 && (!hard || dz <= d)) continue;              /* the ground; the flashlight also shades what stands behind */
        Uint32 *p = pxp(x, y), c = *p;
        *p = ((((c & 0xFF00FF) * f) >> 8) & 0xFF00FF) | ((((c & 0xFF00) * f) >> 8) & 0xFF00);
    }
}
/* The ground rows a caster at distance zc (height hmax) can shade, and for one row: how far up the caster the light came past
   (hh), and the map from screen column to metres across the caster: X = X0 + x * dX. */
static int sh_rows(float zc, float hmax, int *ya, int *yb) {
    float zn, zf;
    if (hard) { zn = zc + 0.05f; zf = hmax < TS_H - 0.1f ? zc * TS_H / (TS_H - hmax) : zc + 14; if (zf > zc + 14) zf = zc + 14; }
    else { zf = zc - 0.02f; zn = zc + MOON_KZ * hmax; if (zn < 0.8f) zn = 0.8f; }
    if (zf <= zn) return 0;
    *ya = HOR + (int)(eyeh * F / zf); *yb = HOR + (int)(eyeh * F / zn) + 1;
    if (*ya <= HOR) *ya = HOR + 1;
    if (*yb > H) *yb = H;
    return *ya < *yb;
}
static int sh_row(int y, float zc, float xc, float *hh, float *X0, float *dX) {
    float zg = eyeh * F / (y - HOR + 0.5f), gx0 = (0.5f - W / 2) * zg / F, gdx = zg / F;
    if (hard) {
        float lx = TS_X + torch_lean * 0.12f, t = zc / zg;
        if (t >= 1) return 0;
        *hh = TS_H * (1 - t); *X0 = lx + (gx0 - lx) * t - xc; *dX = gdx * t;
    } else {
        *hh = (zg - zc) / MOON_KZ;
        if (*hh < 0) return 0;
        *X0 = gx0 - MOON_KX * *hh - xc; *dX = gdx;
    }
    return 1;
}
static float sh_strength(float z) { return (hard ? 205 : 180) * (1 - ramp(z, hard ? 13 : 16, hard ? 19 : 28)); }
/* 1.36: zombies only; trunks keep sh_strength() */
static float zsh_strength(float z) { return (hard ? 205 : 180) * (1 - ramp(z, SH_NEAR, SH_FAR)); }
/* cx: screen column of the sprite's middle; s: pixels per metre as passed to sprite(); z: its distance */
typedef struct { float z, xc, top, str, wm, hm, fm; int mir; unsigned char d; const ShMask *m; } ShSpr;
static void cast_sprite_rows(int y0, int y1, const void *arg) {
    const ShSpr *A = arg;
    float z = A->z, xc = A->xc, top = A->top, str = A->str, wm = A->wm, hm = A->hm, fm = A->fm; int mir = A->mir; unsigned char d = A->d; const ShMask *m = A->m;
    for (int y = y0; y < y1; y++) {
        float hh, X0, dX;
        if (!sh_row(y, z, xc, &hh, &X0, &dX) || hh > top) continue;
        float v = 2 + (1 - (hh + fm) / hm) * (SHM_H - 4);
        int iv = (int)v;
        if (iv < 0 || iv >= SHM_H - 1) continue;
        int fv = (int)((v - iv) * 256), as = (int)(str * (1 - 0.5f * hh / top));
        float xa = (-0.5f * wm - X0) / dX, xb = (0.5f * wm - X0) / dX;
        if (xa >= W || xb <= 0) continue;
        int a2 = xa < 0 ? 0 : (int)xa / 2, b2 = xb >= W ? W / 2 : (int)xb / 2 + 1;
        if (b2 > W / 2) b2 = W / 2;
        float du = 2 * dX / wm * (SHM_W - 4), u = 2 + ((X0 + (2 * a2 + 0.5f) * dX) / wm + 0.5f) * (SHM_W - 4);
        if (mir) { u = SHM_W - 1 - u; du = -du; }
        int iu = (int)(u * 65536), idu = (int)(du * 65536);
        for (int x2 = a2; x2 < b2; x2++, iu += idu) {
            int c = iu >> 16;
            if (c < 0 || c >= SHM_W - 1) continue;
            int fu = (iu >> 8) & 255;
            int p = m->a[iv][c] * (256 - fu) + m->a[iv][c + 1] * fu, q = m->a[iv + 1][c] * (256 - fu) + m->a[iv + 1][c + 1] * fu;
            int cov = (p * (256 - fv) + q * fv) >> 16;
            if (cov > 8) sh_put(x2, y, cov * as >> 8, d);
        }
    }
}
static void cast_sprite(const Sprite *sp, int fr, int cx, float s, float z, int mir) {
    float k = s * z / F, wm = sp->cw * k, hm = sp->ch * k, fm = sp->foot * k, top = hm - fm;
    float str = zsh_strength(z), xc = (cx - W / 2) * z / F;
    int ya, yb;
    if (str < 6 || top < 0.2f || !sh_rows(z, top, &ya, &yb)) return;
    const ShMask *m = sh_mask(sp, fr);
    if (!m) return;
    unsigned char d = zq(z);
    ShSpr A = { z, xc, top, str, wm, hm, fm, mir, d, m };
    if (yb - ya >= 48) par_rows(cast_sprite_rows, ya, yb, &A);
    else cast_sprite_rows(ya, yb, &A);
}

static int force_dead = 0;                                          /* set by world() for the dead trees that stand in the field */
static float force_lean = 0;                                        /* leaning tree (0.34): lean per metre at the foot, signed; the trunk curves back up */
/* Sideways offset (m) of the trunk axis at height hm. A leaning tree bows back toward upright, like a real one reaching for light. */
static float toff(float hm, float lean, float TT, float ph, int bent) {
    float o = lean * hm + 0.18f * (sinf(hm * 0.33f + ph) - sinf(ph));
    if (bent) { float k = hm < TT * 1.2f ? hm : TT * 1.2f; o -= lean * k * k / (2.4f * TT); }
    return o;
}
/* A trunk's shadow: a bar as wide as the trunk at each height, following its lean. */
typedef struct { float z, dx, r, TT, tk, lean, ph, str; int bent; unsigned char d; int half; } ShTr;
static void cast_trunk_rows(int y0, int y1, const void *arg) {
    const ShTr *A = arg;
    float z = A->z, dx = A->dx, r = A->r, TT = A->TT, tk = A->tk, lean = A->lean, ph = A->ph, str = A->str; int bent = A->bent; unsigned char d = A->d;
    int hf = A->half;                                  /* 1.04: forest shadows: one sample per two rows */
    for (int i = y0; i < y1; i++) {
        int y = hf ? i * 2 + 1 : i;
        float hh, X0, dX;
        if (!sh_row(y, z, dx, &hh, &X0, &dX) || hh > TT) continue;
        float half = r * (1 - tk * hh / TT) + (hh < 0.6f ? (0.6f - hh) * r : 0), off = toff(hh, lean, TT, ph, bent);
        float soft = 0.06f + (hard ? 0.05f * (1 - TS_H / (TS_H + z)) * hh : 0.035f * hh);     /* softer further from the foot */
        float fade = str * (1 - 0.35f * ramp(hh, 2, TT)) * (hard ? 1 - ramp(eyeh * F / (y - HOR + 0.5f), z + 7, z + 14) : 1);
        float xa = (off - half - soft - X0) / dX, xb = (off + half + soft - X0) / dX;
        if (xa >= W || xb <= 0) continue;
        int a2 = xa < 0 ? 0 : (int)xa / 2, b2 = xb >= W ? W / 2 : (int)xb / 2 + 1;
        if (b2 > W / 2) b2 = W / 2;
        for (int x2 = a2; x2 < b2; x2++) {
            float e = (half + soft - fabsf(X0 + (2 * x2 + 0.5f) * dX - off)) / (2 * soft);
            if (e <= 0) continue;
            int a = (int)(fade * (e > 1 ? 1 : e));
            sh_put(x2, y, a, d);
            if (hf) sh_put(x2, y - 1, a, d);
        }
    }
}
static void cast_trunk(float z, float dx, float r, float TT, float tk, float lean, float ph, int bent) {
    float str = sh_strength(z);
    int ya, yb;
    if (str < 6 || !sh_rows(z, TT, &ya, &yb)) return;
    unsigned char d = zq(z);
    ShTr A = { z, dx, r, TT, tk, lean, ph, str, bent, d, tr_half };
    int big = yb - ya >= 48;
    if (tr_half) ya >>= 1, yb >>= 1;
    if (big) par_rows(cast_trunk_rows, ya, yb, &A);
    else cast_trunk_rows(ya, yb, &A);
}
typedef struct {
    float s, footf, lean, TT, ph, tk, r, flL, flR, fd, hmoss; int bent, cx, bv, vs, uo, zd, soft; float rough; Uint32 fogc; unsigned char d;
    const int *ucol, *sl; Uint32 (*tb)[12];
} BarkArg;
static void bark_rows(int y0, int y1, const void *arg) {
    const BarkArg *A = arg;
    float s = A->s, footf = A->footf, lean = A->lean, TT = A->TT, ph = A->ph, tk = A->tk, r = A->r, flL = A->flL, flR = A->flR, fd = A->fd, hmoss = A->hmoss;
    int bent = A->bent, cx = A->cx, bv = A->bv, vs = A->vs, uo = A->uo, zd = A->zd; Uint32 fogc = A->fogc; unsigned char d = A->d;
    const int *ucol = A->ucol, *sl = A->sl; Uint32 (*tb)[12] = A->tb;
    for (int y = y0; y < y1; y++) {
        float hm = (footf - y) / s;
        float off = toff(hm, lean, TT, ph, bent);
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
            lz[y][x] = d;
            int ti = ((x - xa) * inv) >> 16, e = brow[(ucol[ti] + uo) & 63], idx = e & 7;
            if (ms && (e & 8)) idx = 8 + (idx >> 1);
            int k = sl[ti] - ao;
            Uint32 p = tb[k < 0 ? 0 : k][idx];
            row[flip ? W - 1 - x : x] = ((((p & 0xFF00FF) * keep + frb) >> 8) & 0xFF00FF) | ((((p & 0xFF00) * keep + fgn) >> 8) & 0xFF00);
        }
    }
}
/* 1.04: the same trunk at 320x240; y0, y1 are block rows */
static void bark_half_rows(int b0, int b1, const void *arg) {
    const BarkArg *A = arg;
    float s = A->s, footf = A->footf, lean = A->lean, TT = A->TT, ph = A->ph, tk = A->tk, r = A->r, flL = A->flL, flR = A->flR, fd = A->fd;
    Uint32 (*tb)[12] = A->tb;
    float sph = sinf(ph), bk = A->bent ? lean / (2.4f * TT) : 0, kmax = TT * 1.2f;   /* 1.44: toff()'s fixed parts, once */
    for (int by = b0; by < b1; by++) {
        float hm = (footf - (by * 2 + 1)) / s;
        float k0 = hm < kmax ? hm : kmax, off = lean * hm + 0.18f * (sinf(hm * 0.33f + ph) - sph) - bk * k0 * k0;
        float tp = 1 - tk * (hm < TT ? hm / TT : 1);
        int ei = (int)(hm * 24) + A->vs;                  /* 1.44: each side has its own ragged outline */
        float ex = expf(-hm * fd);                        /* root flare */
        float wl = r * s * (tp + fedge[ei & (FBKV - 1)] * A->rough) * (1 + flL * ex);
        float wr = r * s * (tp + fedge[(ei + 97) & (FBKV - 1)] * A->rough) * (1 + flR * ex);
        float c = A->cx + off * s;
        int xa = (int)(c - wl), xb = (int)(c + wr) + 1;
        if (xb <= 0 || xa >= W) continue;
        int inv = (64 << 16) / (xb - xa);
        int ao = hm < 0.5f ? (int)((0.5f - hm) * 7) : 0;
        const unsigned char *brow = fbark[A->soft][A->bv][((int)(hm * 32) + A->vs) & (FBKV - 1)];
        unsigned fa = fog_q(A->zd, (int)(hm * 10)), keep = 256 - fa;
        Uint32 frb = (A->fogc & 0xFF00FF) * fa, fgn = (A->fogc & 0xFF00) * fa;
        int mm = hm < A->hmoss * 0.6f ? 0x10 : hm < A->hmoss * 1.25f ? 0x08 : 0;   /* moss thins out upward */
        for (int bx = (xa < 0 ? 0 : xa) >> 1, end = (xb > W ? W : xb) >> 1; bx < end; bx++) {
            if (zb[by * 2][bx] < A->d && zb[by * 2 + 1][bx] < A->d) continue;
            int ti = ((bx * 2 + 1 - xa) * inv) >> 16, e = brow[(A->ucol[ti] + A->uo) & 63], idx = e & 7;
            if (e & mm) idx = 8 + (idx >> 1);
            int k = A->sl[ti] - ao;
            Uint32 p = tb[k < 0 ? 0 : k][idx];
            put2(bx, by, ((((p & 0xFF00FF) * keep + frb) >> 8) & 0xFF00FF) | ((((p & 0xFF00) * keep + fgn) >> 8) & 0xFF00), A->d);
        }
    }
}
/* 1.04: a limb in 320x240 blocks. Each step along the line draws one run across it (not a square brush, which painted every
   block many times over); the run is lengthened by the slope so a slanted limb keeps the thickness it had. */
static void limb_half(float xa, float ya, float xb, float yb, float t0, float t1, Uint32 c, unsigned char d) {
    xa *= 0.5f; ya *= 0.5f; xb *= 0.5f; yb *= 0.5f; t0 *= 0.5f; t1 *= 0.5f;
    float ax = fabsf(xb - xa), ay = fabsf(yb - ya);
    int steep = ay > ax, n = (int)(steep ? ay : ax) + 1;
    if (n > 250) return;
    float wide = 1 + (steep ? ax / (ay + 0.001f) : ay / (ax + 0.001f));
    for (int i = 0; i <= n; i++) {
        float f = (float)i / n, th = t0 + (t1 - t0) * f;
        int x = (int)(xa + (xb - xa) * f), y = (int)(ya + (yb - ya) * f);
        int w = (int)(th * wide + 0.5f), along = i == 0 || i == n ? (int)(th + 0.5f) : 1;   /* square ends close the joints */
        if (w < 1) w = 1;
        if (along < 1) along = 1;
        int u0 = (steep ? x : y) - w / 2, v0 = (steep ? y : x) - along / 2;
        for (int v = v0; v < v0 + along; v++)
            for (int u = u0; u < u0 + w; u++) {
                int bx = steep ? u : v, by = steep ? v : u;
                if ((unsigned)bx < W / 2 && (unsigned)by < H / 2) put2(bx, by, c, d);
            }
    }
}
static void trunk(float z, float dx, unsigned h) {
    float s = F / z;
    int dead = force_dead || hashu(h + 99) % 6 == 0, bv = (int)(hashu(h + 7) % 3);
    float tk = dead ? 0.5f : 0.32f;
    int big = (h >> 12) % 6 == 0;
    float r = (0.30f + (h & 15) * 0.022f) * (big ? 1.55f : 1.0f);          /* 0.34: about 1.5x thicker than before */
    float TT = 15.0f + (h >> 4) % 8 + (big ? 3 : 0);
    if (dead) { big = 0; r *= 0.95f; TT *= 0.85f; }
    if (force_slim) { big = 0; r *= 0.85f; }
    if (force_giant) { dead = 1; big = 1; r = 0.8f + (h & 15) * 0.026f; TT = 15.0f + (h >> 4) % 5; tk = 0.42f; }   /* about 1.6-2.4 m thick */
    float lean = (((h >> 9) & 15) - 7.5f) * 0.006f, ph = ((h >> 13) & 63) * 0.1f;
    int bent = 0;
    if (force_lean != 0.0f) { lean = force_lean; bent = 1; }
    float fK = big ? 1.5f : 1.0f, flL = (0.5f + ((h >> 16) & 7) * 0.12f) * fK, flR = (0.5f + ((h >> 19) & 7) * 0.12f) * fK;
    float fd = big ? 1.7f : 2.3f;                                   /* flare dies away over about 1/fd metres */
    float hmoss = ((h >> 25) & 3) && !dead ? 0.6f + ((h >> 22) & 7) * 0.35f : 0;
    float ext = r * (1 + (flL > flR ? flL : flR)) + fabsf(lean) * TT + 0.2f;
    int cx = W / 2 + (int)(dx * s);
    cast_trunk(z, dx, r, TT, tk, lean, ph, bent);      /* before the on-screen test: a tree out of view can still throw a shadow in */
    if (cx + (int)(ext * s) + 2 <= 0 || cx - (int)(ext * s) - 2 >= W) return;
    float footf = HOR + eyeh * s;
    int foot = (int)footf, yb = foot > H ? H : foot;
    int ya = HOR + (int)((eyeh - TT) * s);
    if (ya < 0) ya = 0;
    if (yb <= ya) return;
    int zd = fog_zd(z);
    Uint32 fogc = fog_at(cx);
    unsigned char d = zq(z);
    static Uint32 tbm[2][16][12];                                       /* unfogged colours: [light 0-15][bark or moss index] */
    static int tb_ok[2];
    Uint32 (*tb)[12] = tbm[hard];
    if (!tb_ok[hard]) {
        tb_ok[hard] = 1;
        for (int k = 0; k < 16; k++) {
            float sh = 0.22f + 0.78f * k / 15.0f;
            for (int i = 0; i < 12; i++) {
                int c[3];
                for (int q = 0; q < 3; q++) c[q] = (int)(barkc[i][q] * sh);
                if (!hard) { c[1] += (int)(7 * sh * sh * sh); c[2] += (int)(20 * sh * sh * sh); }   /* cool moonlight on the lit side */
                tb[k][i] = rgb(c[0], c[1], c[2]);
            }
        }
    }
    static int ucol[64], slm[2][64], col_ok = 0;                                           /* per screen column across the trunk: bark column and light */
    int i;
    if (!col_ok) for (col_ok = 1, i = 0; i < 64; i++) {
        float t = (i + 0.5f) / 32.0f - 1.0f;
        ucol[i] = (int)((asinf(t) / 3.14159265f + 0.5f) * 32.0f + 0.5f);
        float sh = 0.12f + 0.88f * sqrtf(1 - t * t) * (0.78f + 0.26f * t);    /* round, lit from the right: the moon is right of centre */
        if (t > 0.72f) sh += 0.55f * (t - 0.72f) / 0.28f * (1 - 0.6f * (t > 0.97f));   /* thin bright rim */
        slm[1][i] = clampi((int)((0.12f + 0.88f * sqrtf(1 - t * t) * (0.78f + 0.26f * t)) * 15.0f + 0.5f), 0, 15);   /* 0.87: Hardcore, no rim */
        slm[0][i] = clampi((int)(sh * 15.0f + 0.5f), 0, 15);
    }
    int *sl = slm[hard];
    if (tr_half) {                                                  /* 1.44: forest trunks: colours by kind of bark, softer light */
        static Uint32 ftbm[2][3][16][12];
        static int fsl[2][64], ftb_ok[2];
        if (!ftb_ok[hard]) {
            ftb_ok[hard] = 1;
            for (int v = 0; v < 3; v++)
                for (int k = 0; k < 16; k++) {
                    float sh = 0.22f + 0.78f * k / 15.0f;
                    for (int n = 0; n < 12; n++) {
                        const unsigned char *bc = n < 8 ? fbarkc[v][n] : fmossc[n - 8];
                        int c[3];
                        for (int q = 0; q < 3; q++) c[q] = (int)(bc[q] * sh);
                        if (!hard) { c[1] += (int)(6 * sh * sh * sh); c[2] += (int)(17 * sh * sh * sh); }
                        ftbm[hard][v][k][n] = rgb(c[0], c[1], c[2]);
                    }
                }
            for (int n = 0; n < 64; n++) {
                float t = (n + 0.5f) / 32.0f - 1.0f, L = 0.10f + 0.90f * sqrtf(1 - t * t) * (0.74f + 0.34f * t);
                if (!hard && t > 0.7f) L += 0.30f * (t - 0.7f) / 0.3f;      /* a soft moonlit edge, not a bright line */
                fsl[hard][n] = clampi((int)(L * 15.0f + 0.5f), 0, 15);
            }
        }
        tb = ftbm[hard][bv];
        sl = fsl[hard];
    }
    int uo = (h >> 3) & 63, vs = (int)(h >> 7) & (BKV - 1);
    BarkArg A = { s, footf, lean, TT, ph, tk, r, flL, flR, fd, hmoss, bent, cx, bv, tr_half ? (int)((h >> 7) & (FBKV - 1)) : vs, uo, zd,
                  z > FBK_FAR, bv == 2 ? 0.45f : 1.0f, fogc, d, ucol, sl, tb };
    int bigt = (yb - ya) * (int)(2 * r * s) >= PAR_MIN_PX;
    RowFn bfn = tr_half ? bark_half_rows : bark_rows;
    int r0 = tr_half ? ya >> 1 : ya, r1 = tr_half ? yb >> 1 : yb;
    if (bigt) par_rows(bfn, r0, r1, &A);
    else bfn(r0, r1, &A);
    void (*lf)(float, float, float, float, float, float, Uint32, unsigned char) = tr_half ? limb_half : limb;
    float hbmax = dead ? TT * 0.92f : TT * 0.5f;
    int nb = dead ? 8 + (int)((h >> 26) % 5) : 3 + (int)((h >> 26) % 4);                              /* dead limbs, 2 m up to the start of the crown */
    for (int b = 0; b < nb; b++) {
        unsigned q = hashu(h * 31 + (unsigned)b * 977 + 5);
        float hb = 2.2f + (q % 100) * 0.01f * (hbmax - 2.2f), dir = (q >> 8) & 1 ? 1.0f : -1.0f;
        float L = (1.2f + ((q >> 9) & 15) * 0.14f) * (big ? 1.4f : 1) * (dead ? 1.2f : 1), ang = 0.35f + ((q >> 13) & 15) * 0.04f;
        if (dead) hb = 1.6f + (q % 100) * 0.01f * (hbmax - 1.6f);
        if (dead) L *= 1.0f - 0.5f * hb / TT;                          /* limbs get shorter toward the top, like a real dead tree */
        float th = (0.075f + ((q >> 17) & 7) * 0.012f) * (big ? 1.5f : 1) * (dead ? 1.3f : 1) * s;
        if (force_giant) th *= 1.3f;
        float tp = 1 - tk * hb / TT, x0 = toff(hb, lean, TT, ph, bent) + dir * r * tp * 0.7f;
        float xs[3], hs[3];
        xs[0] = x0; hs[0] = hb;
        xs[1] = x0 + dir * L * 0.5f * cosf(ang); hs[1] = hb + L * 0.5f * sinf(ang);
        xs[2] = xs[1] + dir * L * 0.5f * cosf(ang - 0.4f); hs[2] = hs[1] + L * 0.5f * sinf(ang - 0.4f);
        Uint32 lc = tb[4][2];
        mixpx(&lc, fogc, fog_q(zd, (int)(hs[0] * 10)));
        for (int sg = 0; sg < 2; sg++)
            lf(cx + xs[sg] * s, footf - hs[sg] * s, cx + xs[sg + 1] * s, footf - hs[sg + 1] * s,
                 sg ? th * 0.6f : th, sg ? th * 0.2f : th * 0.6f, lc, d);
        if (dead) {                                                 /* forked twigs, so a dead tree has a ragged, branching outline */
            float a2 = ang + ((q >> 20) & 1 ? 0.9f : -0.5f), L2 = L * 0.45f;
            lf(cx + xs[1] * s, footf - hs[1] * s, cx + (xs[1] + dir * L2 * cosf(a2)) * s, footf - (hs[1] + L2 * sinf(a2)) * s, th * 0.5f, th * 0.15f, lc, d);
            lf(cx + xs[2] * s, footf - hs[2] * s, cx + (xs[2] + dir * L2 * 0.8f * cosf(ang + 0.7f)) * s, footf - (hs[2] + L2 * 0.8f * sinf(ang + 0.7f)) * s, th * 0.3f, th * 0.1f, lc, d);
        }
    }
    int yc = HOR + (int)((eyeh - TT) * s);                           /* crown: only when the top of the tree is on screen */
    if (!dead && yc > 0 && yc < H) {
        float hc = TT * 0.5f, cr = (big ? 3.4f : 2.5f) * s;
        float xc = cx + toff(TT, lean, TT, ph, bent) * s;
        int yend = HOR + (int)((eyeh - hc) * s);
        if (yend > H) yend = H;
        for (int i = tr_half ? yc >> 1 : yc, iend = tr_half ? yend >> 1 : yend; i < iend; i++) {
            int y = tr_half ? i * 2 + 1 : i;
            float fr = (float)(y - yc) / (yend - yc), tt = fr * 7, fx = tt - floorf(tt);
            float hw = cr * (0.04f + fr) * (0.5f + 0.5f * fx) * (0.8f + 0.4f * (hashu(h + (unsigned)y * 7) % 100) / 100.0f);
            int x0 = (int)(xc - hw), x1 = (int)(xc + hw) + 1;
            Uint32 c0 = rgb(11, 15, 14), c1 = rgb(19, 25, 22);
            int cf = fog_q(zd, (int)((HOR + eyeh * s - y) / s * 10));
            mixpx(&c0, fogc, cf); mixpx(&c1, fogc, cf);
            if (!tr_half) for (int x = x0; x < x1; x++) put(x, y, x < xc - hw * 0.25f ? c1 : c0, d);
            else for (int bx = (x0 < 0 ? 0 : x0) >> 1, end = (x1 > W ? W : x1) >> 1; bx < end; bx++) put2(bx, i, bx * 2 + 1 < xc - hw * 0.25f ? c1 : c0, d);
        }
    }
}

/* A leaning tree (0.34; was a stiff diagonal log in 0.32/0.33): a normal tree with bark, roots, limbs and crown that stands
   12-27 degrees off upright and bows back toward the light. Mostly leans toward the path, some away; a few are dead snags. */
static void fallen_tree(float z, float dx, unsigned h, float side) {
    float dir = (h >> 12) % 3 ? -side : side;
    float mag = 0.22f + (h % 30) * 0.01f;
    force_lean = dir * mag; force_dead = (h >> 20) % 4 == 0;
    trunk(z, dx, h);
    force_lean = 0; force_dead = 0;
}

/* Trunks on the running path, one candidate per PCELL, only where the forest is complete. Same answer for drawing,
   the player and the zombies. u: world distance, x: metres from the centre line. */
#define PCELL 0.67f   /* 1.33: same trunks per area over the wider run area */
static float treef(float u);
static float path_rad(unsigned h) {                                /* collision half-width of a path trunk: its drawn radius plus some root flare */
    float r = (0.30f + (h & 15) * 0.022f) * ((h >> 12) % 6 == 0 ? 1.55f : 1.0f);
    if (hashu(h + 99) % 6 == 0) r *= 0.95f;
    r *= 0.85f;
    return r * 1.4f + 0.1f;
}
static int path_tree(int c, float *u, float *x, unsigned *hh) {
    unsigned h = hashu((unsigned)c * 2657 + 4242);
    float tu = (c + 0.15f + (h >> 8) % 70 * 0.01f) * PCELL;
    if ((h >> 16) % 100 >= 65 || treef(tu) < 0.99f) return 0;
    *u = tu; *x = ((h >> 3) % 6081) * 0.01f - (XLIM + 0.4f); *hh = h >> 1;
    return 1;
}

/* Loose stalks, trunks, fence panels, zombies and the ammo box share one far-to-near list. */
#define STEP 0.75f       /* stalk spacing along a wall */
#define CFAR 10.0f
#define TALL 1.45f       /* stalk sprites are enlarged to stand as high as the walls */
/* 1.45: dead trees in the graveyard run area, a hanged zombie on each; one per HCELL metres. hx is where the body hangs. */
#define HCELL 50.0f
#define HG_REACH 3.6f    /* it starts grabbing this far ahead */
#define HG_ARM 1.4f      /* rope this far from the trunk (m), one branch each side */
#define HG_UP(side) ((side) < 0 ? 0.25f : 0.75f)    /* branch and body raised by this: left low, right high */
static int hang_tree(int c, float *u, float *x, unsigned *hh) {
    unsigned h = hashu((unsigned)c * 6151 + 777);
    float tu = (c + 0.15f + (h >> 4) % 71 * 0.01f) * HCELL;
    if (c < 0 || gravef(tu) < 0.99f) return 0;
    *u = tu; *x = ((h >> 11) % 2001) * 0.01f - 10.0f;
    *hh = h;
    return 1;
}
static int hang_near(float u, float x) {       /* keeps stones and coffins clear of the tree */
    float tu, tx; unsigned h;
    return hang_tree((int)floorf(u / HCELL), &tu, &tx, &h) && fabsf(tu - u) < 1.6f && fabsf(x - tx) < 2.4f;
}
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
/* 0.61: gravestones are solid, like path trunks. stone_slot() gives the stone in slot j of cell c exactly as the world draws it, so drawing
   and the player agree. stone_rad() is how far from its middle the player is held (half the base width of its picture plus some room). */
static int stone_slot_raw(int c, int j, float *u, float *wx, unsigned *hp) {
    float gf0 = gravef((c + 0.5f) * SCELL);
    if (gf0 <= 0.01f) return 0;
    unsigned h = hashu((unsigned)c * 1237 + (unsigned)j * 7919 + 777);
    if ((h >> 8) % 100 >= (unsigned)(gf0 * 72)) return 0;              /* thins out toward the scene edges */
    *u = (c + 0.5f + ((int)((h >> 16) % 100) - 50) * 0.001f) * SCELL;    /* 1.16: one row per cell */
    *wx = (j & 1 ? 1 : -1) * (2.2f + (j / 2) * 2.6f + ((int)((h >> 12) & 63) - 32) * 0.006f);   /* columns with an aisle down the middle */
    *hp = h;
    return 1;
}
static int stone_slot(int c, int j, float *u, float *wx, unsigned *hp) { return stone_slot_raw(c, j, u, wx, hp) && !hang_near(*u, *wx); }
static float stone_bw[24];                                              /* half width of the base of each stone picture, metres at scale 1 */
static void stone_measure(void) {
    for (int f = 0; f < 24; f++) {
        stone_bw[f] = 0.4f;
        if (f >= stones.n || !stones.span[0][f]) continue;
        const Uint16 *sg = stones.span[0][f];
        int h = stones.h[0], best = 0;
        for (int y = h * 55 / 100; y < h * 98 / 100; y++) { int w = (int)sg[y * 2 + 1] - (int)sg[y * 2]; if (w > best) best = w; }
        if (best > 0) stone_bw[f] = best * 0.5f * stones.cw / stones.w[0];
    }
}
static float stone_rad(unsigned id) {                                   /* id: the item id of the drawn stone (h >> 12) */
    unsigned hh = id * 2654435761u;
    int fr = stone_frame(hh >> 8);
    float r = stone_bw[fr % 24] * stone_scale(fr, hh >> 4) * 0.8f + 0.28f;
    return r < 0.45f ? 0.45f : r > 1.1f ? 1.1f : r;
}
static void blob(int cx, int cy, int rx, int ry, Uint32 col, int amax, unsigned char depth);
/* Candle lantern: a warm halo, a bright core and a pool of light on the ground, flickering. */
static void lantern_glow(int cx, int foot, float s, float z, int id) {
    if (z > 55) return;
    float t = g.time, fl = 0.80f + 0.13f * sinf(t * 9.1f + id * 0.37f) + 0.07f * sinf(t * 23.0f + id), fd = 1.0f - z / 60.0f;
    int cy = foot - (int)(0.2f * s), rp = (int)(2.6f * s);
    unsigned char d = zq(z);
    blob(cx, foot, rp, (int)(rp * (eyeh / (z + 2.0f)) * 0.9f) + 1, rgb(255, 150, 60), (int)(52 * fl * fd), d);
    blob(cx, cy, (int)(1.8f * s), (int)(1.5f * s), rgb(255, 160, 70), (int)(44 * fl * fd), d);
    blob(cx, cy, (int)(0.55f * s), (int)(0.5f * s), rgb(255, 200, 120), (int)(120 * fl * fd), d);
}

#define GVN 24
static struct { float u, x, trig; int id, on, box, zi, var, mir, type, dead, gib; } gv[GVN];   /* 0.33: graves with a zombie in them: world distance, world x, z at which it digs out, stone look */
static int gvi;
/* 1.32: is the zombie inside (or climbing out of) casket slot i? */
static int in_casket(int zi) {
    const Zombie *q = &g.zed[zi];
    return rise_ok && q->box && q->st && gv[q->gn].on && gv[q->gn].box && gv[q->gn].zi == zi;
}
/* 1.32: coffins lying about the graveyard. They use the gravestones' columns, half way between two rows, and never two side by side.
   *fr: picture in coffins.zs; *rad: how far from its middle the player is held. */
static int coffin_slot_raw(int c, int j, float *u, float *wx, int *fr, int *mir, float *rad) {
    if (!rise_ok || c < 0 || ((j / 2 + c) & 1)) return 0;
    float gf0 = gravef(c * SCELL);
    if (gf0 <= 0.5f) return 0;
    unsigned h = hashu((unsigned)c * 2477 + (unsigned)j * 6151 + 99);
    if ((h >> 8) % 100 >= (unsigned)(gf0 * 34)) return 0;
    *u = c * SCELL + ((int)((h >> 16) % 100) - 50) * 0.004f;
    *wx = (j & 1 ? 1 : -1) * (2.3f + (j / 2) * 2.6f + ((int)((h >> 22) & 63) - 32) * 0.004f);
    *fr = 2 + (int)((h >> 3) % (COF_N - 2)); *mir = (h >> 2) & 1;
    float r = ccut[*fr].s.cw * 0.36f + 0.25f;
    *rad = r < 0.55f ? 0.55f : r > 1.1f ? 1.1f : r;
    return 1;
}
static int coffin_slot(int c, int j, float *u, float *wx, int *fr, int *mir, float *rad) { return coffin_slot_raw(c, j, u, wx, fr, mir, rad) && !hang_near(*u, *wx); }
/* 1.45: the hanging tree. The trunk is a slim dead tree; the branch, rope and body are drawn here. */
static void hang_side(float side, unsigned h, float rad, float z, int tcx, float x, float camx);
static inline void put(int x, int y, Uint32 c, unsigned char d);
static void hang_draw(int c, float z, float dx, float camx) {
    float u, x; unsigned h;
    if (!hang_tree(c, &u, &x, &h)) return;
    float rad = (0.30f + ((h >> 3) & 15) * 0.022f) * 0.81f;       /* the slim dead trunk's radius, as trunk() makes it */
    hang_side(-1.0f, h, rad, z, W / 2 + (int)(dx * F / z), x, camx);
    hang_side(1.0f, h >> 5, rad, z, W / 2 + (int)(dx * F / z), x, camx);
    force_dead = force_slim = 1; trunk(z, dx, h >> 3); force_dead = force_slim = 0;     /* last: it covers where the branches join */
}
/* one branch with its rope and body; side -1 left, +1 right */
static void hang_side(float side, unsigned h, float rad, float z, int tcx, float x, float camx) {
    float sc = F / z, dir = side, hx = x + side * HG_ARM, up = HG_UP(side), t = g.time, ph = (h & 63) * 0.1f + side;
    int ground = HOR + (int)(eyeh * sc), hcx = W / 2 + (int)((hx - camx) * sc);
    unsigned char d = zq(z);

    /* the branch: filled column by column, lit along its top by the moon */
    int len = (int)((HG_ARM + 0.8f) * sc);
    for (int i = 0; i <= len; i++) {
        int px = tcx + (int)dir * i;
        if (px < 0 || px >= W || len < 1) continue;
        float f = (float)i / len, ym = 2.55f + up * fminf(1.0f, 0.4f + f) + 0.55f * f - 0.2f * f * f + 0.035f * sinf(f * 17 + ph);
        float past = fmaxf(0.0f, f * (HG_ARM + 0.8f) - rad), col = fmaxf(0.0f, 1 - past / 0.45f);   /* swells into the bark */
        col *= col;
        int top = ground - (int)((ym + 0.14f * (1 - f) + 0.02f + 0.11f * col) * sc), bot = ground - (int)((ym - 0.12f * (1 - f) - 0.2f * col) * sc);
        for (int y = top; y <= bot; y++) {
            int k = (int)(hashu((unsigned)(int)(f * 90) * 31 + (unsigned)((y - top) * 9 / (bot - top + 1))) % 14);
            int lit = y - top <= (bot - top) / 5 ? (int)(26 * (1 - col)) : 0;
            if (y >= 0 && y < H) put(px, y, fogged(22 + k + lit, 20 + k + lit, 19 + k + lit + lit / 3, z), d);
        }
    }
    Uint32 wood = fogged(30, 27, 26, z);
    for (int k = 0; k < 2; k++) {                       /* bare twigs */
        float bx = tcx + dir * len * (0.55f + 0.3f * k), tf = 0.55f + 0.3f * k, by = ground - (2.55f + up * fminf(1.0f, 0.4f + tf) + 0.55f * tf - 0.2f * tf * tf + 0.035f * sinf(tf * 17 + ph)) * sc;   /* on the branch */
        limb(bx, by, bx + dir * 0.3f * sc, by - (0.55f - 0.2f * k) * sc, 0.05f * sc, 1, wood, d);
        limb(bx + dir * 0.17f * sc, by - 0.29f * sc, bx + dir * 0.48f * sc, by - 0.36f * sc, 0.025f * sc, 1, wood, d);
    }
    if (!spr_ok) return;

    /* 1.48: the body is a pendulum on a taut rope. It turns about the branch, the head lolls on its own; near the player it
       swings at him, arms out. */
    float near = z < HG_REACH && fabsf(camx - hx) < 2.2f ? fminf(1.0f, (HG_REACH - z) / (HG_REACH * 0.5f)) : 0;
    Zombie q = {0};
    q.type = h % SPR_TYPES; q.side = camx > hx ? 1 : -1; q.wob = ph; q.at = (HG_REACH - z) / SPEED;
    const Sprite *sp = &spr[q.type];
    float tw = fmodf(t + ph, 3.1f);                     /* at rest it hangs limp, with a twitch now and then */
    int fr = near > 0 ? reach_frame(&q) : tw < 0.45f ? (int)(t * 12) % SPR_WALK : 0, ef = eye_index(fr);
    float mm = sp->ch * spr_tall / sp->h[0];            /* metres per full-size sprite pixel */
    float un = (sp->eye[ef][0] + sp->eye[ef][2]) * 0.5f, vn = (sp->eye[ef][1] + sp->eye[ef][3]) * 0.5f + 0.17f / mm;
    float f0 = HG_ARM / (HG_ARM + 0.8f), pivh = 2.55f + up + 0.55f * f0 - 0.2f * f0 * f0 + 0.035f * sinf(f0 * 17 + ph);
    float v0 = (sp->eye[0][1] + sp->eye[0][3]) * 0.5f + 0.17f / mm;
    float L = pivh - (0.2f + up + (sp->h[0] - v0) * mm - sp->foot * spr_tall);   /* rope length, same in every pose */
    float beat = sinf(t * 5.2f + ph);
    float th = 0.055f * sinf(t * 2.1f + ph) + near * (fmaxf(-0.25f, fminf(0.25f, (camx - hx) * 0.3f)) + 0.2f * sinf(t * 3.9f + ph));
    float phi = th * 1.35f + near * 0.05f * sinf(t * 11 + ph);                   /* the legs trail the swing */
    float tilt = (side < 0 ? -1.0f : 1.0f) * (0.3f - 0.2f * near) + near * 0.12f * sinf(t * 9 + ph), hphi = phi * 0.3f + tilt;
    float zs = z - near * 0.4f * fmaxf(0.0f, beat), s2 = F / zs;                 /* it swings out toward him */
    unsigned char db = zq(zs);
    float bx = hx + L * sinf(th);
    float nx = W / 2 + (bx - camx) * s2, ny = HOR + (eyeh - (pivh - L * cosf(th))) * s2;
    float pvx = hcx, pvy = ground - pivh * sc;
    float m = mm * s2;                                   /* screen pixels per sprite pixel */
    int l = 0, need = (int)(sp->ch * s2 * spr_tall);
    while (l + 1 < SPR_LEVELS && sp->h[l + 1] >= need) l++;
    while (l + 1 < SPR_LEVELS && !sp->px[l][fr]) l++;
    float kl = (float)sp->w[l] / sp->w[0];
    int sw = sp->w[l], sh = sp->h[l], iun = (int)(un * kl), ivn = (int)(vn * kl);
    const Uint16 *src = sp->px[l][fr];
    int headw = (int)(0.19f / mm * kl);                  /* half width of the part that turns with the head */

    /* half width of the neck, read from the picture, so the noose fits it */
    int nl = 0, nr = 0, cap = (int)(0.11f / mm * kl) + 1;
    if (iun >= 0 && iun < sw && ivn >= 0 && ivn < sh) {
        while (nl < cap && iun - nl - 1 >= 0 && src[ivn * sw + iun - nl - 1] != 0xF81F) nl++;
        while (nr < cap && iun + nr + 1 < sw && src[ivn * sw + iun + nr + 1] != 0xF81F) nr++;
    }
    float hw = fmaxf(0.055f, fminf(0.11f, (nl + nr) * 0.5f / kl * mm)) * s2;

    Uint32 rope = fogged(128, 106, 70, z), dark = fogged(52, 40, 26, z);
    float rw = fmaxf(1.0f, 0.036f * s2), knot = tilt < 0 ? 1.0f : -1.0f;      /* the head is pushed away from the knot */
    float hc = cosf(hphi), hs = sinf(hphi);
    float kx = nx + knot * hw * hc - 0.02f * s2 * hs, ky = ny - knot * hw * hs - 0.02f * s2 * hc;

    shadow((int)nx, ground, sc, 0.3f, z);
    Uint32 fogc = fog_at((int)nx);
    unsigned rfa = (unsigned)fog_q(fog_zd(zs), 8), inv = 256 - rfa;
    for (int head = 0; head < 2; head++) {
        if (head) {                                      /* the taut rope: behind the head, over the shoulders */
            limb(kx, ky, pvx, pvy, rw, rw, dark, db);
            limb(kx, ky, pvx, pvy, rw * 0.55f, rw * 0.55f, rope, db);
        }
        float an = head ? hphi : phi, c = cosf(an), sn = sinf(an), mpx = m / kl;   /* screen pixels per level pixel */
        float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
        for (int k = 0; k < 4; k++) {
            float u = ((k & 1 ? sw : 0) - iun) * mpx, v = ((k & 2 ? (head ? ivn : sh) : 0) - ivn) * mpx;
            float X = nx + u * c + v * sn, Y = ny - u * sn + v * c;
            x0 = fminf(x0, X); x1 = fmaxf(x1, X); y0 = fminf(y0, Y); y1 = fmaxf(y1, Y);
        }
        int xa = x0 < 0 ? 0 : (int)x0, xb = x1 >= W ? W - 1 : (int)x1, ya = y0 < 0 ? 0 : (int)y0, yb = y1 >= H ? H - 1 : (int)y1;
        float inc = 1 / mpx;
        for (int y = ya; y <= yb; y++) {
            float dx = xa + 0.5f - nx, dy = y + 0.5f - ny;
            float u = iun + (dx * c - dy * sn) * inc, v = ivn + (dx * sn + dy * c) * inc;
            for (int x = xa; x <= xb; x++, u += c * inc, v += sn * inc) {
                if (u < 0 || v < 0 || u >= sw || v >= sh) continue;
                int iu = (int)u, iv = (int)v, ishead = iv < ivn && abs(iu - iun) <= headw;
                if (ishead != head && !(head == 0 && iv >= ivn - 2)) continue;
                unsigned col = src[iv * sw + iu];
                if (col == 0xF81F) continue;
                Uint32 p = X565(col);
                Uint32 rb = (((p & 0xFF00FF) * inv + (fogc & 0xFF00FF) * rfa) >> 8) & 0xFF00FF;
                Uint32 gg = (((p & 0xFF00) * inv + (fogc & 0xFF00) * rfa) >> 8) & 0xFF00;
                put(x, y, rb | gg, db);
            }
        }
    }
    /* the noose: a band that dips round the front of the neck, shaded on both edges, and the knot by the ear */
    float lx = 0, ly = 0;
    for (int i = 0; i <= 6; i++) {
        float a = -1 + i / 3.0f, u = a * hw * knot, v = (0.035f * (1 - a * a) - 0.02f * fmaxf(0.0f, a)) * s2;
        float X = nx + u * hc + v * hs, Y = ny - u * hs + v * hc;
        if (i) {
            limb(lx, ly, X, Y, rw * 1.5f, rw * 1.5f, dark, db);
            limb(lx, ly - rw * 0.2f, X, Y - rw * 0.2f, rw * 0.7f, rw * 0.7f, rope, db);
        }
        lx = X; ly = Y;
    }
    int kr = (int)(0.035f * s2) + 1;
    blob((int)kx, (int)ky, kr, kr * 4 / 3, dark, 255, db);
    blob((int)kx, (int)ky - kr / 4, kr * 2 / 3, kr * 2 / 3, rope, 255, db);
    limb(kx, ky + kr, kx + knot * 0.02f * s2, ky + 0.2f * s2, rw * 0.8f, 1, rope, db);   /* the loose end */
    for (int k = -1; k <= 1; k++)                        /* turns of rope round the branch */
        limb(pvx + k * rw, pvy - 0.1f * sc, pvx + k * rw * 1.4f, pvy + 0.09f * sc, rw * 0.7f, rw * 0.7f, k ? dark : rope, d);
    if ((zs > 3 && zs < 28) || near > 0)                 /* pale eyes */
        for (int e = 0; e < 2; e++) {
            float u = (sp->eye[ef][e * 2] - un) * m, v = (sp->eye[ef][e * 2 + 1] - vn) * m;
            int px = (int)(nx + u * hc + v * hs) - 1, y = (int)(ny - u * hs + v * hc) - 1;
            if (px >= 0 && px + 2 <= W && y >= 0 && y < H - 1 && zb[y][px >> 1] >= db) rect(px, y, 2, 2, rgb(170, 186, 150));
        }
}

/* A grave: a fresh mound while the zombie sleeps, heaving and shedding clods in the last second before it digs, then an open hole with a heap of earth. */
static void grave_site(int i, float z, float dx) {
    float s = F / z;
    int cx = W / 2 + (int)(dx * s), foot = HOR + (int)(eyeh * s);
    unsigned char d = zq(z);
    float rt = (gv[i].trig - (gv[i].u - g.dist)) / SPEED;           /* 0.61: seconds since it began to dig; negative before */
    float o = rt < 0 ? 0 : rt > 0.5f ? 1 : rt / 0.5f;               /* how far the mound has fallen open into the hole */
    if (o < 1) {
        float k = rt > -STIR_T ? 1 + (rt < 0 ? rt : 0) / STIR_T : 0;   /* 0 to 1 over the last second: the earth is moving */
        int jx = (int)(sinf(g.time * 37 + gv[i].id) * 0.022f * k * s);
        float hv = (1 + k * 0.45f * (0.5f + 0.5f * sinf(g.time * 8.5f + gv[i].id * 0.7f))) * (1 - 0.5f * o);
        blob(cx + jx, foot - (int)(0.10f * s * hv), (int)(0.85f * s), (int)(0.30f * s * hv) + 1, fogged(36, 30, 26, z), (int)(245 * (1 - o)), d);
        blob(cx - (int)(0.10f * s) + jx, foot - (int)(0.22f * s * hv), (int)(0.50f * s), (int)(0.11f * s * hv) + 1, fogged(86, 76, 66, z), (int)(170 * (1 - o)), d);
        if (k > 0.1f) {
            Uint32 clod = fogged(46, 40, 35, z);
            for (int c = 0; c < 5; c++) {                           /* clods hopping on the mound */
                float ph = g.time * 2.3f + c * 0.29f + (gv[i].id & 255) * 0.01f;
                ph -= floorf(ph);
                float up = 4 * ph * (1 - ph) * 0.32f * k, ox = (((c * 53 + gv[i].id) & 127) / 63.5f - 1) * 0.55f;
                int px = cx + (int)(ox * s), py = foot - (int)((0.22f * hv + up) * s);
                if (zb[py > 0 ? py : 0][(px > 0 && px < W ? px : 0) >> 1] >= d) rect(px, py, 2, 2, clod);
            }
            blob(cx + jx, foot - (int)(0.28f * s * hv), (int)(0.45f * s * k) + 1, (int)(0.05f * s) + 1, fogged(74, 68, 60, z), (int)(60 * k), d);   /* a little dust */
        }
    }
    if (o > 0) {
        blob(cx, foot, (int)(1.0f * s * (0.7f + 0.3f * o)), (int)(0.26f * s) + 1, fogged(36, 30, 26, z), (int)(230 * o), d);
        blob(cx, foot, (int)(0.70f * s), (int)(0.17f * s) + 1, fogged(4, 3, 3, z), (int)(255 * o), d);
        blob(cx + (int)(1.0f * s * o), foot - (int)(0.05f * s), (int)(0.55f * s * o) + 1, (int)(0.15f * s * o) + 1, fogged(30, 25, 22, z), (int)(235 * o), d);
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

/* Vignette: smooth fall-off toward the edges, a multiplier (256 = unchanged) from tables made at start.
   0.52: the same pass also dims everything below the horizon a little (DIM_LEVEL, 256 = off), fading in over DIM_RAMP rows so there is no
   seam against the horizon haze, and leaves the sky rows alone. vg 0: no vignette, only the dimming (fx off). dim 0: vignette only. */
#define DIM_LEVEL 216          /* 0.52: brightness below the horizon, x/256 (was 256). Lower = darker */
#define DIM_RAMP 70            /* rows below the horizon over which the dimming fades in */
static unsigned short vgx[SW], vgy[SH], dmy[SH];
static void build_vignette(void) {
    for (int x = 0; x < SW; x++) { int e = x < SW - 1 - x ? x : SW - 1 - x; float f = 1 - ramp((float)e, 0, 150); vgx[x] = (unsigned short)(256 - 118 * f * f); }
    for (int y = 0; y < SH; y++) {
        int e = SH - 1 - y;
        float t = 1 - ramp((float)y, 0, 80), b = 1 - ramp((float)e, 0, 90);
        float f = t > b ? t : b;
        vgy[y] = (unsigned short)(256 - 100 * f * f);
        float k = ramp((float)y, SHOR + 6, SHOR + DIM_RAMP); k = k * k * (3 - 2 * k);      /* smoothstep */
        dmy[y] = (unsigned short)(256 - (256 - DIM_LEVEL) * k + 0.5f);
    }
}
static void vignette_rows(int y0, int y1, const void *arg) {
    int vg = ((const int *)arg)[0], dim = ((const int *)arg)[1];
    for (int y = y0; y < y1; y++) {
        int ly = flip ? SH - 1 - y : y;
        unsigned my = vg ? vgy[ly] : 256, dr = dim ? dmy[ly] : 256;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + y * buf->pitch);
        if (dr == 256 && my == 256) {
            if (!vg) continue;
            int x0 = 0;
#ifdef __ARM_NEON
            for (; x0 + 4 <= 150; x0 += 4)
                for (int k = 0; k < 2; k++) {
                    int at = k ? SW - 4 - x0 : x0;               /* vgx is mirrored, so vgx[at + i] is right on both sides */
                    uint32x4_t m = { vgx[at], vgx[at + 1], vgx[at + 2], vgx[at + 3] };
                    m = vmulq_n_u32(m, 0x10001);
                    uint32x4x2_t z = vzipq_u32(m, m);
                    scale4(p + at, vreinterpretq_u16_u32(z.val[0]), vreinterpretq_u16_u32(z.val[1]));
                }
#endif
            for (int x = x0; x < 150; x++) {
                unsigned m = vgx[x];
                for (int k = 0; k < 2; k++) {
                    Uint32 *q = k ? &p[SW - 1 - x] : &p[x], c = *q;
                    *q = ((((c & 0xFF00FF) * m) >> 8) & 0xFF00FF) | ((((c & 0xFF00) * m) >> 8) & 0xFF00);
                }
            }
#ifdef __ARM_NEON
        } else {                                             /* 1.05: whole rows, eight pixels at a time; same sums as below */
            uint16x8_t vmy = vdupq_n_u16((uint16_t)my);
            uint16x4_t vdr = vdup_n_u16((uint16_t)dr);
            for (int x = 0; x < SW; x += 8) {
                uint16x8_t m = vg ? vminq_u16(vld1q_u16(vgx + x), vmy) : vdupq_n_u16(256);
                m = vcombine_u16(vshrn_n_u32(vmull_u16(vget_low_u16(m), vdr), 8), vshrn_n_u32(vmull_u16(vget_high_u16(m), vdr), 8));
                uint8x8x4_t px = vld4_u8((const uint8_t *)(p + x));
                for (int c = 0; c < 3; c++) px.val[c] = vshrn_n_u16(vmulq_u16(vmovl_u8(px.val[c]), m), 8);
                px.val[3] = vdup_n_u8(0);
                vst4_u8((uint8_t *)(p + x), px);
            }
        }
#else
        } else if (!vg) {                                    /* dimming only */
            for (int x = 0; x < SW; x++) {
                Uint32 c = p[x];
                p[x] = ((((c & 0xFF00FF) * dr) >> 8) & 0xFF00FF) | ((((c & 0xFF00) * dr) >> 8) & 0xFF00);
            }
        } else {
            for (int x = 0; x < SW; x++) {
                unsigned m = vgx[x] < my ? vgx[x] : my;
                if (dr != 256) m = (m * dr) >> 8;
                Uint32 c = p[x];
                p[x] = ((((c & 0xFF00FF) * m) >> 8) & 0xFF00FF) | ((((c & 0xFF00) * m) >> 8) & 0xFF00);
            }
        }
#endif
    }
}
static void vignette(int vg, int dim) {
    int a[2] = { vg, dim };
    par_rows(vignette_rows, 0, SH, a);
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
#ifdef __ARM_NEON
/* 1.37: one 16-pixel piece of a haze row: eight pixel pairs, the strength going from `from` towards `to`, both 3 or more.
   Same sums as mix2() with a = from + (to - from) * q / 16. q: the leftmost of the 16 pixels. */
static inline void haze16(Uint32 *q, Uint32 fc, int from, int to) {
    static const int16_t step[2][8] = {{0, 2, 4, 6, 8, 10, 12, 14}, {14, 12, 10, 8, 6, 4, 2, 0}};
    int16x8_t t = vmulq_n_s16(vld1q_s16(step[flip != 0]), (int16_t)(to - from));
    t = vaddq_s16(t, vandq_s16(vshrq_n_s16(t, 15), vdupq_n_s16(15)));          /* divide by 16 towards zero, as C does */
    uint8x8_t a = vmovn_u16(vreinterpretq_u16_s16(vaddq_s16(vshrq_n_s16(t, 4), vdupq_n_s16((int16_t)from))));
    uint8x8_t f = vreinterpret_u8_u32(vdup_n_u32(fc));
    uint8x16_t keep = vreinterpretq_u8_u32(vdupq_n_u32(0xFFFFFF));
#define HAZE4(n, al, ar) do { \
        uint8x8_t aa = vdup_lane_u8(a, al), ab = vdup_lane_u8(a, ar); \
        uint8x16_t px = vreinterpretq_u8_u32(vld1q_u32(q + (n))); \
        uint16x8_t lo = vmull_u8(vget_low_u8(px), vsub_u8(vdup_n_u8(0), aa)), hi = vmull_u8(vget_high_u8(px), vsub_u8(vdup_n_u8(0), ab)); \
        lo = vmlal_u8(lo, f, aa); hi = vmlal_u8(hi, f, ab); \
        vst1q_u32(q + (n), vreinterpretq_u32_u8(vandq_u8(vcombine_u8(vshrn_n_u16(lo, 8), vshrn_n_u16(hi, 8)), keep))); \
    } while (0)
    HAZE4(0, 0, 1); HAZE4(4, 2, 3); HAZE4(8, 4, 5); HAZE4(12, 6, 7);
#undef HAZE4
}
#endif
static void haze_rows(int y0, int y1, const void *arg) {
    float camx = *(const float *)arg, t = g.time;
    for (int y = y0; y < y1; y++) {
        float base = y >= HOR ? 232 : 232 * expf(-(HOR - y) / (F * 0.115f * (0.6f + 0.4f * fog_dm))) * ramp((float)y, HAZE_TOP, HAZE_TOP + 60.0f);
        if (base < 3) continue;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        float rough = y >= HOR ? 0 : ramp((float)(HOR - y), 0, 24);       /* the noise fades out at the horizon line itself */
        int prev = 0, flat = clampi((int)base, 0, 244);
        for (int x = 0; x <= W; x += 16) {
            int cur = flat;                                                  /* 1.37: below the horizon there is no noise to look up */
            if (rough != 0) {
                int nv = mist_at(x * 0.018f + camx * 0.12f + t * 0.35f, y * 0.055f) - 128;
                cur = clampi((int)(base * (1 + rough * nv / 90.0f)), 0, 244);
            }
#ifdef __ARM_NEON
            if (x && prev >= 3 && cur >= 3) haze16(&p[flip ? W - x : x - 16], fog_at(x - 8), prev, cur);
            else
#endif
            if (x && (prev >= 3 || cur >= 3)) {
                Uint32 fc = fog_at(x - 8);
                for (int q = 0; q < 16; q += 2) {
                    int a = prev + (cur - prev) * q / 16, i = flip ? W - 2 - (x - 16 + q) : x - 16 + q;
                    if (a < 3) continue;
                    mix2(&p[i], fc, a);
                }
            }
            prev = cur;
        }
    }
}
static void horizon_fog(float camx) {
    if (!scene_ok) return;
    par_rows(haze_rows, HAZE_TOP, HOR + nfog + 1, &camx);
}

/* The moon's light in the ground fog: the ground palettes end at the plain fog colour, this adds the glow by column. */
static void glow_rows(int y0, int y1, const void *arg) {       /* 1.37: shared by both cores */
    Uint32 base = *(const Uint32 *)arg;
    for (int y = y0; y < y1; y++) {
        int a = fog_q(fog_zd(EYE * F / (y - HOR)), 0);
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
static void ground_glow(void) {
    if (!scene_ok) return;
    Uint32 base = rgb(SKY[0], SKY[1], SKY[2]);
    int y0 = HOR + nfog + 1, y1 = y0;
    while (y1 < H && fog_q(fog_zd(EYE * F / (y1 - HOR)), 0) >= 24) y1++;     /* the rows the glow still reaches */
    par_rows(glow_rows, y0, y1, &base);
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
typedef struct { const unsigned char (*src)[PW]; int x0, y0, w, xa, ya, sx, sy, amax, mir; Uint32 fc; unsigned char d; } PuffArg;
static void puff_rows(int r0, int r1, const void *arg) {          /* 1.04: pairs of rows, so a big clump can use both cores */
    const PuffArg *A = arg;
    const unsigned char (*src)[PW] = A->src;
    int x0 = A->x0, y0 = A->y0, w = A->w, xa = A->xa, ya = A->ya, sx = A->sx, sy = A->sy, amax = A->amax, mir = A->mir;
    Uint32 fc = A->fc; unsigned char d = A->d;
    for (int i2 = r0; i2 < r1; i2++) {
        int y = ya + i2 * 2;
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
            mix2(&a0[i], fc, a); mix2(&a1[i], fc, a);
        }
    }
}
static void puff(float z, float dx, unsigned h) {
    float s = F / z, rx = 1.6f + (h % 100) * 0.018f, top = 0.8f + ((h >> 7) % 100) * 0.011f;
    float cf = cornf(g.dist + z), gm = gmistf(g.dist + z);
    float wx = dx + g.camx;
    float str = (185 + 40 * gm - 75 * cf) * ramp(z, 2.5f, 7) * (1 - ramp(z, PUFF_FAR - 8, PUFF_FAR)) * ramp(14 - fabsf(wx), 0, 3);
    if (str < 4) return;
    int cx = W / 2 + (int)(dx * s), w = (int)(2 * rx * s), hgt = (int)((top + 0.25f) * s);
    int x0 = cx - w / 2, y0 = HOR + (int)((eyeh - top) * s);
    if (w < 4 || hgt < 4) return;
    int near = (int)(256 * (1 - ramp(z, 6, 24)));
    Uint32 fc = fog_at(cx) + scale3(0x0E1118, near);          /* near clumps catch a little more light */
    unsigned char d = zq(z);
    int sx = (PW << 16) / w, sy = (PH << 16) / hgt, amax = (int)str, mir = (h >> 3) & 1;
    const unsigned char (*src)[PW] = puffa[(h >> 11) % NPUFF];
    int xa = x0 < 0 ? -x0 & ~1 : 0, ya = y0 < 0 ? -y0 & ~1 : 0;
    int ylim = hgt < H - 1 - y0 ? hgt : H - 1 - y0;
    if (ylim <= ya) return;
    int pairs = (ylim - ya + 1) / 2;
    PuffArg A = { src, x0, y0, w, xa, ya, sx, sy, amax, mir, fc, d };
    if (pairs * 2 * (w < W ? w : W) >= 4 * PAR_MIN_PX) par_rows(puff_rows, 0, pairs, &A);   /* a clump costs a quarter per pixel */
    else puff_rows(0, pairs, &A);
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
static void canopy_rows(int b0, int b1, const void *arg) {   /* 1.04: block rows (320x240), both cores */
    float camx = *(const float *)arg;
    Uint32 dk = rgb(9, 11, 17);
    for (int by = b0; by < b1; by++) {
        int y = by * 2 + 1;
        float z = (CANH - eyeh) * F / (HOR - y), w = treef(g.dist + z);
        int k = (int)(w * 245 * (1 - 0.75f * ramp(z, 9, 36)));
        if (k < 6) continue;
        const unsigned char *row = canopy[z > 14] + (((int)((g.dist + z) * 16)) & 255) * 256;
        float step = z / F * 2 * 16;
        unsigned u = (unsigned)(int)((camx * 16 - 160 * step + 4096) * 65536);
        int du = (int)(step * 65536);
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - y : y - 1) * buf->pitch);
        Uint32 *q = (Uint32 *)((Uint8 *)buf->pixels + (flip ? H - 1 - y : y) * buf->pitch);
        for (int x = 0; x < W / 2; x++, u += du) {
            int a = row[(u >> 16) & 255] * k >> 8, i = flip ? W - 2 - 2 * x : 2 * x;
            if (a) { mix2(&p[i], dk, a); mix2(&q[i], dk, a); }
        }
    }
}
static void draw_canopy(float camx) {
    if (treef(g.dist) <= 0 && treef(g.dist + 20) <= 0 && treef(g.dist + 45) <= 0 && treef(g.dist + 90) <= 0 && treef(g.dist + 200) <= 0) return;
    par_rows(canopy_rows, 0, (HOR - 24) / 2, &camx);
}

/* ---- Airdrop crate with a burning green flare (0.24) ----
   A crate lies on the path, a flare burns on it. The flare shows from far away: a green glow, sparks and a smoke column
   that rises above the corn walls. Near the crate there is a green pool of light on the ground (fx 0 switches off the smoke
   and the pool; the crate, glow and sparks stay, as they are how the player finds it). */
#define BOX_VIS 100.0f                         /* the glow and smoke can be seen from this far */
#define BOX_FAR 60.0f                          /* a new crate comes into view this far ahead (plus up to 20 m) */
#define BOX_GAP_LO 80.0f                       /* 0.54: extra metres of nothing before the next crate (about 20 to 35 s at 4 m/s) */
#define BOX_GAP_HI 140.0f
static unsigned char blob_lut[64];
static void build_blob(void) {
    for (int i = 0; i < 64; i++) { float t = 1 - i / 64.0f; blob_lut[i] = (unsigned char)(255 * t * t); }
}
/* The pixel at logical (x, y), whatever the flip. */
static inline Uint32 *pxp(int x, int y) {
    return (Uint32 *)((Uint8 *)buf->pixels + (flip ? buf->h - 1 - y : y) * buf->pitch) + (flip ? buf->w - 1 - x : x);
}
/* A soft ellipse of colour col, strongest (amax/256) in the middle, fading to nothing at the edge. Works on pixel pairs,
   and not where a nearer corn wall stands (zb). */
static void blob(int cx, int cy, int rx, int ry, Uint32 col, int amax, unsigned char depth) {
    if (rx < 1) rx = 1;
    if (ry < 1) ry = 1;
    if (amax < 4) return;
    int y0 = cy - ry < 0 ? 0 : cy - ry, y1 = cy + ry >= buf->h ? buf->h - 1 : cy + ry;
    int x0 = (cx - rx < 0 ? 0 : cx - rx) & ~1, x1 = cx + rx >= buf->w ? buf->w - 2 : cx + rx;
    float ix = 64.0f / ((float)rx * rx), iy = 64.0f / ((float)ry * ry);
    for (int y = y0; y <= y1; y++) {
        float ty = (float)(y - cy) * (y - cy) * iy;
        if (ty >= 64) continue;
        for (int x = x0; x <= x1 && x + 1 < buf->w; x += 2) {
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
    for (int c = (int)floorf(u / PCELL) - 2; c <= (int)floorf(u / PCELL) + 2; c++) {
        float tu, tx; unsigned h;
        if (path_tree(c, &tu, &tx, &h) && fabsf(tu - u) < 1.2f && fabsf(tx - x) < 1.0f) return 1;
    }
    return 0;
}

/* A line of square stamps; r 0 is one pixel. Alpha a is applied per stamp, so wide soft lines use a small a. */
static int tl_ymax = H - 1;
static void thick_line(int x0, int y0, int x1, int y1, int r, Uint32 col, int a) {
    int dx = x1 - x0, dy = y1 - y0, n = abs(dx) > abs(dy) ? abs(dx) : abs(dy), sp = r > 1 ? r / 2 : 1;
    if (n < 1) n = 1;
    for (int i = 0; i <= n; i += sp) {
        int x = x0 + dx * i / n, y = y0 + dy * i / n;
        for (int yy = y - r; yy <= y + r; yy++) {
            if (yy < 0 || yy > tl_ymax) continue;
            for (int xx = x - r; xx <= x + r; xx++) if (xx >= 0 && xx < W) mixpx(pxp(xx, yy), col, a);
        }
    }
}

/* ---- 0.61: lightning over the graveyard ----
   Now and then (every 5-12 s) a stroke: a bright flash, a flicker, a returning stroke and a glow that dies away, with a jagged branching
   bolt that reaches down behind the far trees, or (30%) sheet lightning: the clouds glow from inside, no bolt. The clouds light up
   (more where the bolt is), the ground gets a cold wash, and everything above the horizon stays a dark silhouette against the flash. */
static struct { float next, t; int kind, x, seed; } lg = { 4.0f, -1, 0, 0, 0 };
static float lg_lvl;                                       /* flash strength this frame, 0-1 */
static inline float lg_pulse(float t, float c, float r, float f, float a) {
    if (t < c - r) return 0;
    return t < c ? a * (t - (c - r)) / r : a * expf(-(t - c) / f);
}
static float lg_env(float t, int kind) {
    float v, w;
    if (kind == 0) {
        v = lg_pulse(t, 0.04f, 0.03f, 0.035f, 1.0f);
        w = lg_pulse(t, 0.17f, 0.025f, 0.05f, 0.85f); if (w > v) v = w;
        w = lg_pulse(t, 0.33f, 0.03f, 0.09f, 0.60f); if (w > v) v = w;
        w = 0.18f * expf(-t * 3.2f) * (t > 0.04f ? 1.0f : t / 0.04f); if (w > v) v = w;
    } else {
        v = lg_pulse(t, 0.14f, 0.12f, 0.20f, 0.55f);
        w = lg_pulse(t, 0.55f, 0.10f, 0.25f, 0.40f); if (w > v) v = w;
    }
    return v;
}
static void lightning_step(float dt) {
    float gk = gravef(g.dist + 20);
    if (lg.t >= 0) { lg.t += dt; if (lg.t > (lg.kind ? 1.5f : 1.1f)) lg.t = -1; return; }
    if (gk < 0.6f) { lg.next = rnd(2.5f, 5.0f); return; }    /* the clock starts when the graveyard is near */
    if ((lg.next -= dt) > 0) return;
    lg.kind = rand() % 100 < 30; lg.seed = rand(); lg.t = 0; lg.next = rnd(5.0f, 12.0f);
    do lg.x = (int)rnd(50, 590); while (lg.kind == 0 && abs(lg.x - MCX) < 70);     /* not across the moon */
    snd(SN_THUNDER, lg.kind ? 0.65f : 1.0f, (lg.x - W / 2) / (W / 2.0f) * 0.6f, rnd(0.92f, 1.05f), lg.kind ? rnd(1.0f, 2.5f) : rnd(0.4f, 2.0f));   /* 0.62: the thunder comes after the flash */
}
/* The clouds light up: a cold white-blue over the sky, stronger in thick cloud and near the bolt. */
static void lightning_sky(void) {
    static float gcol[W / 2];
    float sig = lg.kind ? 150.0f : 95.0f, amp = lg.kind ? 120.0f : 170.0f;
    for (int x = 0; x < W / 2; x++) { float q = (2 * x - lg.x) / sig; gcol[x] = amp * expf(-0.5f * q * q); }
    int base = (SKW / 2 - 160 + (int)(g.time * SKY_DRIFT)) & (SKW - 1);
    Uint32 fc = rgb(178, 192, 240);
    for (int y = 0; y <= HOR; y++) {
        const unsigned char *sk = skyimg + y * SKW;
        float yf = 1.0f - 0.45f * y / HOR;
        Uint32 *p = pxp(0, y);
        for (int x = 0; x < W / 2; x++) {
            int a = (int)(lg_lvl * ((45 + sk[(base + x) & (SKW - 1)] * 3) + gcol[x] * yf));
            if (a < 2) continue;
            if (a > 235) a = 235;
            if (flip) { mixpx(p - 2 * x, fc, a); mixpx(p - 2 * x - 1, fc, a); }
            else { mixpx(p + 2 * x, fc, a); mixpx(p + 2 * x + 1, fc, a); }
        }
    }
}
/* The bolt: a jagged main channel from the top of the sky down to just above the far trees, with a few side branches, drawn as a wide soft
   glow, a bright middle and a white core. Same shape for every flicker of one stroke. */
static void lightning_bolt(void) {
    if (lg.kind != 0 || lg_lvl < 0.28f) return;
    unsigned sd = (unsigned)lg.seed;
    int sx0[48], sy0[48], sx1[48], sy1[48], sw[48], n = 0;
    int x = lg.x, y = 0, yend = HOR - 4 - (int)(hashu(sd) % 40), bias = (int)(hashu(sd + 1) % 7) - 3, k = 0;
    while (y < yend && n < 24) {
        int ny = y + 10 + (int)(hashu(sd + 10 + k) % 12), nx = x + (int)(hashu(sd + 50 + k) % 29) - 14 + bias;
        if (ny > yend) ny = yend;
        nx = nx < 6 ? 6 : nx > W - 7 ? W - 7 : nx;
        sx0[n] = x; sy0[n] = y; sx1[n] = nx; sy1[n] = ny; sw[n] = 0; n++;
        x = nx; y = ny; k++;
    }
    int main_n = n;
    for (int b = 0; b < 4 && main_n > 5; b++) {                  /* side branches off the main channel */
        int v = 2 + (int)(hashu(sd + 100 + b) % (unsigned)(main_n - 4)), dir = hashu(sd + 120 + b) & 1 ? 1 : -1;
        int bx = sx0[v], by = sy0[v], segs = 3 + (int)(hashu(sd + 140 + b) % 4);
        for (int j = 0; j < segs && n < 46; j++) {
            int nx = bx + dir * (7 + (int)(hashu(sd + 200 + b * 9 + j) % 10)) + (int)(hashu(sd + 300 + b * 9 + j) % 7) - 3;
            int ny = by + 5 + (int)(hashu(sd + 400 + b * 9 + j) % 9);
            if (ny > HOR - 6 || nx < 4 || nx > W - 5) break;
            sx0[n] = bx; sy0[n] = by; sx1[n] = nx; sy1[n] = ny; sw[n] = 1; n++;
            bx = nx; by = ny;
        }
    }
    float lv = lg_lvl * 1.25f; if (lv > 1) lv = 1;
    static const int R[3][2] = {{6, 3}, {2, 1}, {1, 0}}, A[3] = {9, 70, 255};
    Uint32 col[3] = { rgb(120, 145, 255), rgb(190, 205, 255), rgb(255, 255, 255) };
    tl_ymax = HOR - 1;
    for (int layer = 0; layer < 3; layer++)
        for (int i = 0; i < n; i++) thick_line(sx0[i], sy0[i], sx1[i], sy1[i], R[layer][sw[i]], col[layer], (int)(A[layer] * (layer == 2 ? 1.0f : lv)));
    tl_ymax = H - 1;
}
/* The ground and the scenery take a cold wash from the flash (stones and trees on the ground, not the silhouettes above the horizon). */
static void lightning_wash(void) {
    int a = (int)(lg_lvl * (lg.kind ? 22 : 40));
    if (a < 2) return;
    Uint32 fc = rgb(150, 168, 225);
    for (int y = HOR + 1; y < H; y++) { Uint32 *p = pxp(0, y); for (int x = 0; x < W; x++) mixpx(flip ? p - x : p + x, fc, a); }
}

static void ammobox(float camx) {
    float z = g.boxz, s = F / z, t = g.time;
    int cx = W / 2 + (int)((g.boxx - camx) * s), foot = HOR + (int)(eyeh * s);
    unsigned char dq = zq(z);
    float fl = 0.82f + 0.10f * sinf(t * 31) + 0.08f * sinf(t * 13.7f + 1);         /* the flare flickers */
    if (fx && z > 2.0f) {                                   /* green light on the ground around the crate */
        const float RL = 3.4f;
        int ya = HOR + (int)(eyeh * F / (z + RL)), yb = z - RL > 0.6f ? HOR + (int)(eyeh * F / (z - RL)) : H + 60;
        float near = z < 6 ? (z - 2.0f) / 4.0f : 1;
        blob(cx, (ya + yb) / 2, (int)(RL * s), (yb - ya) / 2, rgb(40, 215, 75), (int)(62 * fl * near), dq);
    }
    if (z < FAR_Z) {
        int fk = 140;                                       /* lit by its own flare, so it fogs less than the rest */
        Uint32 fogc = fog_at(cx);
        if (crate_ok) {
            cast_sprite(&crate, (g.have & (1 << g.boxw)) ? 0 : g.boxw == 1 ? 3 : 1, cx, s, z, 0);
            sprite(&crate, 2, cx + (int)(g.boxside * 1.45f * s), foot, s, z, fk, fogc, dq, g.boxside < 0);
            shadow(cx, foot, s, 0.62f, z);
            sprite(&crate, (g.have & (1 << g.boxw)) ? 0 : g.boxw == 1 ? 3 : 1, cx, foot, s, z, fk, fogc, dq, 0);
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
    static Item it[1600];
    int n = 0;
    for (int i = 0; i < ZN; i++) if ((g.zed[i].hp <= 0 || g.zed[i].st != 1) && !in_casket(i)) it[n++] = (Item){g.zed[i].z, 0, 1, i};   /* a buried one shows as its grave only */
    for (int i = 0; i < GVN; i++) {                       /* the graves zombies come out of (and the stone behind each) */
        if (!gv[i].on) continue;
        float z = gv[i].u - g.dist, dx = gv[i].x - camx;
        if (z < (gv[i].box ? 0.5f : 1.0f)) { gv[i].on = 0; continue; }
        if (z > FAR_Z + 3 || fabsf(dx) > 0.85f * z + 2.5f || n >= 1540) continue;
        it[n++] = (Item){gv[i].box ? z : z + 0.05f, dx, 19, i};
        if (!gv[i].box) it[n++] = (Item){z + 0.9f, dx + 0.05f, 6, gv[i].id};
    }
    for (int c = (int)floorf(g.dist / SCELL), c1 = (int)floorf((g.dist + SFAR) / SCELL); c <= c1; c++)      /* 1.32: coffins */
        for (int j = 0; j < SSLOT; j++) {
            float u, x, rad; int fr, mir;
            if (!coffin_slot(c, j, &u, &x, &fr, &mir, &rad)) continue;
            float z = u - g.dist, dx = x - camx;
            if (z < 0.7f || z > SFAR || fabsf(dx) > 0.85f * z + 2.5f || n >= 1540) continue;
            it[n++] = (Item){z, dx, 21, fr | (mir << 8)};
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
        /* 0.39: plants stand just outside both faces of every wall and lean over the path (frames 0-5 lean left, 6-11 right);
           mostly healthy, some yellowed, dead or broken ones */
        static const unsigned char CKIND[10] = {0, 1, 2, 0, 1, 2, 3, 4, 5, 2};
        int first = (int)floorf(g.dist / STEP), near = (int)floorf(camx / LANE);
        for (int s = first; s <= first + (int)(CFAR / STEP) + 1; s++)
            for (int k = near - 2; k <= near + 2; k++)
                for (int side = 0; side < 2; side++) {
                    unsigned h = hashu((unsigned)s * 131 + (unsigned)(k + 64) * 7 + (unsigned)side * 3571);
                    float u = s * STEP + (h >> 8) % 100 * 0.006f, z = u - g.dist;
                    float dx = (k + 0.5f) * LANE + (side ? 1 : -1) * (0.66f + (h >> 16) % 100 * 0.003f) - camx;
                    /* fixed in the world: a stalk never moves aside, it just passes */
                    if (z < 1.1f || z > CFAR || fabsf(dx) > 0.85f * z + 1 || n >= 1256 || plane_gap(k, side ? 3 : 0, u)) continue;
                    it[n++] = (Item){z, dx, 0, (side ? 6 : 0) + CKIND[(h >> 4) % 10]};
                }
    }
    if (grass_ok && pylon_ok) {
        /* 1.20: wild grass. Rows 1.5 m apart, one tussock per 2.1 m slot, thick in some patches and thin in others;
           between them low tufts close to the player */
        for (int c = (int)floorf(g.dist / GRCELL); veg && c <= (int)floorf((g.dist + GRFAR) / GRCELL); c++)
            for (int j = 0; j < 33; j++) {
                unsigned h = hashu((unsigned)c * 6151 + j * 433 + 17);
                if (veg == 1 && (j & 1)) continue;
                float u = (c + (h >> 8) % 100 * 0.01f) * GRCELL, z = u - g.dist;
                float wx = (j - 16) * 2.1f + (h >> 16) % 210 * 0.01f - 1.05f, dx = wx - camx;
                if (z < 1.3f || z > GRFAR || n >= 1300 || fabsf(dx) > 0.85f * z + 1.2f) continue;
                float thick = grass_patch(wx, u);
                if ((h >> 4) % 100 >= (unsigned)(pylonf(u) * (35 + 65 * thick))) continue;
                int fr = 10 + (int)((h >> 20) % 6);
                it[n++] = (Item){z, dx, 14, fr | (int)((h & 1) << 8) | (int)(thick * 3.99f) << 11};
            }
        for (int c = (int)floorf(g.dist / GRCELL); veg > 1 && c <= (int)floorf((g.dist + GRLOW) / GRCELL); c++)
            for (int j = 0; j < 61; j++) {
                unsigned h = hashu((unsigned)c * 3253 + j * 911 + 71);
                float u = (c + (h >> 8) % 100 * 0.01f) * GRCELL, z = u - g.dist;
                float wx = (j - 30) * 1.1f + (h >> 16) % 110 * 0.01f - 0.55f, dx = wx - camx;
                if (z < 1.3f || z > GRLOW || n >= 1300 || fabsf(dx) > 0.85f * z + 1.2f || (h >> 4) % 100 >= (unsigned)(pylonf(u) * 88)) continue;
                it[n++] = (Item){z, dx, 14, (int)((16 + (h >> 20) % 4) | ((h & 1) << 8))};
            }
        for (int c = (int)floorf(g.dist / 4.0f); c <= (int)floorf((g.dist + BFAR) / 4.0f); c++)
            for (int sd = -1; sd <= 1; sd += 2) {
                unsigned h = hashu((unsigned)(c * 2 + (sd > 0)) * 7351 + 3);
                float u = c * 4.0f, z = u - g.dist;
                if (z < 1.2f || pylonf(u) < 0.5f) continue;
                float dx = sd * (XLIM + 2.0f) - camx;                     /* leaning fence posts */
                if ((h >> 8) % 100 < 80 && z < 45 && fabsf(dx) <= 0.85f * z + 1 && n < 1420) it[n++] = (Item){z, dx, 14, 8 + (int)((h >> 3) & 1)};
                dx = sd * (XLIM + 2.8f + (h >> 16) % 90 * 0.1f) - camx;  /* round bales beyond the posts */
                if ((h >> 4) % 100 < 34 && !tractor_near(u, sd) && fabsf(dx) <= 0.85f * z + 2.5f && n < 1440) {
                    if (bales_ok) it[n++] = (Item){z, dx + sd * 0.9f, 15, (int)((h >> 5) & 1) | (int)(((h >> 1) & 1) << 8)};
                    else it[n++] = (Item){z, dx, 14, (int)((6 + ((h >> 5) & 1)) | (((h >> 1) & 1) << 8))};
                }
            }
    }
    for (int c = (int)floorf(g.dist / TRCELL) - 1; tractor_ok && pylon_ok && c <= (int)floorf((g.dist + BFAR) / TRCELL); c++) {
        if (c < 0) continue;
        float u, sd; unsigned h = tractor_spot(c, &u, &sd);         /* parked past the posts */
        float z = u - g.dist;
        float dx = sd * (XLIM + 3.0f + (h >> 16) % 10 * 0.1f) - camx;
        if (z < 1.5f || z > BFAR || pylonf(u) < 0.9f || fabsf(dx) > 0.85f * z + 3 || n >= 1590) continue;
        it[n++] = (Item){z, dx, 16, (int)((h >> 5) & 1) | (sd > 0 ? 0x100 : 0)};
    }
    for (int c = (int)floorf(g.dist / SCCELL); scare_ok && c <= (int)floorf((g.dist + TFAR) / SCCELL); c++) {
        unsigned h = hashu((unsigned)c * 5413 + 29);                /* up on a pole inside one of the four nearest corn walls */
        float u = (c + 0.2f + (h >> 8) % 60 * 0.01f) * SCCELL, z = u - g.dist;
        if (z < 1.2f || z > TFAR || cornf(u) < 0.99f) continue;
        static const float wx[8] = {-17.5f, -12.5f, -7.5f, -2.5f, 2.5f, 7.5f, 12.5f, 17.5f};
        float dx = wx[(h >> 3) & 7] - camx;
        if (fabsf(dx) > 0.85f * z + 2 || n >= 1595) continue;
        it[n++] = (Item){z, dx, 17, (int)((h >> 5) & 1)};
    }
    for (int c = (int)floorf(g.dist / FTCELL); veg && sc_n > 1 && c <= (int)floorf((g.dist + TFAR) / FTCELL); c++) {
        unsigned h = hashu((unsigned)c * 6803 + 911);               /* uprooted trees, well to the side of the path */
        float u = (c + (h >> 8) % 70 * 0.01f) * FTCELL, z = u - g.dist;
        if (z < 1.5f || z > TFAR || (h >> 16) % 100 >= (unsigned)(treef(u) * 90) || n >= 1598) continue;
        float sd = (h >> 3) & 1 ? 1.0f : -1.0f;
        float dx = sd * (XLIM + 1.8f + (h >> 24) % 26 * 0.1f) - camx;
        if (fabsf(dx) > SPAN * z + 9.0f) continue;
        it[n++] = (Item){z, dx, 18, (int)((h >> 1) & 0x7FFFFF) | (sd > 0 ? 0x800000 : 0)};
    }
    if (veg && sc_n > 1) {
        int c0 = (int)floorf(g.dist / TCELL), c1 = (int)floorf((g.dist + TFAR) / TCELL);
        for (int c = c0; c <= c1; c++)
            for (int side = 0; side < 2; side++)
                for (int j = 0; j < 2; j++) {
                    unsigned h = hashu((unsigned)c * 977 + side * 131 + j * 7919 + 12345);
                    float u = (c + (h >> 8) % 100 * 0.01f) * TCELL, z = u - g.dist;
                    if (z < 0.8f || z > TFAR || n >= 1240) continue;
                    float tf = treef(u), gf = gravef(u), rest = 1 - tf - gf - pylonf(u);
                    if (rest < 0) rest = 0;
                    int chance = (int)(tf * 55 + gf * 7 + rest * 3.0f);              /* a few dead trees stand over the corn and the graves too */
                    if ((h >> 16) % 100 >= (unsigned)chance) continue;
                    float dx = (side ? 1 : -1) * (XLIM + 1.4f + (h >> 24) * 0.03f + ((h >> 13) % 6 == 0 ? 1.4f : 0)) - camx;
                    if (fabsf(dx) > SPAN * z + 1.5f) continue;
                    it[n++] = (Item){z, dx, tf < 0.5f ? 5 : 3, (int)(h >> 1)};
                }
        for (int c = (int)floorf(g.dist / PCELL); c <= (int)floorf((g.dist + TFAR) / PCELL); c++) {
            float u, x; unsigned h;
            if (path_tree(c, &u, &x, &h) && u - g.dist > 0.4f && u - g.dist <= TFAR && fabsf(x - camx) <= SPAN * (u - g.dist) + 3.0f && n < 1440)
                it[n++] = (Item){u - g.dist, x - camx, 9, (int)h};
        }
        for (int c = (int)floorf(g.dist / TCELL); c <= (int)floorf((g.dist + TFAR) / TCELL); c++) {
            for (int j = 0; j < 4; j++) {                     /* two more rows of trunks behind the first, each side */
                unsigned h = hashu((unsigned)c * 1531 + j * 389 + 99);
                float u = (c + (h >> 8) % 100 * 0.01f) * TCELL, z = u - g.dist;
                if (z < 3 || z > TFAR || n >= 1440 || (h >> 16) % 100 >= (unsigned)(treef(u) * 60)) continue;
                float dx = (j & 1 ? 1 : -1) * (XLIM + 4.0f + (h >> 24) * 0.035f) - camx;
                if (fabsf(dx) <= SPAN * z + 1.5f) it[n++] = (Item){z, dx, 3, (int)(h >> 1)};
            }
            for (int j = 0; brush_ok && j < 28; j++) {         /* undergrowth: low ferns and shrubs, logs only off the path */
                unsigned h = hashu((unsigned)c * 3571 + j * 977 + 7);
                float u = (c + (h >> 8) % 100 * 0.01f) * TCELL, z = u - g.dist;
                if (z < 1.0f || z > 30 || n >= 1470 || (h >> 16) % 100 >= (unsigned)(treef(u) * 75)) continue;
                float wx = ((h >> 4) % 7001) * 0.01f - 35.0f;
                int fr = (h >> 20) % 10;
                if (fabsf(wx) > XLIM + 1.2f && (h >> 27) % 4 == 0) fr = 10 + (h >> 29) % 2;
                if (fabsf(wx - camx) <= 0.85f * z + 1.2f) it[n++] = (Item){z, wx - camx, 10, fr | (int)((h >> 2) & 0x100)};
            }
        }
        if (fence_ok) {                                       /* one long unbroken fence, 3 m before the forest and FENCE_EXIT m before its end */
            float fu;
            if (next_fence(g.dist + 0.6f, &fu)) {
                float z = fu - g.dist;
                if (z < FFAR)
                    for (int i = -32; i <= 32; i++) {
                        unsigned h = hashu((unsigned)((int)fu * 53 + i + 900));
                        float dx = i * 1.6f - camx;
                        if (fabsf(dx) > SPAN * z + 1.5f || n >= 1460) continue;
                        it[n++] = (Item){z, dx, 4, (int)(h >> 8)};
                    }
            }
        }
        if (gate_ok) {                                        /* the cemetery entrance: iron railing, two stone pillars, 3 m before the graveyard */
            float gu;
            int have = next_gate(g.dist + 0.6f, &gu);
            if (have) {
                float z = gu - g.dist;
                int k = (int)(gu / BLOCK);
                if (z < FFAR) {
                    for (int i = -26; i <= 26; i++) {
                        unsigned h = hashu((unsigned)(k * 59 + i + 700));
                        float dx = i * 1.6f - camx;
                        if ((i >= -1 && i <= 1) || h % 100 < 8 || fabsf(dx) > SPAN * z + 1.5f || n >= 1460) continue;
                        it[n++] = (Item){z, dx, 8, (int)(h >> 8) % 10};
                    }
                    for (int sd = -1; sd <= 1; sd += 2) {
                        float dx = sd * 2.4f - camx;
                        if (fabsf(dx) <= SPAN * z + 1.5f && n < 1464) it[n++] = (Item){z, dx, 8, sd < 0 ? 10 : 11};
                    }
                }
            }
        }
        if (stones_ok) {                                      /* gravestones, scattered at random, not in strict rows */
            int s0 = (int)floorf(g.dist / SCELL), s1 = (int)floorf((g.dist + SFAR) / SCELL);
            for (int c = s0; c <= s1; c++) {
                for (int j = 0; j < SSLOT; j++) {
                    float u, wx; unsigned h;
                    if (!stone_slot(c, j, &u, &wx, &h)) continue;
                    float z = u - g.dist;
                    if (z < 0.7f || z > SFAR || n >= 1440) continue;        /* 0.61: drawn down to 0.7 m (was 1.2), so a stone it hits does not vanish first */
                    float dx = wx - camx;
                    if (fabsf(dx) > 0.85f * z + 1.5f) continue;
                    it[n++] = (Item){z, dx, 6, (int)(h >> 12)};
                    if (grass_ok && z < 18 && n < 1470)                        /* 0.37: dead grass grown up round the foot */
                        it[n++] = (Item){z - 0.15f, dx + ((int)((h >> 5) % 7) - 3) * 0.08f, 14, (int)((h >> 9) % 6 | ((h & 1) << 8) | 512)};
                }
            }
            for (int c = (int)floorf(g.dist / HCELL); c <= (int)floorf((g.dist + TFAR) / HCELL); c++) {
                float u, x; unsigned h;
                if (hang_tree(c, &u, &x, &h) && u - g.dist > 0.5f && u - g.dist <= TFAR && n < 1440)
                    it[n++] = (Item){u - g.dist, x - camx, 23, c};
            }
            int q0 = (int)floorf(g.dist / GCELL), q1 = (int)floorf((g.dist + TFAR) / GCELL);
            for (int c = q0; c <= q1; c++) {                  /* now and then a huge bare tree beside the path: the landmark of the scene */
                unsigned h = hashu((unsigned)c * 4099 + 31337);
                float u = (c + ((h >> 16) % 100) * 0.01f) * GCELL, z = u - g.dist;
                if ((h >> 8) % 100 >= (unsigned)(gravef(u) * 85) || z < 1.5f || z > TFAR || n >= 1440) continue;
                float dx = ((h >> 3) & 1 ? 1 : -1) * (XLIM + 1.5f + ((h >> 24) % 40) * 0.1f) - camx;
                if (fabsf(dx) > SPAN * z + 6.0f) continue;
                it[n++] = (Item){z, dx, 7, (int)(h >> 1)};
            }
            if (crypt_ok) {                                   /* now and then a tomb house well off the path */
                int k0 = (int)floorf(g.dist / CRCELL), k1 = (int)floorf((g.dist + CRFAR) / CRCELL);
                for (int c = k0; c <= k1; c++) {
                    unsigned h = hashu((unsigned)c * 7717 + 99);
                    float u = (c + ((h >> 16) % 100) * 0.01f) * CRCELL, z = u - g.dist;
                    if ((h >> 8) % 100 >= (unsigned)(gravef(u) * 62) || z < 4 || z > CRFAR || n >= 1520) continue;
                    float dx = ((h >> 3) & 1 ? 1 : -1) * (XLIM - 0.2f + ((h >> 24) % 20) * 0.1f) - camx;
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
                    if (fr < 0 || z < 2.0f || z > SFAR || n >= 1520) continue;
                    float dx = ((h >> 3) & 1 ? 1 : -1) * (3.4f + ((h >> 16) % 100) * 0.269f) - camx;
                    if (fabsf(dx) > 0.85f * z + 2.0f) continue;
                    it[n++] = (Item){z, dx, 13, fr | (((h >> 25) & 1) << 8)};
                }
                int r0 = (int)floorf(g.dist / RLCELL), r1 = (int)floorf((g.dist + RLFAR) / RLCELL);
                for (int c = r0; c <= r1; c++)                /* a broken iron railing along both sides of the cemetery */
                    for (int sd = -1; sd <= 1; sd += 2) {
                        unsigned h = hashu((unsigned)(c * 2 + (sd > 0)) * 9161 + 55);
                        float u = (c + 0.5f) * RLCELL, z = u - g.dist;
                        if ((h >> 8) % 100 >= (unsigned)(gravef(u) * 70) || z < 6 || z > RLFAR || n >= 1540) continue;
                        float dx = sd * (XLIM + 7.0f) - camx;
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
        else if (it[i].kind == 3 || it[i].kind == 5) { force_dead = it[i].kind == 5; tr_half = it[i].kind == 3; trunk(it[i].z, it[i].x, (unsigned)it[i].id); force_dead = tr_half = 0; }
        else if (it[i].kind == 9) { force_slim = tr_half = 1; trunk(it[i].z, it[i].x, (unsigned)it[i].id); force_slim = tr_half = 0; }
        else if (it[i].kind == 10) {
            float z = it[i].z, s = F / z;
            int fr = it[i].id & 255, foot = HOR + (int)(eyeh * s);
            sprite(&brush, fr, W / 2 + (int)(it[i].x * s), foot, s * (fr < 10 ? 1.0f : 1.4f), z, 256, fog_at(W / 2 + (int)(it[i].x * s)), zq(z), it[i].id >> 8);
        }
        else if (it[i].kind == 14) {
            float z = it[i].z, full = F / z, s = full * (it[i].id & 512 ? 0.5f : 1.0f);   /* 512: short tuft by a grave */
            int fr = it[i].id & 255, cx = W / 2 + (int)(it[i].x * full);
            if (fr >= 10) {                                   /* 1.20: open field wild grass */
                float u = z + g.dist, wx = it[i].x + camx;
                float gust = sinf(g.time * 1.7f - wx * 0.35f - u * 0.22f) + 0.4f * sinf(g.time * 3.9f + wx * 1.3f + u * 0.7f);
                if (fr >= 16) spr_tall = ramp(GRLOW - z, 0, 3);
                else spr_tall = ramp(GRFAR - z, 0, GRFADE) * (0.85f + 0.10f * ((it[i].id >> 11) & 3));
                spr_sway = (int)lrintf(gust * GRWIND * full * (fr >= 16 ? 0.4f : 1.0f));
                spr_half = z > GRHALF;
            }
            sprite(&grass, fr, cx, HOR + (int)(eyeh * full), s, z, fr >= 6 && fr < 10 ? 120 : 256, fog_at(cx), zq(z), (it[i].id >> 8) & 1);
            spr_tall = 1.0f; spr_sway = 0; spr_half = 0;
        }
        else if (it[i].kind >= 15 && it[i].kind <= 17) {
            float z = it[i].z, s = F / z;
            int cx = W / 2 + (int)(it[i].x * s), k = it[i].kind;
            const Sprite *sp = k == 15 ? &bales : k == 16 ? &tractor : &scare;
            cast_sprite(sp, (it[i].id & 255) % sp->n, cx, s * (k == 16 ? 1.15f : 1.0f), z, it[i].id >> 8);
            sprite(sp, (it[i].id & 255) % sp->n, cx, HOR + (int)(eyeh * s), s * (k == 16 ? 1.15f : 1.0f), z, k == 17 ? 110 : k == 16 ? 90 : 130, fog_at(cx), zq(z), it[i].id >> 8);
        }
        else if (it[i].kind == 19 && !gv[it[i].id].box) grave_site(it[i].id, it[i].z, it[i].x);
        else if (it[i].kind == 19) {                       /* 1.32: the casket, and whoever is lying in it or climbing out */
            float z = it[i].z, s = F / z;
            int cx = W / 2 + (int)(it[i].x * s), foot = HOR + (int)(eyeh * s), c = it[i].id;
            shadow(cx, foot, s, 0.95f, z);
            draw_cut(&ccut[gv[c].var], cx, foot, s, z, gv[c].mir, 256, fog_at(cx));
            if (g.zed[gv[c].zi].gn == c && in_casket(gv[c].zi)) riser(&g.zed[gv[c].zi], cx, foot, z);
            else if (gv[c].dead) {                          /* shot: it lies back down */
                if (gv[c].gib) { hole_on = 1; const Cut *l = &rcut[gv[c].type][RG_N + gv[c].var * RC_N]; hole_x = gv[c].mir ? l->s.w[0] - l->headx : l->headx; hole_y = rcut[gv[c].type][RG_N + gv[c].var * RC_N].heady; hole_rx = 10; hole_ry = 12; }
                draw_cut(&rcut[gv[c].type][RG_N + gv[c].var * RC_N], cx, foot, s, z, gv[c].mir, 256, fog_at(cx));
                hole_on = 0;
            }
        }
        else if (it[i].kind == 21) {
            float z = it[i].z, s = F / z;
            int cx = W / 2 + (int)(it[i].x * s), foot = HOR + (int)(eyeh * s), fr = it[i].id & 255;
            shadow(cx, foot, s, 0.8f, z);
            draw_cut(&ccut[fr], cx, foot, s, z, it[i].id >> 8, 256, fog_at(cx));
        }
        else if (it[i].kind == 18) { tr_half = 1; fallen_tree(it[i].z, it[i].x, (unsigned)it[i].id, it[i].id & 0x800000 ? 1.0f : -1.0f); tr_half = 0; }
        else if (it[i].kind == 23) hang_draw(it[i].id, it[i].z, it[i].x, camx);
        else if (it[i].kind == 7) { force_dead = force_giant = 1; trunk(it[i].z, it[i].x, (unsigned)it[i].id); force_dead = force_giant = 0; }
        else if (it[i].kind == 6) {
            float z = it[i].z, s = F / z;
            int foot = HOR + (int)(eyeh * s);
            unsigned hh = (unsigned)it[i].id * 2654435761u;
            int fr = stone_frame(hh >> 8);
            int sink = (int)(((hh >> 11) % 5) * 0.04f * s);                 /* 0.37: up to 22 cm sunk into the soil */
            sclip = foot + 1;
            cast_sprite(&stones, fr, W / 2 + (int)(it[i].x * s), s * stone_scale(fr, hh >> 4), z, (hh >> 3) & 1);
            sprite(&stones, fr, W / 2 + (int)(it[i].x * s), foot + sink, s * stone_scale(fr, hh >> 4), z, 256, fog_at(W / 2 + (int)(it[i].x * s)), zq(z), (hh >> 3) & 1);
            sclip = 100000;
        }
        else if (it[i].kind == 12) {
            float z = it[i].z, s = F / z;
            int cx = W / 2 + (int)(it[i].x * s);
            cast_sprite(&tombh, it[i].id % tombh.n, cx, s * 1.2f, z, (it[i].id >> 6) & 1);
            sprite(&tombh, it[i].id % tombh.n, cx, HOR + (int)(eyeh * s), s * 1.2f, z, 100, fog_at(cx), zq(z), (it[i].id >> 6) & 1);   /* a landmark: fogged less than stones */
        }
        else if (it[i].kind == 13) {
            float z = it[i].z, s = F / z;
            int fr = it[i].id & 255, cx = W / 2 + (int)(it[i].x * s), foot = HOR + (int)(eyeh * s);
            if (fr >= 3) cast_sprite(&props, fr, cx, s * (fr >= 4 ? 1.5f : 1.0f), z, it[i].id >> 8);
            sprite(&props, fr, cx, foot, s * (fr >= 4 ? 1.5f : 1.0f), z, fr == 3 ? 120 : 256, fog_at(cx), zq(z), it[i].id >> 8);
            if (fr == 3) lantern_glow(cx, foot, s, z, it[i].id);
        }
        else if (it[i].kind == 8) {
            float z = it[i].z, s = F / z;
            cast_sprite(&gate, it[i].id, W / 2 + (int)(it[i].x * s), s, z, 0);
            sprite(&gate, it[i].id, W / 2 + (int)(it[i].x * s), HOR + (int)(eyeh * s), s, z, 256, fog_at(W / 2 + (int)(it[i].x * s)), zq(z), 0);
        }
        else if (it[i].kind == 4) {
            float z = it[i].z, s = F / z;
            cast_sprite(&fence, it[i].id % 12, W / 2 + (int)(it[i].x * s), s, z, 0);
            sprite(&fence, it[i].id % 12, W / 2 + (int)(it[i].x * s), HOR + (int)(eyeh * s), s, z, 256, fog_at(W / 2 + (int)(it[i].x * s)), zq(z), 0);
        } else {
            float z = it[i].z, s = F / z;
            float sway = sinf(g.time * 2.3f + it[i].id % 63 * 0.1f) * 0.02f;
            spr_half = 1;
            sprite(&corn, it[i].id % 12, W / 2 + (int)((it[i].x + sway) * s), HOR + (int)(eyeh * s), s * TALL,
                   z, 256, fog_at(W / 2 + (int)(it[i].x * s)), zq(z), 0);
            spr_half = 0;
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
    {'V',"002840"}, {'F',"40000008 0434"}, {'L',"000848"}, {'W',"0018233840"}, {'H',"0008 4048 0434"}, {'K',"0008 400448"}, {'X',"0048 4008"}, {'+',"2226 1434"}, {'<',"300438"}, {'>',"003408"}, {'C',"4130100107183847"}, {'m',"0308 04132428 24334448"}, {',',"1709"},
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
    if (x < 0 || y < 0 || x >= buf->w || y >= buf->h || !a) return;
    Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? buf->h - 1 - y : y) * buf->pitch) + (flip ? buf->w - 1 - x : x);
    int pr = (*p >> 16) & 255, pg = (*p >> 8) & 255, pb = *p & 255;
    *p = rgb(pr + (r - pr) * a / 255, pg + (gr - pg) * a / 255, pb + (b - pb) * a / 255);
}

/* Draws the string with its top left at x, y and returns its width; lum < 0 only measures. */
static int label_rgb(const char *t, int x, int y, int f, int lum, int cr, int cg, int cb) {
    int x0 = x;
    for (; *t; t++) {
        if (*t == ' ') { x += FONT[f].h * 2 / 5; continue; }
        for (int n = 0; n < NGL; n++) {
            if (GLYPH[n].c != *t) continue;
            for (int j = 0; lum >= 0 && j < gm[f][n].h; j++)
                for (int i = 0; i < gm[f][n].w; i++) {
                    int a = gm[f][n].a[j * gm[f][n].w + i];
                    blend(x + i - GPAD + 1, y + j - GPAD + 1, 0, 0, 0, a * 150 / 255);   /* drop shadow */
                    blend(x + i - GPAD, y + j - GPAD, cr, cg, cb, a);
                }
            x += gm[f][n].adv;
            break;
        }
    }
    return x - x0;
}
static int label(const char *t, int x, int y, int f, int lum) { return label_rgb(t, x, y, f, lum, lum, lum, lum); }
static void label_mid(const char *t, int y, int f, int lum) { label(t, (SW - label(t, 0, 0, f, -1)) / 2, y, f, lum); }

static void commas(char *s, int v) {
    if (v >= 1000) sprintf(s, "%d,%03d", v / 1000, v % 1000);
    else sprintf(s, "%d", v);
}

/* Distance with a raised last digit and BEST under it (top left), total rounds with a bullet icon (top centre). */
/* ---- 0.71: Hardcore mode. The night is nearly black and a flashlight in the left hand lights what is ahead. ---- */
#define FLASH_T 0.06f            /* same as at the muzzle flash below */
#define TORCH_DARK 9             /* light left on unlit ground and objects, x/256 */
#define SKY_TOP 68               /* 0.73: brightness of the upper sky, x/256 */
#define SKY_LOW 16               /* and of the background at the horizon */
#define MOON_LIGHT 176           /* the moon disc */
#define LIT_FULL 4.0f            /* 0.73: metres; full light up to here */
#define LIT_END 12.0f            /* nothing is lit beyond here */
#define TORCH_PEAK 250           /* brightness in the middle of the beam, x/256 (over 256 lifts the night grade) */
#define TM 60                    /* margin of the beam table, so the beam can move */
static unsigned short tlm[H + 2 * TM][W + 2 * TM];
static unsigned short tfall[256];          /* 0.73: light by distance, index metres * 8 */
static unsigned char tsky[HOR + 1][W];     /* 0.73: brightness of sky and far background, with the moon and its halo */
/* 0.72: the light comes from the flashlight. Its lens is at (TLX,TLY,TLZ) metres from the eye (x right, y down, z ahead)
   and it points at (0, 0.7, 9). Each pixel is lit by the angle between the beam axis and the line from the lens to what the
   pixel shows: the ground at its true distance, everything else taken as TDEPTH away. */
#define TLX -0.235f
#define TLY 0.264f
#define TLZ 0.54f
#define TDEPTH 11.0f
static unsigned char thz[H + 2 * TM][W + 2 * TM];        /* the lit air between the lens and the spot */
static void build_torch(void) {
    float ax = -TLX, ay = 0.7f - TLY, az = 9 - TLZ, al = sqrtf(ax * ax + ay * ay + az * az);
    float lx = W / 2 + VF * TLX / TLZ, ly = HOR + VF * TLY / TLZ;                     /* lens on screen */
    float ex = W / 2 - lx, ey = HOR + F * 0.7f / 9 - ly, el = hypotf(ex, ey);       /* to the centre of the spot */
    for (int y = 0; y < H + 2 * TM; y++)
        for (int x = 0; x < W + 2 * TM; x++) {
            float sx = x - TM, sy = y - TM, dx = (sx - W / 2) / F, dy = (sy - HOR) / F;
            float z = TDEPTH;                                       /* 0.73: angle only; distance is applied per pixel */
            float px = dx * z - TLX, py = dy * z - TLY, pz = z - TLZ, pl = sqrtf(px * px + py * py + pz * pz);
            float co = (px * ax + py * ay + pz * az) / (pl * al), an = acosf(co > 1 ? 1 : co) * 57.3f;
            float core = 1 - ramp(an, 8, 25); core = core * core * (3 - 2 * core);
            float k = core + 0.20f * (1 - ramp(an, 20, 46));                       /* hot spot, then a faint wide spill */
            tlm[y][x] = (unsigned short)(256 * (k > 1.35f ? 1.35f : k));
            float t = ((sx - lx) * ex + (sy - ly) * ey) / (el * el), h = 0;
            if (t > 0 && t < 1.25f) {                                              /* the visible shaft, widening from the lens */
                float q = fabsf((sx - lx) * ey - (sy - ly) * ex) / el / (13 + 135 * t);
                if (q < 1) h = (1 - q * q) * (1 - q * q) * 8 * 16 * (1 - t / 1.25f)   /* 1.43: in 1/16 levels */ * ramp(t, 0, 0.06f);
            }
            thz[y][x] = (unsigned char)(h > 240 ? 240 : h);
        }
    for (int i = 0; i < 256; i++) {
        float z = i / 8.0f, f = 1 - ramp(z, LIT_FULL, LIT_END);
        f = f * f * (3 - 2 * f) * (1 + 0.4f * (1 - ramp(z, 2.0f, LIT_FULL)));     /* nearer takes more */
        tfall[i] = i == 255 ? 0 : (unsigned short)(256 * f);
    }
    for (int y = 0; y <= HOR; y++)
        for (int x = 0; x < W; x++) {
            float base = SKY_TOP - (SKY_TOP - SKY_LOW) * ramp((float)y, HOR - 110, HOR - 6);
            float d = hypotf((float)(x - MCX), (float)(y - MCY));
            float halo = 1 - ramp(d, MR, MR + 60);
            float v = base + (100 - base) * halo * halo;
            float disc = 1 - ramp(d, MR, MR + 3);
            tsky[y][x] = (unsigned char)(v + (MOON_LIGHT - v) * disc);
        }
}
static int tdx, tdy;             /* how far the hand has moved: the beam and the flashlight move together */
/* The second half of the flashlight pass, for one row: the green flare's own light, then pixel * m + h.
   mb: light /256, hz: the added glare in 1/16 levels. 0.84: eight pixels at a time with NEON.
   1.43: summed in 1/256 levels and dithered (row y), so dim light does not fall into bands. */
static void torch_apply(Uint32 *p, const uint16_t *mb, const uint16_t *hz, int y) {
    int x = 0;
    uint16_t dv[8];
    for (int i = 0; i < 8; i++) dv[i] = BAYER[y & 7][i] * 16 + 8;
#ifdef __ARM_NEON
    uint16x8_t dn = vld1q_u16(dv);
    for (; x + 8 <= W; x += 8) {
        uint8x8x4_t px = vld4_u8((const uint8_t *)(p + x));              /* bytes in memory: b, g, r, unused */
        uint16x8_t b = vmovl_u8(px.val[0]), g8 = vmovl_u8(px.val[1]), r = vmovl_u8(px.val[2]);
        uint16x8_t m = vld1q_u16(mb + x), h = vld1q_u16(hz + x);
        uint16x8_t g1 = vandq_u16(vandq_u16(vcgtq_u16(g8, vdupq_n_u16(62)), vcgtq_u16(g8, vaddq_u16(r, vdupq_n_u16(18)))),
                                  vcgtq_u16(g8, vaddq_u16(b, vdupq_n_u16(8))));
        uint16x8_t g2 = vandq_u16(vcgtq_u16(g8, vdupq_n_u16(90)), vcgtq_u16(g8, vaddq_u16(r, vdupq_n_u16(45))));
        m = vbslq_u16(g1, vmaxq_u16(m, vdupq_n_u16(200)), m);
        m = vbslq_u16(g2, vmaxq_u16(m, vdupq_n_u16(240)), m);
        uint16x8_t hr = vmulq_n_u16(h, 16), hg = vmulq_n_u16(h, 15), hb = vmulq_n_u16(h, 13);
#define SUM(c, add, half) vshrn_n_u32(vaddw_u16(vaddw_u16(vmull_u16(vget_##half##_u16(c), vget_##half##_u16(m)), vget_##half##_u16(add)), vget_##half##_u16(dn)), 8)
#define LIT(c, add) vqmovn_u16(vqsubq_u16(vcombine_u16(SUM(c, add, low), SUM(c, add, high)), vdupq_n_u16(2)))
        px.val[0] = LIT(b, hb); px.val[1] = LIT(g8, hg); px.val[2] = LIT(r, hr); px.val[3] = vdup_n_u8(0);
#undef LIT
#undef SUM
        vst4_u8((uint8_t *)(p + x), px);
    }
#endif
    for (; x < W; x++) {
        Uint32 c = p[x];
        int r = c >> 16 & 255, gn = c >> 8 & 255, b = c & 255, m = mb[x], h = hz[x];
        if (gn > 62 && gn > r + 18 && gn > b + 8 && m < 200) m = 200;          /* the green flare and its smoke make their own light */
        if (gn > 90 && gn > r + 45 && m < 240) m = 240;
        int d = dv[x & 7];
        r = ((r * m + h * 16 + d) >> 8) - 2; gn = ((gn * m + h * 15 + d) >> 8) - 2; b = ((b * m + h * 13 + d) >> 8) - 2;
        r = r < 0 ? 0 : r; gn = gn < 0 ? 0 : gn; b = b < 0 ? 0 : b;
        p[x] = (Uint32)((r > 255 ? 255 : r) << 16 | (gn > 255 ? 255 : gn) << 8 | (b > 255 ? 255 : b));
    }
}
static unsigned short tfdim[256];
typedef struct { int bolt, amb, shot_lit; const unsigned short *fall; } TorchArg;
static void torch_rows(int y0, int y1, const void *arg) {
    const TorchArg *ta = arg;
    int bolt = ta->bolt, amb = ta->amb, shot_lit = ta->shot_lit;
    uint16_t mb[W], hh[W];
    for (int y = y0; y < y1; y++) {
        int ly = flip ? H - 1 - y : y;
        const unsigned short *lm = tlm[ly + TM - tdy];
        const unsigned char *hz = thz[ly + TM - tdy], *dz = lz[ly];
        int ground = 255;                                    /* distance of the ground on this row, metres * 8 */
        int gfall = ta->fall[255];
        if (ly > HOR) {
            float z = eyeh * F / (ly - HOR) * 8;
            if (z < 254) {                                   /* 1.43: between the table's steps, or the ground shows rings */
                ground = (int)z;
                gfall = ta->fall[ground] + (int)((ta->fall[ground + 1] - ta->fall[ground]) * (z - ground));
            }
        }
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + y * buf->pitch);
        for (int x = 0; x < W; x++) {
#ifdef __ARM_NEON
            /* 0.85: eight pixels with no object among them (open ground, sky): the same sums, all at once */
            while (x + 8 <= W) {
                int l0 = flip ? W - 8 - x : x, s0 = l0 + TM - tdx;
                uint64_t none; memcpy(&none, dz + l0, 8);
                if (none != ~0ULL) break;
                uint16x8_t m8;
                if (ground == 255 && ly <= HOR) {
                    uint8x8_t t = vld1_u8(tsky[ly] + l0);
                    if (flip) t = vrev64_u8(t);
                    m8 = vaddq_u16(vmovl_u8(t), vdupq_n_u16((uint16_t)bolt));
                } else {
                    int f = gfall;
                    uint16x8_t a = vld1q_u16(lm + s0);
                    if (flip) { a = vrev64q_u16(a); a = vextq_u16(a, a, 4); }
                    uint16x4_t fv = vdup_n_u16((uint16_t)f);
                    uint16x8_t k = vcombine_u16(vshrn_n_u32(vmull_u16(vget_low_u16(a), fv), 8), vshrn_n_u32(vmull_u16(vget_high_u16(a), fv), 8));
                    if (shot_lit) k = vmaxq_u16(k, vdupq_n_u16((uint16_t)(f * 150 >> 8)));
                    k = vminq_u16(k, vdupq_n_u16(300));
                    uint16x4_t span = vdup_n_u16((uint16_t)(TORCH_PEAK - amb));
                    m8 = vcombine_u16(vshrn_n_u32(vmull_u16(vget_low_u16(k), span), 8), vshrn_n_u32(vmull_u16(vget_high_u16(k), span), 8));
                    m8 = vaddq_u16(m8, vdupq_n_u16((uint16_t)amb));
                }
                uint8x8_t h8 = vld1_u8(hz + s0);
                if (flip) h8 = vrev64_u8(h8);
                vst1q_u16(mb + x, m8); vst1q_u16(hh + x, vmovl_u8(h8));
                x += 8;
            }
            if (x >= W) break;
#endif
            int lx = flip ? W - 1 - x : x, sx = lx + TM - tdx;
            int d = dz[lx], h = hz[sx], m;
            int open = d == 255;
            if (open) d = ground;
            if (d == 255 && ly <= HOR) m = tsky[ly][lx] + bolt;                 /* sky and far background */
            else {
                int f = open ? gfall : ta->fall[d], k = lm[sx] * f >> 8;
                if (shot_lit && k < (f * 150 >> 8)) k = f * 150 >> 8;
                if (k > 300) k = 300;
                m = amb + (k * (TORCH_PEAK - amb) >> 8);
            }
            mb[x] = (uint16_t)m; hh[x] = (uint16_t)h;
        }
        if (torch_pow < 256) for (int x = 0; x < W; x++) hh[x] = (uint16_t)(hh[x] * torch_pow >> 8);
        torch_apply(p, mb, hh, y);
    }
}
static void torch(void) {
    tdx = (int)(torch_lean * 30 + sinf(g.dist / STRIDE * 3.14159265f + 3.14f) * 5 + stg_lean(g.stg - 0.05f) * g.stg_dir * 40);
    tdy = (int)(-gait(g.dist - 0.25f) * 6 + hop_h() * 60 + stg_dip(g.stg) * 30) + (g.reload > 0 || g.chk > 0 ? 24 : 0);
    tdx += torch_shx; tdy += torch_shy;
    tdx = tdx < -TM ? -TM : tdx > TM ? TM : tdx;
    tdy = tdy < -TM ? -TM : tdy > TM ? TM : tdy;
    TorchArg a;
    a.bolt = (int)(lg_lvl * 150); a.amb = TORCH_DARK + a.bolt;
    a.shot_lit = g.gun && g.since < FLASH_T;                 /* the muzzle flash lights what is near, not the sky */
    a.fall = tfall;
    if (torch_pow < 256) { for (int i = 0; i < 256; i++) tfdim[i] = (unsigned short)(tfall[i] * torch_pow >> 8); a.fall = tfdim; }
    par_rows(torch_rows, 0, H, &a);
}

/* The flashlight: a 3D body seen from behind, pointing into the scene (no hand, like the pistol). Traced once at start. */
static unsigned char *torch_px;  /* 0.79: rendered by tools/torch_gen.py (assets/torch.rgba) */
static short torch_box[4];       /* x, y, width, height on screen */
static void build_torch_body(void) {
    FILE *f = asset_open("assets/torch.rgba");
    char m[4];
    if (!f) return;
    if (fread(m, 1, 4, f) == 4 && !memcmp(m, "TQ01", 4) && fread(torch_box, 2, 4, f) == 4 && torch_box[2] > 0 && torch_box[3] > 0) {
        size_t n = (size_t)torch_box[2] * torch_box[3] * 4;
        torch_px = malloc(n);
        if (torch_px && fread(torch_px, 1, n, f) != n) { free(torch_px); torch_px = NULL; }
    }
    fclose(f);
}
static void torch_body(void) {
    if (!torch_px) return;
    int bw = torch_box[2], k = 90 + (torch_pow * 166 >> 8);
    int left = torch_box[0] + tdx, top = torch_box[1] + tdy + torch_low;
    int x0 = left < 0 ? -left : 0, x1 = SW - left < bw ? SW - left : bw;            /* 1.05: clipped once, not per pixel */
    int y0 = top < 0 ? -top : 0, y1 = SH - top < torch_box[3] ? SH - top : torch_box[3];
    int step = flip ? -1 : 1;
    for (int y = y0; y < y1; y++) {
        const unsigned char *c = torch_px + (size_t)(y * bw + x0) * 4;
        int py = top + y, px = left + x0;
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? SH - 1 - py : py) * buf->pitch) + (flip ? SW - 1 - px : px);
        for (int x = x0; x < x1; x++, c += 4, p += step) {
            int a = c[3];
            if (!a) continue;
            int pr = (*p >> 16) & 255, pg = (*p >> 8) & 255, pb = *p & 255;
            *p = rgb(pr + ((c[0] * k >> 8) - pr) * a / 255, pg + ((c[1] * k >> 8) - pg) * a / 255, pb + ((c[2] * k >> 8) - pb) * a / 255);
        }
    }
}

#define AMMO_LOW 2               /* 0.94: the counter flashes at this many rounds or fewer */
static void hud(void) {
    char s[32], last[2];
    commas(s, (int)(g.dist - g.run0));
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
        static const char *const MSG[8] = { "PISTOL", "+8 ROUNDS", "LUPARA", "+4 ROUNDS  +4 SHELLS", "+8 SHELLS", "SKORPION", "+AMMO", "+20 ROUNDS" };
        label_mid(MSG[g.msgk], 74, F_SMALL, lum);
    }
    if (!g.gun) return;
    snprintf(s, sizeof s, "%d", g.mag + g.spare);
    int w = 34 + label(s, 0, 0, F_MID, -1), bx = (SW - w) / 2;
    float warn = g.mag + g.spare <= AMMO_LOW ? 0.5f - 0.5f * cosf(g.time * 6.2832f) : 0;   /* 0.94: the last rounds: white to red and back, once a second */
    int ar = 230, ag = 230 - (int)(190 * warn), ab = ag;
    if (g.wpn == 1)                                                   /* 0.91: two shells */
        for (int b = 0; b < 2; b++)
            for (int j = 0; j < 26; j++)
                for (int i = -5; i <= 5; i++) {
                    if (j == 17) continue;                             /* the gap between hull and base */
                    if (abs(i) > (j >= 24 ? 5 : 4) || (j < 1 && abs(i) > 3)) continue;
                    blend(bx + 7 + b * 13 + i, 20 + j, ar, ag, ab, 255);
                }
    for (int b = 0; b < (g.wpn == 1 ? 0 : 3); b++)                    /* three cartridges: round nose, case, rim */
        for (int j = 0; j < 26; j++) {
            float half = j < 8 ? 3.5f * sqrtf(1 - (8 - j) * (8 - j) / 72.0f) : 3.5f;
            if (j == 22) continue;
            for (int i = -4; i <= 4; i++) {
                float c = half + 0.5f - fabsf((float)i);
                int a = c <= 0 ? 0 : c >= 1 ? 255 : (int)(c * 255);
                blend(bx + 4 + b * 9 + i, 20 + j, ar, ag, ab, a);
            }
        }
    label_rgb(s, bx + 34, 21, F_MID, 230, ar, ag, ab);
    if (next_gun() != g.wpn && g.hint > 0) {                                           /* 0.91: the holstered gun, small, with the switch button */
        snprintf(s, sizeof s, "Y  %s +%d", next_gun() == 0 ? "PISTOL" : next_gun() == 1 ? "LUPARA" : "SKORPION", g.smag[next_gun()] + g.sspare[next_gun()]);
        label_mid(s, 50, F_SMALL, g.hint > 0.5f ? 160 : (int)(320 * g.hint));
    }
}

#define PIN_Y 138      /* screen row of the face's eye line at rest; lower number = face higher */
#define BITE_T0 0.75f  /* the first rear-back starts here (s); the face has landed by 0.5 s */
#define BITE_P 0.85f   /* seconds per bite */
#define BITE_AT 0.62f  /* the jaws close this far into a bite (0..1) */
#define OVER_TEXT_T 2.5f   /* GAME OVER and PRESS A appear (the first two bites have happened) */
static float smooth01(float x) { x = x < 0 ? 0 : x > 1 ? 1 : x; return x * x * (3 - 2 * x); }
#define LIE_T 0.38f    /* 0.46: seconds the view takes to tip back while the player goes down onto his back */
#define LIE_DY 178     /* 0.46: how far the picture ends up shifted down: the horizon sits at HOR + LIE_DY, the rest above is sky */
#define LIE_EYE 0.30f  /* 0.46: eye height lying in the grass (m); everything is drawn from here during the death */
static float lie_k(float t) { return smooth01(t / LIE_T); }
typedef struct { float lift, jaw, roll, dx, since, strike; int n; } Bite;   /* lift: 1 rearing, <0 diving; jaw: 0 shut .. 1 wide; since: s since the last bite landed (9 = none); n: bites landed */
static Bite bite_at(float t) {
    Bite b = {0, 0, 0, 0, 9, 0, 0};
    float u = t - BITE_T0;
    if (u < 0) return b;
    float k = u / BITE_P; int n = (int)k; float p = k - n;
    if (p < 0.5f) { float e = smooth01(p / 0.5f); b.lift = e; b.jaw = e; b.roll = -0.05f * e; }                    /* rears back, jaws opening */
    else if (p < BITE_AT) { float s = (p - 0.5f) / (BITE_AT - 0.5f), e = s * s; b.lift = 1 - 1.4f * e; b.jaw = 1 - e; b.roll = -0.05f * (1 - e); b.strike = s; }   /* dives, jaws shut */
    else { float ts = (p - BITE_AT) / (1 - BITE_AT), dm = (1 - ts) * (1 - ts);                                       /* tears at it: shakes its head, chews */
           b.lift = -0.4f * dm; b.jaw = 0.16f * (0.5f + 0.5f * sinf(ts * 38)) * (1 - ts);
           b.roll = 0.15f * sinf(ts * 21) * dm; b.dx = 17 * sinf(ts * 17 + 1) * dm; }
    b.n = n + (p >= BITE_AT ? 1 : 0);
    float last = BITE_T0 + (p >= BITE_AT ? n + BITE_AT : n - 1 + BITE_AT) * BITE_P;
    b.since = n == 0 && p < BITE_AT ? 9 : t - last;
    return b;
}
/* The death view: the picture reddens and darkens over one second (0.45: a little less, so the zombies walking in stay readable),
   flashes red with every bite, and slowly closes in from the edges as the player is eaten. */
static void death_fade(float t) {
    float k = t > 1 ? 1 : t;
    int mr = (int)(256 - 30 * k), mg = (int)(256 - 100 * k);
    Bite b = bite_at(t);
    int pulse = b.since < 0.4f ? (int)(90 * expf(-b.since * 12)) : 0;               /* red flash, 0..90 of 256 */
    float kd = ramp(t, 3.0f, 14.0f) * 0.62f;                                          /* late: the edges go dark */
    static float cx2[SW];
    for (int x = 0; x < SW; x++) { float nx = (x - SW / 2) / (float)(SW / 2); cx2[x] = nx * nx; }
    for (int y = 0; y < SH; y++) {
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + y * buf->pitch);
        float ny = (y - SH / 2) / (float)(SH / 2), ny2 = ny * ny;
        for (int x = 0; x < SW; x++) {
            unsigned r = (p[x] >> 16) & 255, gr = (p[x] >> 8) & 255, b2 = p[x] & 255;
            r = r * mr >> 8; gr = gr * mg >> 8; b2 = b2 * mg >> 8;
            if (pulse) { r += (255 - r) * pulse >> 9; gr = gr * (256 - pulse / 2) >> 8; b2 = b2 * (256 - pulse / 2) >> 8; }
            if (kd > 0) {
                float rr = (cx2[x] + ny2) * 0.8f; if (rr > 1) rr = 1;
                int f = 256 - (int)(kd * 256 * rr);
                r = r * f >> 8; gr = gr * f >> 8; b2 = b2 * f >> 8;
            }
            p[x] = r << 16 | gr << 8 | b2;
        }
    }
}

/* ---- Death (0.29): the killer's face lunges at the camera (assets/close.zc, see tools/pack_close.py) and blood hits the screen. ---- */
#define CW 512
#define CH 704                           /* 0.51: the head close-up is 704 rows tall (head only, long hair hangs below the old 512) */
#define PNW 768                           /* 0.51: the body of the zombie bent over the player (assets/pin.zc), head origin at (PHX, PHY) */
#define PNH 640
#define PHX 384
#define PHY 220
static Uint16 *closeup;                  /* 8 faces of CW x CH */
static Uint16 *pinbody;                  /* 8 bodies of PW x PH */
static unsigned char bl_a[H][W], bl_s[H][W];
static unsigned short bl_t[H][W];                           /* 0.45: 16 bit, the bite splats appear after 5 s */
static int blood_dirty = 0;                                 /* bite splats were added: rebuild the blood on the next run */     /* blood: opacity, time it appears (1/50 s), brightness */

static void bl_dot(float cx, float cy, float rx, float ry, int t, unsigned seed) {   /* ragged blob with a dark rim and a wet highlight */
    float ph = (seed % 628) / 100.0f;
    for (int y = (int)(cy - ry * 1.5f); y <= cy + ry * 1.5f; y++)
        for (int x = (int)(cx - rx * 1.5f); x <= cx + rx * 1.5f; x++) {
            if (x < 0 || y < 0 || x >= SW || y >= SH) continue;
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

static void blot_group(float cx, float cy, float R0, int delay, unsigned h) {   /* one splat: ragged middle, spray, drips */
    bl_dot(cx, cy, R0 * 0.62f, R0 * 0.55f, delay, h);
    for (int k = 0; k < 7; k++) {                        /* uneven lobes around the middle, so no two splats share a shape */
        unsigned q = hashu(h + 200 + k);
        float an = (q % 628) / 100.0f, d = R0 * (0.35f + ((q >> 10) & 255) / 500.0f), r = R0 * (0.18f + ((q >> 18) & 63) / 260.0f);
        bl_dot(cx + cosf(an) * d, cy + sinf(an) * d, r, r * 0.9f, delay, q);
    }
    for (int k = 0; k < 34; k++) {                       /* spray thrown outward, thinning with distance */
        h = hashu(h + k);
        float an = (h % 628) / 100.0f, d = R0 * (1.05f + ((h >> 10) & 255) / 170.0f), r = 1.2f + ((h >> 18) & 7) * R0 / 70 * (2.6f - d / R0);
        if (r < 1.2f) r = 1.2f;
        bl_dot(cx + cosf(an) * d, cy + sinf(an) * d, r, r, delay, h);
    }
    for (int k = 0; k < (R0 > 30 ? 3 : 1); k++) {        /* drips that run down over a second or two */
        h = hashu(h + 31);
        float x = cx + ((int)(h % 100) - 50) * R0 / 70, len = R0 * (1.2f + ((h >> 8) & 255) / 130.0f), w = 2.5f + ((h >> 16) & 3);
        for (float y = 0; y < len; y += 2) {
            int t = delay + (int)(y * 0.55f);
            bl_dot(x + sinf(y * 0.04f + k) * 2, cy + y, w * (1 - 0.3f * y / len), 3, t > 65000 ? 65000 : t, h);
        }
        int te = delay + (int)(len * 0.55f);
        bl_dot(x + sinf(len * 0.04f + k) * 2, cy + len, w * 1.5f, w * 1.9f, te > 65000 ? 65000 : te, h);
    }
}

static void build_blood(void) {
    static const short at[9][4] = { /* x, y, radius, delay in 1/50 s; kept off the middle of the face */
        {60, 70, 62, 8}, {575, 120, 74, 10}, {110, 390, 46, 14}, {545, 400, 56, 9}, {330, 22, 40, 18},
        {20, 230, 36, 20}, {620, 290, 34, 24}, {455, 45, 24, 12}, {185, 150, 15, 16} };
    for (int i = 0; i < 9; i++) blot_group(at[i][0], at[i][1], at[i][2], at[i][3], hashu(i * 7919 + 5));
}

/* 0.45: every bite that lands throws more blood at the lens, around the mouth and chin and out to the sides */
static void bite_blood(float t, int n) {
    int now = (int)(t * 50);
    blood_dirty = 1;
    unsigned h = hashu((unsigned)n * 2654435u + 77);
    for (int i = 0; i < 3; i++) {
        h = hashu(h + 101u * i + 7);
        float x = 110 + (h % 420), y = 130 + ((h >> 10) % 280), R0 = 22 + ((h >> 20) % 26) + (n < 8 ? n * 2 : 16);
        blot_group(x, y, R0, now + i * 3, h);
    }
}

static void load_close(void) {
    FILE *f = asset_open("assets/close.zc");
    build_blood();
    if (!f) return;
    closeup = malloc((size_t)8 * CW * CH * 2);
    if (closeup && fread(closeup, 2, (size_t)8 * CW * CH, f) != (size_t)8 * CW * CH) { free(closeup); closeup = NULL; }
    if (closeup) tint(closeup, 8 * CW * CH, 215, 205, 220);
    fclose(f);
    f = closeup ? asset_open("assets/pin.zc") : NULL;                  /* 0.51: without the body the face alone is drawn, as in 0.50 */
    if (!f) return;
    pinbody = malloc((size_t)8 * PNW * PNH * 2);
    if (pinbody && fread(pinbody, 2, (size_t)8 * PNW * PNH, f) != (size_t)8 * PNW * PNH) { free(pinbody); pinbody = NULL; }
    if (pinbody) tint(pinbody, 8 * PNW * PNH, 205, 198, 215);
    fclose(f);
}

/* 0.45: the player is knocked onto his back and the zombie pins him down, then EATS. The view tips back first (the picture slides
   down, the top continues as dark sky), the face drops in from above and lands, then it bites again and again: it rears back with the
   jaw wide open, dives, the jaw snaps shut (blood on the lens, the picture kicks), and it tears at the meat shaking its head, until the
   next rear. The face is smaller than in 0.44, so the other zombies walking in from the sides stay visible (see death_stage()).
   Bilinear, so the enlargement stays smooth. All procedural, the same close-up art (the jaw is a warp of the face picture). */
/* 0.46: lying on his back. The camera drops to the ground (draw() lowers eyeh, so the zombies that walk in tower over him) and the
   view tips up: the picture slides down until the horizon sits low on the screen, and above it is the open night sky (death_sky(),
   a continuation of the real sky, darker toward the zenith, with its own clouds and stars). The landing bounces the view, he
   breathes, and every bite kicks the picture. Grass stands round the edge of the view (death_grass()). */
#define ZR 236
static unsigned char zidx[ZR][SKW];                 /* cloud index of the sky above the first sky row, row 0 right above it */
static Uint32 zpal[ZR][SKCOL];                      /* its palette per row: the top sky palette, darker and bluer toward the zenith */
typedef struct { short x, r; unsigned char b, ph; } ZStar;
static ZStar zstar[320];
static int nzstar;
static void build_zenith(void) {
    if (!skyimg) return;
    for (int r = 0; r < ZR; r++) {
        float h = (r + 1) / (float)ZR, w = smooth01((r + 1) / 56.0f);
        float fr = 1 - 0.34f * h, fg = 1 - 0.30f * h, fb = 1 - 0.14f * h;
        for (int d = 0; d < SKCOL; d++) {
            int c[3];
            for (int k = 0; k < 3; k++) c[k] = skyclr[0][0][k] + (skyclr[0][1][k] - skyclr[0][0][k]) * d / (SKCOL - 1);
            zpal[r][d] = rgb((int)(c[0] * fr), (int)(c[1] * fg), (int)(c[2] * fb));
        }
        for (int x = 0; x < SKW; x++) {
            float n = 0.58f * vnoise(x / 64.0f, r / 34.0f, 8, 64, 901) + 0.30f * vnoise(x / 32.0f, r / 17.0f, 16, 64, 902) + 0.12f * vnoise(x / 16.0f, r / 8.0f, 32, 64, 903);
            float cl = ramp(n, 0.50f, 0.82f) * 30.0f;                          /* mostly clear, patches of thin cloud */
            zidx[r][x] = (unsigned char)clampi((int)(skyimg[x] * (1 - w) + cl * w + 0.5f), 0, SKCOL - 1);
        }
    }
    nzstar = 0;
    for (unsigned i = 0; nzstar < 320 && i < 4000; i++) {
        unsigned h = hashu(i * 2246822519u + 313u);
        int x = (int)(h % 320), r = 6 + (int)((h >> 9) % (ZR - 6));
        if (zidx[r][(2 * x + 50) & (SKW - 1)] >= 22) continue;
        if ((int)((h >> 20) % 100) > 22 + r * 70 / ZR) continue;                /* thicker toward the zenith */
        zstar[nzstar].x = (short)x; zstar[nzstar].r = (short)r;
        zstar[nzstar].b = (unsigned char)(110 + (h >> 18) % 100 + ((h >> 26) % 7 == 0 ? 40 : 0));
        zstar[nzstar].ph = (unsigned char)((h >> 4) & 63);
        nzstar++;
    }
}
static void death_sky(int dy, float t) {            /* fills the rows 0..dy-1 that the slide uncovered */
    int base = (SKW / 2 - 160 + (int)(g.time * SKY_DRIFT)) & (SKW - 1);
    int la = flip ? 1 : 0, ra = 1 - la;
    for (int y = 0; y < dy; y++) {
        int r = dy - 1 - y; if (r >= ZR) r = ZR - 1;
        const Uint32 *c = zpal[r];
        const unsigned char *zs = zidx[r];
        Uint32 *p = (Uint32 *)((Uint8 *)buf->pixels + (flip ? SH - 1 - y : y) * buf->pitch);
        int i = flip ? SW - 2 : 0, d = flip ? -2 : 2;
        for (int x = 0; x < SW / 2; x++, i += d) {
            int xi = (base + x) & (SKW - 1), v = zs[xi], v2 = zs[(xi + 1) & (SKW - 1)];
            p[i + la] = c[v]; p[i + ra] = c[(v + v2) >> 1];
        }
        if (r < 70 && dy < SH) {                      /* the real picture is darker at its top edge (vignette): fade from its own row into the new sky */
            const Uint32 *ps = (const Uint32 *)((Uint8 *)buf->pixels + (flip ? SH - 1 - dy : dy) * buf->pitch);
            int wq = 256 - (int)(smooth01(r / 70.0f) * 256);
            if (wq > 0) for (int m = 0; m < SW; m++) mixpx(&p[m], ps[m], wq);
        }
    }
    Uint32 sc = rgb(206, 216, 246);
    for (int k = 0; k < nzstar; k++) {
        int y = dy - 1 - zstar[k].r;
        if (y < 0 || y >= SH) continue;
        int xi = (base + zstar[k].x) & (SKW - 1);
        int v = zidx[zstar[k].r][xi];
        if (v >= 22) continue;
        int a = zstar[k].b * (22 - v) / 22;
        a = a * (205 + (int)(50 * sinf(t * 1.9f + zstar[k].ph))) >> 8;
        if (a < 6) continue;
        int xx = 2 * zstar[k].x + 1;
        mixpx(pxp(xx, y), sc, a > 256 ? 256 : a);
        if (zstar[k].b > 190) mixpx(pxp(xx - 1, y), sc, a >> 1);
    }
}
static float lie_kick(float t) {                    /* px: the picture kicks with every bite */
    Bite b = bite_at(t);
    return b.since < 0.3f ? 16 * expf(-b.since * 11) * sinf(b.since * 55) : 0;
}
static int lie_dy(float t) {
    float dy = LIE_DY * lie_k(t);
    if (t > LIE_T) {
        float u = t - LIE_T;
        dy += 15 * expf(-u * 9) * sinf(u * 26);     /* the back hits the ground and the view bounces */
        dy += 2.5f * sinf(t * 2.1f) * smooth01(u / 0.6f);   /* he breathes */
    }
    dy += lie_kick(t);
    return dy < 0 ? 0 : dy > SH ? SH : (int)dy;
}
static void death_view(float t) {                   /* the whole picture slides down, the sky carries on above it */
    int dy = lie_dy(t), pitch = buf->pitch;
    if (dy == 0) return;
    for (int y = SH - 1; y >= dy; y--) {              /* moving down: bottom row first, so no row is read after it was overwritten */
        Uint8 *to = (Uint8 *)buf->pixels + (flip ? SH - 1 - y : y) * pitch;
        int from = y - dy;
        memcpy(to, (Uint8 *)buf->pixels + (flip ? SH - 1 - from : from) * pitch, (size_t)SW * 4);
    }
    death_sky(dy, t);
}

/* Grass round the view: two layers of blades from the bottom edge (far: shorter, paler; near: long and nearly black with a moonlit
   edge), built once. They sway a little and ride the bite kicks, the near layer more. */
#define GFH 150
#define GFW (W + 40)
static Uint32 gfc[2][GFH][GFW];
static unsigned char gfa[2][GFH][GFW];
static void gf_blade(int ly, float bx, float len, float lean, float curl, float w0, Uint32 body, Uint32 rim) {
    for (int s = 0; s < (int)len && s < GFH; s++) {
        float u = s / len, x = bx + lean * u * len * 0.5f + curl * u * u * len * 0.5f, w = w0 * (1 - u * 0.93f) + 0.6f;
        int y = GFH - 1 - s, x0 = (int)floorf(x - w / 2), x1 = (int)floorf(x + w / 2);
        for (int xx = x0; xx <= x1; xx++) {
            if (xx < 0 || xx >= GFW) continue;
            gfa[ly][y][xx] = 1; gfc[ly][y][xx] = (xx == x0 && w > 1.8f) ? rim : body;
        }
    }
}
static void build_grass_fg(void) {
    memset(gfa, 0, sizeof gfa);
    for (int ly = 0; ly < 2; ly++) {
        int n = ly ? 210 : 380;
        Uint32 body = ly ? rgb(7, 10, 12) : rgb(20, 26, 34), rim = ly ? rgb(30, 40, 56) : rgb(50, 62, 86);
        for (int i = 0; i < n; i++) {
            unsigned h = hashu((unsigned)(i * 7919 + ly * 104729 + 17));
            float bx = (h % GFW), len = (ly ? 46 : 22) + ((h >> 8) & 255) / 255.0f * (ly ? 96 : 56), lean = ((int)((h >> 16) & 255) - 128) / 255.0f;
            float curl = ((int)((h >> 24) & 255) - 128) / 170.0f;
            if ((h >> 5) % 5 == 0) len *= 0.55f;                          /* some short ones fill the gaps */
            gf_blade(ly, bx, len, lean, curl, ly ? 6.5f : 3.6f, body, rim);
        }
        int top = GFH - (ly ? 20 : 34);                                   /* the ground itself: solid at the foot */
        for (int y = top; y < GFH; y++)
            for (int x = 0; x < GFW; x++) {
                int v = (int)(hashu((unsigned)(x * 31 + y * 977 + ly)) & 3);
                gfa[ly][y][x] = 1; gfc[ly][y][x] = ly ? rgb(5 + v, 8 + v, 9 + v) : rgb(15 + v * 2, 20 + v * 2, 26 + v * 2);
            }
    }
}
static void death_grass(float t, int front) {      /* front = 0: both layers behind the face; 1: the near blades again, in front of it at the edges */
    float kick = lie_kick(t);
    for (int ly = front; ly < 2; ly++) {
        int ox = (int)(sinf(t * (0.8f + 0.3f * ly) + ly * 2.0f) * (ly ? 4.0f : 2.0f)) + 20;     /* the sway; 20 = the margin of the layer */
        int oy = (int)(kick * (ly ? 0.9f : 0.4f)) - (ly ? 0 : 4) + (int)(2.0f * sinf(t * 2.1f) * smooth01((t - LIE_T) / 0.6f));
        int fade = ly ? 256 : 200;
        for (int y = 0; y < GFH; y++) {
            int sy = SH - GFH + y + oy;
            if (sy < 0 || sy >= SH) continue;
            Uint32 *p = pxp(0, sy);
            const unsigned char *a = gfa[ly][y];
            const Uint32 *c = gfc[ly][y];
            for (int x = 0; x < SW; x++) {
                int sx = x + ox - 20 + 20;
                if (sx < 0 || sx >= GFW || !a[sx]) continue;
                Uint32 *q = flip ? p - x : p + x;
                if (front && x > 190 && x < 450 && sy < SH - 40) continue;           /* in front of the face only at the edges and the foot */
                if (fade == 256) *q = c[sx]; else mixpx(q, c[sx], fade);
            }
        }
    }
}

/* where the jaw hinges in each close-up (texture pixels): mouth line y, mouth centre x */
static const short JAW[8][2] = { {288, 238}, {300, 256}, {302, 236}, {300, 234}, {288, 236}, {298, 256}, {288, 236}, {298, 254} };
/* 0.51: the body of the zombie, bent over the player (assets/pin.zc, rendered from the player's eye looking straight up: shoulders either side
   of the head, the upper arms going out and down to his shoulders). Same affine map as the face; (cx, cy) is where the head origin lands. */
static void death_body(int type, int mir, float cx, float cy, float sc, float roll) {
    const Uint16 *src = pinbody + (size_t)type * PNW * PNH;
    float c = cosf(roll) / sc, sn = sinf(roll) / sc;
    int dux = (int)(c * 65536), dvx = (int)(-sn * 65536);
    for (int y = 0; y < SH; y++) {
        float dy = y - cy;
        int u = (int)((PHX + (-cx * cosf(roll) + dy * sinf(roll)) / sc) * 65536);
        int v = (int)((PHY + (cx * sinf(roll) + dy * cosf(roll)) / sc) * 65536);
        for (int x = 0; x < SW; x++, u += dux, v += dvx) {
            int uu = mir ? (PNW << 16) - 1 - u : u, ix = uu >> 16, iy = v >> 16;
            if (uu < 0 || ix >= PNW - 1 || v < 0 || iy >= PNH - 1) continue;
            const Uint16 *row = src + (size_t)iy * PNW;
            unsigned a = row[ix], b = row[ix + 1], cc = row[ix + PNW], d = row[ix + PNW + 1], fu = (uu >> 11) & 31, fv = (v >> 11) & 31;
            unsigned p = (fu < 16) ? (fv < 16 ? a : cc) : (fv < 16 ? b : d);
            if (p == 0xF81F) continue;
            if (a != 0xF81F && b != 0xF81F && cc != 0xF81F && d != 0xF81F) {
#define SPLIT(q) (((q) | (q) << 16) & 0x07E0F81Fu)
                unsigned top = ((SPLIT(a) * (32 - fu) + SPLIT(b) * fu) >> 5) & 0x07E0F81Fu;
                unsigned bot = ((SPLIT(cc) * (32 - fu) + SPLIT(d) * fu) >> 5) & 0x07E0F81Fu;
                unsigned m = ((top * (32 - fv) + bot * fv) >> 5) & 0x07E0F81Fu;
                p = (m | m >> 16) & 0xFFFF;
#undef SPLIT
            }
            *pxp(x, y) = X565(p);
        }
    }
}

/* 0.51: the zombie is ON the player. It pounces from above: the whole body (chest, shoulders, arms, head) comes down together, closer and
   bigger at first, and lands with a thud. After that the body only sways a little with its weight; the head does the biting, and the body
   is carried along by about a third of it (the neck stretches when it rears). */
static void death_face(float t, int type, int mir) {
    float k = t < 0.22f ? t / 0.22f : 1, e = 1 - (1 - k) * (1 - k) * (1 - k);
    Bite bt = bite_at(t);
    float sc = 0.94f + 0.10f * e + (t > 0.22f ? 0.04f * (1 - expf(-(t - 0.22f))) : 0);
    sc *= (1 + 0.34f * (1 - e)) * (1 - 0.07f * bt.lift);                /* pounce: starts closer; rearing back: farther; diving: right at the lens */
    float amp = t < 0.7f ? 8 * (1 - t / 0.7f) + 1.0f : 1.0f;
    float drop = (1 - e) * 300;                                          /* it comes down from above */
    float thud = (t > 0.2f && t < 0.5f) ? 14 * sinf((t - 0.2f) / 0.3f * 3.1416f) * (1 - (t - 0.2f) / 0.3f) : 0;   /* lands with its weight */
    float sway = t > 0.5f ? 4.0f * sinf(t * 1.7f) * smooth01((t - 0.5f) / 0.6f) : 0;
    float breath = 3.0f * sinf(t * 2.3f) * smooth01((t - 0.4f) / 0.6f);
    float hold = t < BITE_T0 ? sinf(t * 7.0f) * 6 * (t > 0.5f) : 0;
    float cx = SW / 2 + sinf(t * 71) * amp + bt.dx + hold + sway;
    float cy = PIN_Y - drop + thud - bt.lift * 36 + sinf(t * 53 + 1) * amp * 0.7f + (bt.since < 0.25f ? 10 * expf(-bt.since * 12) : 0) + breath;
    float roll = (mir ? -0.10f : 0.10f) * (0.4f + 0.6f * e) + (mir ? -bt.roll : bt.roll) + 0.04f * sinf(t * 11) * (t < BITE_T0 ? 1 : 0.3f);
    if (pinbody) {                                                       /* the body: it carries a third of the head's motion */
        float bx = SW / 2 + sinf(t * 71) * amp * 0.4f + bt.dx * 0.3f + hold * 0.3f + sway * 0.6f;
        float by = PIN_Y - drop + thud - bt.lift * 36 * 0.3f + sinf(t * 53 + 1) * amp * 0.3f + (bt.since < 0.25f ? 8 * expf(-bt.since * 12) : 0) + breath * 0.8f;
        float br = (mir ? -0.035f : 0.035f) * (0.4f + 0.6f * e) + (mir ? -bt.roll : bt.roll) * 0.3f + (mir ? -0.12f : 0.12f) * (1 - e);
        death_body(type, mir, bx, by, sc, br);
    }
    float jaw = bt.jaw * 50;                                             /* texels the chin drops */
    int jy = JAW[type][0], jx = JAW[type][1];
    float c = cosf(roll) / sc, sn = sinf(roll) / sc;
    const Uint16 *src = closeup + (size_t)type * CW * CH;
    int dux = (int)(c * 65536), dvx = (int)(-sn * 65536);
    for (int y = 0; y < SH; y++) {
        float dy = y - cy;
        int u = (int)((256 + (-cx * cosf(roll) + dy * sinf(roll)) / sc) * 65536);
        int v = (int)((190 + (cx * sinf(roll) + dy * cosf(roll)) / sc) * 65536);
        for (int x = 0; x < SW; x++, u += dux, v += dvx) {
            int uu = mir ? (CW << 16) - 1 - u : u, ix = uu >> 16, iy = v >> 16, vv = v, throat = 0;
            if (jaw > 0.5f && iy > jy - 6 && iy < jy + 120 + (int)jaw) {  /* the jaw: the lower face is carried down, the gap shows the dark throat */
                float wx = 1 - fabsf((ix - jx) / 78.0f); wx = wx < 0 ? 0 : wx > 1 ? 1 : wx * 1.6f; if (wx > 1) wx = 1;
                float j = jaw * wx, ty = (float)iy;
                if (j > 0.5f) {
                    float fade = 1 - smooth01((ty - jy - 50 - j) / 60.0f);           /* the shift fades out into the neck */
                    float sh = j * fade;
                    if (ty > jy + sh) vv = (int)((v - (int)(sh * 65536)));
                    else if (ty > jy) {
                        vv = (jy - 6) << 16;                                         /* beside the mouth the skin just stretches */
                        {   float ex = (ix - jx) / 31.0f, ey = (ty - jy - sh * 0.5f) / (sh * 0.5f + 4);   /* inside the opened mouth (an ellipse): the dark throat, redder toward the lips */
                            float rr = ex * ex + ey * ey;
                            if (rr < 1.5f) throat = 1 + (int)(rr * 9); }
                    }
                    iy = vv >> 16;
                }
            }
            if (uu < 0 || ix >= CW - 1 || vv < 0 || iy >= CH - 1) continue;
            if (throat) { int r = 5 + throat * 2 + ((ix * 7 + y * 3) & 1), g2 = 1 + throat / 10; *pxp(x, y) = rgb(r, g2, g2); continue; }
            const Uint16 *row = src + (size_t)iy * CW;
            unsigned a = row[ix], b = row[ix + 1], cc = row[ix + CW], d = row[ix + CW + 1], fu = (uu >> 11) & 31, fv = (vv >> 11) & 31;
            unsigned p = (fu < 16) ? (fv < 16 ? a : cc) : (fv < 16 ? b : d);
            if (p == 0xF81F) continue;
            if (a != 0xF81F && b != 0xF81F && cc != 0xF81F && d != 0xF81F) {
#define SPLIT(q) (((q) | (q) << 16) & 0x07E0F81Fu)
                unsigned top = ((SPLIT(a) * (32 - fu) + SPLIT(b) * fu) >> 5) & 0x07E0F81Fu;
                unsigned bot = ((SPLIT(cc) * (32 - fu) + SPLIT(d) * fu) >> 5) & 0x07E0F81Fu;
                unsigned m = ((top * (32 - fv) + bot * fv) >> 5) & 0x07E0F81Fu;
                p = (m | m >> 16) & 0xFFFF;
#undef SPLIT
            }
            *pxp(x, y) = X565(p);
        }
    }
}

/* 0.79: hardcore death. The flashlight is on the ground: only a weak, cold patch of light is left on the face, the rest is nearly black. */
#define DD_FACE 150              /* light left on the middle of the face, x/256 */
#define DD_EDGE 18               /* and on the surroundings */
static void death_dark(float t) {
    static unsigned short m[SH][SW];
    static int made;
    if (!made) {
        made = 1;
        for (int y = 0; y < SH; y++)
            for (int x = 0; x < SW; x++) {
                float dx = (x - SW / 2 - 14) / 165.0f, dy = (y - (PIN_Y + 50)) / 190.0f;
                float k = 1 - smooth01((sqrtf(dx * dx + dy * dy) - 0.2f) / 0.9f);
                m[y][x] = (unsigned short)(DD_EDGE + (DD_FACE - DD_EDGE) * k);
            }
    }
    int in = (int)(256 * smooth01(t / 0.6f)), bolt = (int)(lg_lvl * 90);
    for (int y = 0; y < SH; y++)
        for (int x = 0; x < SW; x++) {
            Uint32 *p = pxp(x, y), c = *p;
            int l = 256 - ((256 - m[y][x]) * in >> 8) + bolt;
            if (l > 256) l = 256;
            int r = (c >> 16 & 255) * l >> 8, gr = (c >> 8 & 255) * l >> 8, b = (c & 255) * (l + ((256 - l) >> 5)) >> 8;
            *p = rgb(r, gr, b);
        }
}

static void blood(float t) {
    int now = (int)(t * 50);
    for (int y = 0; y < SH; y++)
        for (int x = 0; x < SW; x++)
            if (bl_a[y][x] && bl_t[y][x] <= now) mixpx(pxp(x, y), rgb(bl_s[y][x] + 12, bl_s[y][x] / 14, bl_s[y][x] / 16), bl_a[y][x]);
}

/* ---- 0.40: gore. Droplets, flesh and bone, mist and ground splats live in the world (x across, y metres up, z metres ahead of the
   camera, so they stay where they are when you run past or steer). Drawn after the scenery, hidden behind corn walls. ---- */
#define GN 300
typedef struct { float x, y, z, vx, vy, vz, age, life, sz; unsigned char kind, shade; } Gore;   /* kind: 0 droplet, 1 flesh, 2 bone, 3 mist, 4 splat on the ground */
static Gore gore[GN];
static int gore_i = 0;

static void gore_add(int kind, float x, float y, float z, float vx, float vy, float vz, float sz, float life) {
    Gore *p = &gore[gore_i];
    gore_i = (gore_i + 1) % GN;
    p->kind = (unsigned char)kind; p->x = x; p->y = y; p->z = z; p->vx = vx; p->vy = vy; p->vz = vz;
    p->sz = sz; p->age = 0; p->life = life; p->shade = (unsigned char)(rand() & 31);
}

static void gore_step(float dt) {
    for (int i = 0; i < GN; i++) {
        Gore *p = &gore[i];
        if (p->age >= p->life) continue;
        p->age += dt;
        p->z -= RUN * dt;                                     /* the world runs past */
        if (p->z < 0.7f) { p->age = p->life; continue; }
        if (p->kind == 4) continue;                           /* a splat lies where it landed */
        if (p->kind == 3) {                                   /* mist: spreads and slows */
            float k = 1 - 2.5f * dt;
            p->vx *= k; p->vy *= k; p->vz *= k;
            p->x += p->vx * dt; p->y += p->vy * dt; p->z += p->vz * dt;
            continue;
        }
        p->vy -= 9.8f * dt;
        if (p->kind == 0) { float k = 1 - 0.6f * dt; p->vx *= k; p->vz *= k; }
        p->x += p->vx * dt; p->y += p->vy * dt; p->z += p->vz * dt;
        if (p->y < 0) {
            p->y = 0;
            if (p->kind == 0) {                               /* a drop that lands becomes a splat */
                if (rand() % 100 < 60) { p->kind = 4; p->age = 0; p->life = 3.0f; p->sz *= 2.6f; p->vx = p->vy = p->vz = 0; }
                else p->age = p->life;
            } else {                                          /* chunks bounce once or twice and lie */
                p->vy = -p->vy * 0.28f; p->vx *= 0.5f; p->vz *= 0.5f;
                if (p->vy < 0.5f) { p->vy = 0; p->vx = p->vz = 0; }
            }
        }
    }
}

static void gore_draw(float camx) {
    for (int i = 0; i < GN; i++) {
        const Gore *p = &gore[i];
        if (p->age >= p->life || p->z < 0.8f) continue;
        float s = F / p->z, f = p->age / p->life;
        int sx = W / 2 + (int)((p->x - camx) * s), sy = HOR + (int)((eyeh - p->y) * s);
        if (sx < -80 || sx > W + 80 || sy < -80 || sy > H + 80) continue;
        unsigned char dp = zq(p->z);
        if (p->kind == 3) {                                   /* mist */
            int r = (int)(p->sz * (1 + 3.4f * f) * s);
            blob(sx, sy, r, (int)(r * 0.85f), fogged(125 + p->shade, 10, 13, p->z), (int)(120 * (1 - f) * (1 - f) * (1 - f)), dp);
            continue;
        }
        if (p->kind == 4) {                                   /* splat on the ground: stays, then dries and goes */
            int rx = (int)(p->sz * s);
            blob(sx, sy, rx, rx * 3 / 10 + 1, fogged(66 + p->shade, 6, 9, p->z), f > 0.7f ? (int)(215 * (1 - f) / 0.3f) : 215, dp);
            continue;
        }
        int sz = (int)(p->sz * s + 0.5f);
        if (sz < 2) sz = 2;
        if (sx < 1 || sx >= W - sz || sy < 1 || sy >= H - sz || zb[sy][sx >> 1] < dp) continue;
        Uint32 c, hi;
        if (p->kind == 0) {
            c = fogged(150 + p->shade - (int)(f * 40), 8, 10, p->z); hi = fogged(215, 60, 55, p->z);
            if (p->age < 0.45f) {                             /* a fast drop leaves a short streak */
                float pz = p->z - p->vz * 0.03f + SPEED * 0.03f;
                if (pz > 0.8f) {
                    float ps = F / pz;
                    int px = W / 2 + (int)((p->x - p->vx * 0.03f - camx) * ps), py = HOR + (int)((eyeh - (p->y - p->vy * 0.03f)) * ps);
                    for (int k = 1; k <= 3; k++) rect(sx + (px - sx) * k / 4, sy + (py - sy) * k / 4, sz > 2 ? sz - 1 : 1, sz > 2 ? sz - 1 : 1, c);
                }
            }
        } else if (p->kind == 1) { c = fogged(135 + p->shade, 42, 46, p->z); hi = fogged(210, 95, 90, p->z); }
        else { c = fogged(150 + p->shade, 128, 108, p->z); hi = fogged(205, 190, 160, p->z); }
        rect(sx, sy, sz, sz, c);
        if (sz >= 4) { rect(sx, sy, sz / 3 + 1, sz / 3 + 1, hi); rect(sx + 1, sy + sz - 1, sz - 1, 1, fogged(50, 6, 8, p->z)); }
    }
}

static void head_burst(float hx, float hy, float z, float sz) {
    for (int i = 0; i < 4; i++)                               /* a red cloud */
        gore_add(3, hx + rnd(-0.12f, 0.12f), hy + rnd(-0.12f, 0.12f), z + rnd(-0.1f, 0.1f), rnd(-0.9f, 0.9f), rnd(-0.2f, 0.9f), rnd(-1.6f, 0.6f), 0.2f * sz + i * 0.03f, rnd(0.55f, 0.85f));
    for (int i = 0; i < 40; i++)                              /* spray, most of it toward and past the camera */
        gore_add(0, hx, hy, z, rnd(-3.6f, 3.6f), rnd(-0.5f, 4.6f), rnd(-6.5f, 2.5f), rnd(0.014f, 0.036f), 1.7f);
    for (int i = 0; i < 16; i++)                              /* a fine, fast mist of drops */
        gore_add(0, hx, hy, z, rnd(-2.2f, 2.2f), rnd(0.5f, 3.0f), rnd(-12.0f, -5.0f), rnd(0.010f, 0.020f), 1.0f);
    for (int i = 0; i < 9; i++)                               /* flesh and bone */
        gore_add(i < 7 ? 1 : 2, hx, hy, z, rnd(-2.6f, 2.6f), rnd(0.8f, 4.2f), rnd(-4.5f, 2.0f), i < 7 ? rnd(0.035f, 0.08f) : rnd(0.025f, 0.045f), 2.0f);
}

static void chest_burst(float x, float y, float z, int big) {
    int n = big ? 26 : 14;
    for (int i = 0; i < n; i++)
        gore_add(0, x + rnd(-0.08f, 0.08f), y + rnd(-0.1f, 0.1f), z, rnd(-2.6f, 2.6f), rnd(-0.5f, 2.6f), rnd(-6.0f, -1.0f), rnd(0.014f, 0.032f), 1.5f);
    gore_add(3, x, y, z, rnd(-0.4f, 0.4f), 0.2f, rnd(-1.2f, -0.2f), big ? 0.16f : 0.11f, 0.5f);
    if (big) { gore_add(3, x + 0.1f, y - 0.1f, z, 0.3f, 0, -0.6f, 0.2f, 0.65f); for (int i = 0; i < 3; i++) gore_add(1, x, y, z, rnd(-1.8f, 1.8f), rnd(0.5f, 2.6f), rnd(-3.0f, 0.5f), rnd(0.04f, 0.07f), 1.8f); }
}

/* A bullet hit. dead centre (head) always kills and takes the head off; anywhere else a spray from the chest. */
static void bleed(Zombie *q, int head) {
    float hx, hy;
    if (spr_ok) head_world(q, &hx, &hy); else { hx = q->x; hy = 1.7f; }
    float z = q->z - 0.12f;
    if (head) { q->gib = 1; head_burst(hx, hy, z, q->sz); }
    else chest_burst(q->x + rnd(-0.1f, 0.1f), 1.25f * q->sz, z, q->hp <= 0);
    if (q->z < 8 && (head || q->hp <= 0)) {                   /* close: it lands on the lens */
        g.splk = head ? (q->z < 4 ? 9 : q->z < 6 ? 6 : 3) : (q->z < 4 ? 3 : 0);
        if (g.splk) { g.spl = 1.9f; g.splseed = (unsigned)rand(); }
    }
}

/* Blood pumps from the neck of a headless body for the first moments of its fall. */
static void spurt(Zombie *q, float dt) {
    float hx, hy, pw = 1 - q->fall / 0.8f;
    if (pw < 0) pw = 0;
    head_world(q, &hx, &hy);
    q->sp += dt;
    while (q->sp > 0.025f) {
        q->sp -= 0.025f;
        for (int k = 0; k < 2; k++)
            gore_add(0, hx + rnd(-0.04f, 0.04f), hy, q->z - 0.1f, rnd(-0.9f, 0.9f), rnd(1.4f, 3.6f) * (0.4f + pw), rnd(-1.4f, 0.8f), rnd(0.014f, 0.030f), 1.4f);
    }
}

/* Blood on the lens after a close kill: soft blobs with a wet shine, and drips that run down. */
static void screen_gore(void) {
    if (g.spl <= 0) return;
    float f = 1 - g.spl / 1.9f;
    int a = g.spl > 0.6f ? 215 : (int)(g.spl / 0.6f * 215);
    for (int k = 0; k < g.splk; k++) {
        unsigned h = hashu(g.splseed + (unsigned)k * 977 + 5);
        int x = 50 + (int)(h % 540), y = 40 + (int)((h >> 10) % 300), r = 24 + (int)((h >> 20) % 40);
        int len = (int)(f * r * 2.6f);
        blob(x, y + len / 4, r, r * 8 / 10, rgb(108, 6, 9), a, 0);
        for (int j = 0; j < 5; j++) {                          /* ragged lobes and thrown drops round the main blot */
            unsigned q = hashu(h + (unsigned)j * 61 + 9);
            float an = (q & 1023) * 0.00614f, d = r * (0.55f + ((q >> 10) & 255) / 300.0f);
            int rr = r / 4 + (int)((q >> 18) & 7) + 2;
            blob(x + (int)(cosf(an) * d), y + len / 4 + (int)(sinf(an) * d * 0.8f), rr, rr * 9 / 10, rgb(104, 6, 9), a, 0);
        }
        blob(x - r / 4, y + len / 4 - r / 4, r / 3 + 1, r / 4 + 1, rgb(175, 34, 30), a * 6 / 10, 0);
        if (len > 3) {
            for (int yy = 0; yy < len; yy += 3) rect(x - 2 + (int)(sinf(yy * 0.05f + k) * 1.5f), y + r / 2 + yy, 5 - yy * 2 / (len + 1), 3, rgb(96, 5, 8));
            blob(x, y + r / 2 + len, 5, 7, rgb(112, 8, 10), a, 0);
        }
    }
}

/* ---- 0.40: muzzle flash. Drawn in code, additive: a halo, light on the scene and the gun, a ragged burst of spikes with a white core,
   sparks, then smoke and the empty case. g.since is the time since the shot, g.fseed makes every flash different. ---- */
static inline void addpx(int x, int y, int r, int gc, int b) {
    if ((unsigned)x >= SW || (unsigned)y >= SH) return;
    Uint32 *p = pxp(x, y), v = *p;
    int pr = (int)((v >> 16) & 255) + r, pg = (int)((v >> 8) & 255) + gc, pb = (int)(v & 255) + b;
    *p = ((Uint32)(pr > 255 ? 255 : pr) << 16) | ((Uint32)(pg > 255 ? 255 : pg) << 8) | (Uint32)(pb > 255 ? 255 : pb);
}
static void glow_add(int cx, int cy, int rx, int ry, int r, int gc, int b, int amt) {   /* soft additive ellipse, two pixels at a time */
    if (rx < 2 || ry < 2 || amt <= 0) return;
    float ix = 64.0f / ((float)rx * rx), iy = 64.0f / ((float)ry * ry);
    int y0 = cy - ry < 0 ? 0 : cy - ry, y1 = cy + ry >= SH ? SH - 1 : cy + ry;
    int x0 = (cx - rx < 0 ? 0 : cx - rx) & ~1, x1 = cx + rx >= SW ? SW - 2 : cx + rx;
    for (int y = y0; y <= y1; y++) {
        float ty = (float)(y - cy) * (y - cy) * iy;
        if (ty >= 64) continue;
        for (int x = x0; x <= x1 && x + 1 < SW; x += 2) {
            float t = (float)(x + 1 - cx) * (x + 1 - cx) * ix + ty;
            if (t >= 64) continue;
            int w = blob_lut[(int)t] * amt >> 8;
            if (w < 2) continue;
            int ar = r * w >> 8, ag = gc * w >> 8, ab = b * w >> 8;
            addpx(x, y, ar, ag, ab); addpx(x + 1, y, ar, ag, ab);
        }
    }
}
static void disc_add(int cx, int cy, int rad, int r, int gc, int b) {
    for (int y = -rad; y <= rad; y++)
        for (int x = -rad; x <= rad; x++) {
            int d2 = x * x + y * y;
            if (d2 > rad * rad) continue;
            int w = 256 - d2 * 150 / (rad * rad + 1);
            addpx(cx + x, cy + y, r * w >> 8, gc * w >> 8, b * w >> 8);
        }
}
static void spark_line(int x0, int y0, int x1, int y1, int r, int gc, int b) {
    int n = (abs(x1 - x0) > abs(y1 - y0) ? abs(x1 - x0) : abs(y1 - y0)) / 2 + 1;
    for (int i = 0; i <= n; i++) {
        int x = x0 + (x1 - x0) * i / n, y = y0 + (y1 - y0) * i / n, w = 256 - i * 150 / n;
        addpx(x, y, r * w >> 8, gc * w >> 8, b * w >> 8); addpx(x + 1, y, r * w >> 9, gc * w >> 9, b * w >> 9);
    }
}
/* 0.43: a pistol flash, not a burst. A short compact fireball that leaps out of the barrel along its axis, a few small side flames, a hot core,
   two or three sparks. About 3 frames, then a little smoke. The muzzle is the real barrel tip of each pistol frame (MUZT), and the burst is drawn
   BEFORE the gun sprite, so the slide and the barrel cover the part of the flash that is behind them. */
#define FLASH_T 0.06f

static void flame(int mx, int my, float ang, float len, float w0, int I, int hot) {   /* one tongue of fire: fat near the muzzle, tapering to a point */
    float ca = cosf(ang), sa = sinf(ang);
    int n = (int)(len / 3) + 1;
    for (int j = 0; j <= n; j++) {
        float u = (float)j / n, rad = w0 * (0.55f + 1.1f * u) * powf(1 - u, 1.1f);
        int fade = (int)((1 - 0.4f * u) * I * (hot ? 0.5f : 0.36f));
        int gg = (int)((hot ? 245 : 205) - 125 * u), bb = (int)((hot ? 175 : 100) - 150 * u);
        if (bb < 8) bb = 8;
        disc_add(mx + (int)(ca * len * u), my + (int)(sa * len * u), (int)rad + 1, 255 * fade >> 8, gg * fade >> 8, bb * fade >> 8);
    }
}

static void flash_burst(int mx, int my, float dx, float dy) {   /* before the gun */
    float t = g.since;
    if (t >= FLASH_T) return;
    float k = 1 - t / FLASH_T, a0 = atan2f(dy, dx), sz = 0.72f + 0.28f * k;
    int I = (int)(256 * k * (0.6f + 0.4f * k));
    unsigned h = hashu(g.fseed * 7 + 11);
    float u1 = (h & 1023) / 1023.0f, u2 = ((h >> 10) & 1023) / 1023.0f, u3 = ((h >> 20) & 511) / 511.0f;
    if (fx) glow_add(mx + (int)(dx * 55), my + (int)(dy * 55), 150, 125, 255, 130, 50, 52 * I >> 8);   /* warm wash over what is ahead */
    glow_add(mx + (int)(dx * 10), my + (int)(dy * 10), 64, 54, 255, 150, 50, 170 * I >> 8);            /* halo */
    flame(mx, my, a0 + (u1 - 0.5f) * 0.20f, (42 + u2 * 16) * sz, 16, I, 0);                              /* the main tongue, straight out of the barrel */
    flame(mx, my, a0 + (0.42f + u2 * 0.40f), (18 + u1 * 12) * sz, 8, I, 0);                              /* a small flame to each side */
    flame(mx, my, a0 - (0.42f + u3 * 0.40f), (18 + u2 * 12) * sz, 8, I, 0);
    flame(mx, my, a0 + (u3 < 0.5f ? 1 : -1) * (1.0f + u1 * 0.35f), (11 + u3 * 8) * sz, 5, I, 0);        /* and sometimes a stubby one wide of the barrel */
    flame(mx, my, a0 + (u2 - 0.5f) * 0.10f, (26 + u1 * 8) * sz, 10, I, 1);                              /* the white-hot centre of the tongue */
    glow_add(mx, my, 30, 25, 255, 225, 160, 256 * I >> 8);                                               /* core */
    glow_add(mx, my, 13, 11, 255, 255, 235, 256 * I >> 8);
    for (int i = 0; i < 3; i++) {                                                                        /* a few sparks, forward only */
        unsigned q = hashu(g.fseed * 5 + (unsigned)i * 131);
        float ang = a0 + ((q & 255) / 255.0f - 0.5f) * 1.1f, v = 330 + ((q >> 8) & 255) * 1.6f;
        spark_line(mx + (int)(cosf(ang) * v * t * 0.6f), my + (int)(sinf(ang) * v * t * 0.6f),
                   mx + (int)(cosf(ang) * v * (t + 0.008f)), my + (int)(sinf(ang) * v * (t + 0.008f)), 255, 200, 90);
    }
}

static void flash_after(int mx, int my, float dx, float dy, int gx, int gy, int fr) {   /* after the gun: light on the gun, smoke, the empty case */
    float t = g.since;
    if (t < FLASH_T && fr >= 1 && fr <= 3) {                  /* the flash lights the gun: warm on the front of the slide, fading back */
        float k = 1 - t / FLASH_T;
        int I = (int)(256 * k * (0.6f + 0.4f * k)), R = 100;
        int xa = mx - R < gx ? gx : mx - R, xb = mx + R > gx + art->w ? gx + art->w : mx + R;
        int ya = my - R < gy ? gy : my - R, yb = my + R > gy + art->h ? gy + art->h : my + R;
        for (int y = ya; y < yb; y++)
            for (int x = xa; x < xb; x++) {
                if (art->px[fr][(y - gy) * art->w + (x - gx)] == 0xF81F) continue;
                int d2 = (x - mx) * (x - mx) + (y - my) * (y - my);
                if (d2 >= R * R) continue;
                int w = (256 - d2 * 256 / (R * R)); w = w * w >> 8; w = w * I >> 8;
                addpx(x, y, 235 * w >> 9, 140 * w >> 9, 55 * w >> 9);
            }
    }
    (void)dx; (void)dy; (void)mx; (void)my;
}

/* ---- 0.59: after every shot the empty brass case flies out of the ejection port (tumbling, lit like a small brass cylinder, falling off to the
   right) and powder smoke hangs in the air: a burst at the muzzle, a thin thread that curls up, and a little from the port. The effects are anchored
   at the gun position of the shot (smoke stays where it was made, it does not follow the gun's bob), time is g.since. ---- */
static struct Shot { unsigned seed; int gx, gy, brl, sk; float t0; } shotfx, shotold;   /* 0.93: brl +1 right, -1 left, 0 pistol; shotold keeps the first barrel's smoke going after the second */
static const float SG_BRL[2][4] = { {123.7f, 136.8f, -0.632f, -0.775f}, {149.6f, 138.5f, -0.713f, -0.701f} };   /* left, right muzzle of the closed lupara (`shotgun_render.py`, barrel x = -BX, +BX) */
#define PORT_X 209.0f                    /* ejection port in pistol frame 1 (sprite coordinates, `pistol_render.py` PORT) */
#define PORT_Y 175.0f
#define SK_PORT_X 149.5f                 /* 1.39: top of the Skorpion receiver (`skorpion_render.py X 2 --port`) */
#define SK_PORT_Y 146.6f
#define SMOKE_T 2.4f
#define SK_CASES 16     /* 1.39: automatic fire has many cases in the air at once, so each keeps its own start */
static struct Case { unsigned seed; int x, y; float t0; } skcase[SK_CASES];
static int skcase_n;

static void setpx(int x, int y, int r, int gc, int b) {
    if ((unsigned)x >= SW || (unsigned)y >= SH) return;
    *pxp(x, y) = rgb(r > 255 ? 255 : r, gc > 255 ? 255 : gc, b > 255 ? 255 : b);
}
static void brass_case(float cx, float cy, float ang, float len, float rad, int lit) {   /* a small shaded cylinder, mouth narrower than the base */
    float ca = cosf(ang), sa = sinf(ang), nx = -sa, ny = ca;
    int N = (int)(len / 0.55f) + 2;
    for (int i = 0; i <= N; i++) {
        float u = -1 + 2.0f * i / N;                                  /* -1 base (rim) .. +1 mouth */
        float rr = rad * (u > 0.35f ? 1.0f - 0.22f * (u - 0.35f) / 0.65f : 1.0f);
        if (u < -0.80f) rr = rad * 1.16f;                             /* the rim */
        float ax = u * len * 0.5f;
        int M = (int)(rr / 0.5f) + 1;
        for (int j = -M; j <= M; j++) {
            float v = (float)j / M;
            float nz = sqrtf(1 - v * v);
            float br = -0.45f * (-sa * v) - 0.60f * (ca * v) + 0.66f * nz; if (br < 0) br = 0;      /* light from the upper left, toward the viewer */
            float sp = br * br; sp *= sp; sp *= sp;
            int base = 55 + (int)(150 * br) + lit;
            int tx = (int)(cx + ca * ax + nx * v * rr + 0.5f), ty = (int)(cy + sa * ax + ny * v * rr + 0.5f);
            int r = base + (int)(100 * sp), gg = base * 3 / 4 + (int)(90 * sp), b = base / 3 + (int)(55 * sp);
            if (u > 0.92f && fabsf(v) < 0.6f) { r = 28; gg = 20; b = 8; }      /* dark mouth */
            if (u < -0.80f) { r = r * 3 / 4; gg = gg * 3 / 4; b = b * 3 / 4; }   /* the rim is a bit darker */
            setpx(tx, ty, r, gg, b);
        }
    }
}

/* 0.92: the lupara's own recoil. It jumps up and back and the barrels climb hard, then it is hauled down again (0.65 s). */
#define SG_REC_T 0.65f
static int sg_recoil(float t, float *dx, float *dy, float *ang, float *sc) {
    if (t < 0 || t >= SG_REC_T) return 0;
    float f;
    if (t < 0.06f) { float e = t / 0.06f; f = 1 - (1 - e) * (1 - e); }
    else { float u = t - 0.06f; f = expf(-6.0f * u) * cosf(5.0f * u); }
    *dx = 26.0f * f; *dy = -52.0f * f; *ang = 0.42f * f; *sc = 1 + 0.09f * f;
    return 1;
}
/* where the lupara's muzzle (sprite point mz of a gun drawn at x, y) is, t seconds after a shot */
static void sg_muzzle(const float *mz, float x, float y, float t, float *mx, float *my, float *mdx, float *mdy) {
    float dx = 0, dy = 0, ang = 0, sc = 1;
    sg_recoil(t, &dx, &dy, &ang, &sc);
    float c = cosf(ang), sn = sinf(ang), rx = mz[0] - 230, ry = mz[1] - 330;
    *mx = x + 230 + dx + (rx * c - ry * sn) * sc; *my = y + 330 + dy + (rx * sn + ry * c) * sc;
    *mdx = mz[2] * c - mz[3] * sn; *mdy = mz[2] * sn + mz[3] * c;
}

static void shot_smoke(const struct Shot *s, float t) {   /* t: seconds since that shot */
    if (t < 0 || t >= SMOKE_T) return;
    float gx = (float)s->gx, gy = (float)s->gy;
    int sg = s->brl != 0;
    const float *mz = sg ? SG_BRL[s->brl > 0] : art->muz[1];
    float mx = gx + mz[0], my = gy + mz[1], dx = mz[2], dy = mz[3];
    float px = gx + PORT_X, py = gy + PORT_Y;
    unsigned h0 = hashu(s->seed * 13 + 5);
    float r1 = (h0 & 255) / 255.0f, r2 = ((h0 >> 8) & 255) / 255.0f, r3 = ((h0 >> 16) & 255) / 255.0f;
    /* smoke from the muzzle: a burst of puffs that rise, widen and cool; the first ones are still lit warm by the flash */
    for (int i = 0; i < (sg ? 20 : 14); i++) {          /* 0.93: a little more from the lupara */
        float a = t - 0.015f - i * 0.03f;
        if (a < 0 || a > 2.0f) continue;
        unsigned q = hashu(s->seed * 31 + (unsigned)i * 17);
        if (sg) sg_muzzle(mz, gx, gy, t - a, &mx, &my, &dx, &dy);
        float f = a / 2.0f, side = ((q & 255) / 127.5f - 1) * (8 + 34 * a);
        float run = 6 + 46 * (1 - expf(-3.5f * a)) + (float)((q >> 8) & 15);
        int sx = (int)(mx + dx * run - dy * side + (sg ? s->brl * (5 + 34 * a) : 34 * a)), sy = (int)(my + dy * run + dx * side - (30 * a + 40 * a * a));
        int r = 8 + (int)((22 + (int)((q >> 12) & 15)) * sqrtf(f) * 1.9f), al = (int)((sg ? 250 : 240) * (1 - f) * (1 - f) * (a < 0.05f ? a / 0.05f : 1));
        float warm = 1 - a / 0.14f; if (warm < 0) warm = 0;
        blob(sx, sy, r, r * 7 / 10, rgb(104 + (int)(120 * warm), 112 + (int)(70 * warm), 134 - (int)(10 * warm)), al, 0);
    }
    /* a thin thread of smoke that keeps rising from the barrel and curls */
    for (int k = 0; k < (sg ? 13 : 11); k++) {
        float a = t - 0.20f - k * 0.075f;
        if (a < 0 || a > 1.4f) continue;
        if (sg) sg_muzzle(mz, gx, gy, t - a, &mx, &my, &dx, &dy);
        float f = a / 1.4f, curl = sinf(a * 6.5f + k * 1.1f + r1 * 6) * (3 + 11 * a);
        int sx = (int)(mx + dx * 8 + (sg ? s->brl * (4 + 18 * a) : 14 * a) + curl), sy = (int)(my + dy * 8 - (36 * a + 30 * a * a));
        int r = 4 + (int)(12 * f), al = (int)((sg ? 185 : 170) * (1 - f) * (1 - f) * (a < 0.08f ? a / 0.08f : 1));
        blob(sx, sy, r, r, rgb(116, 124, 146), al, 0);
    }
    if (sg) return;                                  /* 0.91: a break-action keeps its shells until the reload */
    if (s->sk) { px = gx + SK_PORT_X; py = gy + SK_PORT_Y; }
    /* a little smoke leaks out of the ejection port with the case */
    for (int k = 0; k < 4; k++) {
        float a = t - 0.01f - k * 0.05f;
        if (a < 0 || a > 1.0f) continue;
        float f = a / 1.0f;
        int sx = (int)(px + 14 + 38 * a + (r2 - 0.5f) * 8 * k), sy = (int)(py - 6 - (26 * a + 18 * a * a));
        int r = 4 + (int)(16 * f), al = (int)(190 * (1 - f) * (1 - f) * (a < 0.04f ? a / 0.04f : 1));
        blob(sx, sy, r, r * 9 / 10, rgb(120, 128, 150), al, 0);
    }
    /* the case: out of the port to the right and up, tumbling, coming toward the player (growing), then falling away */
    if (!s->sk && t > 0.012f && t < 1.1f) {
        float a = t - 0.012f, sc = 1.0f + 0.9f * a;
        float vx = 190 + r1 * 90, vy = -(400 + r2 * 100), grav = 1500;
        float cx = px + 4 + vx * a, cy = py + vy * a + 0.5f * grav * a * a;
        float ang = r3 * 6.28f + a * (22 + r1 * 10);                      /* spins about its middle */
        float turn = 0.35f + 0.65f * fabsf(cosf(a * (14 + r2 * 8) + r3 * 3));   /* end over end: seen from the side it is long, end-on it is short */
        if (cx < SW + 20 && cy < SH + 20)
            brass_case(cx, cy, ang, 19 * sc * turn + 7 * sc * (1 - turn), 3.6f * sc, t < 0.07f ? 60 : 0);
    }
}
static void sk_cases(void) {   /* 1.39: out of the top of the Skorpion, up and over to the right */
    for (int i = 0; i < SK_CASES; i++) {
        const struct Case *c = &skcase[i];
        float a = g.time - c->t0 - 0.010f;
        if (!c->seed || a < 0 || a > 1.0f) continue;
        unsigned h = hashu(c->seed * 13 + 5);
        float r1 = (h & 255) / 255.0f, r2 = ((h >> 8) & 255) / 255.0f, r3 = ((h >> 16) & 255) / 255.0f;
        float sc = 1.0f + 0.7f * a;
        float cx = c->x + SK_PORT_X + (170 + r1 * 130) * a, cy = c->y + SK_PORT_Y - (470 + r2 * 110) * a + 800 * a * a;
        float turn = 0.35f + 0.65f * fabsf(cosf(a * (14 + r2 * 8) + r3 * 3));
        if (cx < SW + 20 && cy < SH + 20)
            brass_case(cx, cy, r3 * 6.28f + a * (22 + r1 * 10), 15 * sc * turn + 6 * sc * (1 - turn), 3.2f * sc, a < 0.06f ? 60 : 0);
    }
}
static void shot_new(int x, int y) {          /* the first drawn frame of a shot: its smoke and case start at this gun position */
    if (g.fseed == shotfx.seed) return;
    shotold = shotfx;
    shotfx.seed = g.fseed; shotfx.gx = x; shotfx.gy = y; shotfx.t0 = g.time - g.since;
    shotfx.brl = g.wpn == 1 ? (g.mag > 0 ? 1 : -1) : 0;            /* two shells: the right barrel fires first, then the left */
    shotfx.sk = g.wpn == 2 && sk_ok;
    if (shotfx.sk) skcase[skcase_n++ % SK_CASES] = (struct Case){ g.fseed | 1u, x, y, shotfx.t0 };
}
static void shot_fx(void) {
    if (g.wpn == 1 && shotold.brl) shot_smoke(&shotold, g.time - shotold.t0);
    shot_smoke(&shotfx, g.since);
    sk_cases();
}

/* Draws one pistol frame 1:1 at the given position; parts off screen are clipped. Rotated when the picture is flipped. */

/* 0.82: Hardcore gun. Nearly black steel; the muzzle end catches the flashlight most, fading
   gradually toward the hand (1.42). The fade is measured along the barrel from the muzzle of the frame being drawn, so it follows recoil and reload. */
#define GUN_DARK 34           /* light on the unlit part, x/256 */
#define GUN_LEN 150.0f        /* 1.42: the light fades out over this many sprite pixels back from the muzzle */
#define GUN_WIDE 52.0f        /* reach either side of the bore line: the slide, not the grip */
static inline Uint32 gun_shade(Uint32 c, float back, float off, int sx, int sy) {
    if (!hard) return c;
    float t = 1.0f - back / GUN_LEN, a = (GUN_WIDE - fabsf(off)) / 32.0f;
    t = t < 0 ? 0 : t > 1 ? 1 : t;
    a = a < 0 ? 0 : a > 1 ? 1 : a;
    int k = (int)(t * t * (3 - 2 * t) * a * a * (3 - 2 * a) * 256),     /* smooth both along and across */
         r = c >> 16 & 255, g8 = c >> 8 & 255, b = c & 255;
    int lum = (r * 77 + g8 * 150 + b * 29) >> 8, gl = (lum * lum >> 8) + (lum >> 2);      /* the reflection: highlights glint */
    if (art == &art_s) gl >>= 2;      /* 0.92: the lupara's silver is bright already, a full glint turns it white */
    int gl2 = gl * 3 >> 1, lr = (r * 3 >> 2) + gl2 + 4, lg8 = (g8 * 3 >> 2) + gl2 + 4, lb = (b * 11 >> 4) + gl2 + 4;
    lr = lr > 255 ? 255 : lr; lg8 = lg8 > 255 ? 255 : lg8; lb = lb > 255 ? 255 : lb;
    int dk = g.reload > 0 || g.chk > 0 ? GUN_DARK * 2 : GUN_DARK;      /* a little more while reloading, so the magazine can be followed */
    int d = BAYER[sy & 7][sx & 7] * 16 + 8;           /* 1.43: summed in 1/256 levels and dithered */
    r *= dk; g8 *= dk; b *= dk;
    r = ((r + ((lr * 256 - r) * k >> 8) + d) >> 8) - 2;
    g8 = ((g8 + ((lg8 * 256 - g8) * k >> 8) + d) >> 8) - 2;
    b = ((b + ((lb * 256 - b) * k >> 8) + d) >> 8) - 2;
    r = r < 0 ? 0 : r; g8 = g8 < 0 ? 0 : g8; b = b < 0 ? 0 : b;
    return (Uint32)r << 16 | (Uint32)g8 << 8 | (Uint32)b;
}
static void pistol_sprite(int frame, int x0, int y0) {
    int xa = x0 < 0 ? -x0 : 0, xb = x0 + art->w > SW ? SW - x0 : art->w;
    int ya = y0 < 0 ? -y0 : 0, yb = y0 + art->h > SH ? SH - y0 : art->h;
    if (xa >= xb || ya >= yb) return;
    const Uint16 *src = art->px[frame], *spans = art->span[frame];
    int step = flip ? -1 : 1;
    for (int y = ya; y < yb; y++) {
        int a = spans[y * 2], b = spans[y * 2 + 1];
        if (a < xa) a = xa;
        if (b > xb) b = xb;
        if (a >= b) continue;
        const Uint16 *row = src + y * art->w;
        int yy = y0 + y, xx = x0 + a;
        Uint32 *d = (Uint32 *)((Uint8 *)buf->pixels + (flip ? SH - 1 - yy : yy) * buf->pitch) + (flip ? SW - 1 - xx : xx);
        const float *mz = art->muz[frame];
        float back = -((a - mz[0]) * mz[2] + (y - mz[1]) * mz[3]), off = -(a - mz[0]) * mz[3] + (y - mz[1]) * mz[2];
        for (int x = a; x < b; x++, d += step, back -= mz[2], off -= mz[3]) { unsigned c = row[x]; if (c != 0xF81F) *d = gun_shade(X565(c), back, off, x0 + x, yy); }
    }
}

/* ---- 0.60: any pistol frame drawn turned and scaled (recoil, inspecting the magazine). The point (pvx, pvy) of the frame (sprite coordinates)
   lands on the screen at (ox + pvx + dx, oy + pvy + dy); ang is radians, clockwise on screen. Bilinear with the transparent key handled as
   coverage, so the edges stay smooth while the gun moves. Only runs while the gun is moving. ---- */
typedef struct { int frame, xa, xb; float c, sn, inv, cx, cy, pvx, pvy; } GunArg;
static void gun_xf_rows(int y0, int y1, const void *arg) {
    const GunArg *ga = arg;
    int frame = ga->frame, xa = ga->xa, xb = ga->xb;
    float c = ga->c, sn = ga->sn, inv = ga->inv, cx = ga->cx, cy = ga->cy, pvx = ga->pvx, pvy = ga->pvy;
    const Uint16 *src = art->px[frame], *spans = art->span[frame];
    float du = c * inv, dv = -sn * inv;
    for (int y = y0; y < y1; y++) {
        float ddx = xa + 0.5f - cx, ddy = y + 0.5f - cy;
        float u = pvx + (ddx * c + ddy * sn) * inv - 0.5f, v = pvy + (-ddx * sn + ddy * c) * inv - 0.5f;
        for (int x = xa; x < xb; x++, u += du, v += dv) {
            if (u < -1 || v < -1 || u >= art->w || v >= art->h) continue;
            int iu = (int)u, iv = (int)v;                               /* floor, without the library call */
            iu -= iu > u; iv -= iv > v;
            /* 0.84: nothing opaque in either source row near this column: skip before the filtering */
            int lo = art->w, hi = 0;
            if (iv >= 0) { lo = spans[iv * 2]; hi = spans[iv * 2 + 1]; }
            if (iv + 1 < art->h) { int a2 = spans[iv * 2 + 2], b2 = spans[iv * 2 + 3]; if (a2 < b2) { if (a2 < lo || lo >= hi) lo = a2; if (b2 > hi) hi = b2; } }
            if (iu + 1 < lo || iu >= hi) continue;
            float fu = u - iu, fv = v - iv, wt[4] = { (1 - fu) * (1 - fv), fu * (1 - fv), (1 - fu) * fv, fu * fv };
            int tx[4] = { iu, iu + 1, iu, iu + 1 }, ty[4] = { iv, iv, iv + 1, iv + 1 };
            float w = 0, r = 0, gg = 0, b = 0;
            for (int k = 0; k < 4; k++) {
                if (tx[k] < 0 || ty[k] < 0 || tx[k] >= art->w || ty[k] >= art->h) continue;
                unsigned px = src[ty[k] * art->w + tx[k]];
                if (px == 0xF81F) continue;
                w += wt[k]; r += wt[k] * ((px >> 11) & 31); gg += wt[k] * ((px >> 5) & 63); b += wt[k] * (px & 31);
            }
            if (w < 0.04f) continue;
            float k8 = 1.0f / w;
            Uint32 col = ((Uint32)(r * k8 * 8.2f) << 16) | ((Uint32)(gg * k8 * 4.05f) << 8) | (Uint32)(b * k8 * 8.2f);
            if (hard) {
                const float *mz = art->muz[frame];
                col = gun_shade(col, -((u - mz[0]) * mz[2] + (v - mz[1]) * mz[3]), -(u - mz[0]) * mz[3] + (v - mz[1]) * mz[2], x, y);
            }
            if (w > 0.97f) *pxp(x, y) = col; else mixpx(pxp(x, y), col, (int)(w * 256));
        }
    }
}

static void gun_xf(int frame, float ox, float oy, float pvx, float pvy, float dx, float dy, float ang, float sc) {
    const Uint16 *spans = art->span[frame];
    int sx0 = art->w, sx1 = 0, sy0 = art->h, sy1 = 0;
    for (int y = 0; y < art->h; y++) {
        int a = spans[y * 2], b = spans[y * 2 + 1];
        if (a >= b) continue;
        if (a < sx0) sx0 = a;
        if (b > sx1) sx1 = b;
        if (y < sy0) sy0 = y;
        sy1 = y + 1;
    }
    if (sx0 >= sx1) return;
    float c = cosf(ang), sn = sinf(ang), inv = 1.0f / sc, cx = ox + pvx + dx, cy = oy + pvy + dy;
    float lx[4] = { sx0 - pvx, sx1 - pvx, sx1 - pvx, sx0 - pvx }, ly[4] = { sy0 - pvy, sy0 - pvy, sy1 - pvy, sy1 - pvy };
    float mnx = 1e9f, mxx = -1e9f, mny = 1e9f, mxy = -1e9f;
    for (int k = 0; k < 4; k++) {
        float X = cx + (lx[k] * c - ly[k] * sn) * sc, Y = cy + (lx[k] * sn + ly[k] * c) * sc;
        if (X < mnx) mnx = X;
        if (X > mxx) mxx = X;
        if (Y < mny) mny = Y;
        if (Y > mxy) mxy = Y;
    }
    int xa = (int)mnx - 1, xb = (int)mxx + 2, ya = (int)mny - 1, yb = (int)mxy + 2;
    if (xa < 0) xa = 0;
    if (ya < 0) ya = 0;
    if (xb > SW) xb = SW;
    if (yb > SH) yb = SH;
    if (xa >= xb || ya >= yb) return;
    GunArg ga = { frame, xa, xb, c, sn, inv, cx, cy, pvx, pvy };
    par_rows(gun_xf_rows, ya, yb, &ga);
}

/* The recoil (0.60). t = seconds since the shot. The slide cycling is in the frames; this is the whole gun in the hand: it is driven back
   toward the player along the barrel and the muzzle flips up about the grip, fast (0.03 s), then the wrist brings it back down with a small
   overshoot and a settle (about 0.4 s). Returns the offset, the turn (clockwise = muzzle up) and the scale. */
#define REC_T 0.42f
#define REC_PVX 186.0f         /* the hand: where the grip meets the bottom of the picture (sprite coordinates) */
#define REC_PVY 330.0f
static int recoil_xf(float t, float *dx, float *dy, float *ang, float *sc) {
    if (t < 0 || t >= REC_T) return 0;
    float f;
    if (t < 0.03f) { float e = t / 0.03f; f = 1 - (1 - e) * (1 - e); }     /* the kick: fast out */
    else { float u = t - 0.03f; f = expf(-8.5f * u) * cosf(6.2f * u) ; }    /* back down, a small overshoot below rest, settling */
    *dx = 15.0f * f; *dy = 13.0f * f; *ang = 0.16f * f; *sc = 1 + 0.03f * f;
    return 1;
}

/* 1911 held on the right, muzzle toward the aim dot; the grip runs off the bottom edge. */
/* The finished GROUND as seen from an eye higher (or lower) by jh metres (call it before anything stands on it): a ground point keeps its
   distance, so row y takes what was drawn at HOR + (y - HOR) / k, k = (EYE + jh) / EYE. Rows above the horizon stay. Works on whole rows, so the rotated build is the same. */
static void hop_view(float jh) {
    float k = (EYE + jh) / EYE;
    if (fabsf(k - 1) < 0.004f) return;
    #define PROW(y) ((Uint8 *)buf->pixels + (flip ? H - 1 - (y) : (y)) * buf->pitch)
    if (k > 1) {
        for (int y = H - 1; y > HOR; y--) { int sy = HOR + (int)((y - HOR) / k); if (sy != y) memcpy(PROW(y), PROW(sy), W * 4); }
    } else if (g.over > 0) {
        for (int y = HOR + 1; y < H; y++) { int sy = HOR + (int)((y - HOR) / k + 0.5f); if (sy > H - 1) sy = H - 1; if (sy != y) memcpy(PROW(y), PROW(sy), W * 4); }
    } else {
        /* 1.30: the ground that would come from below the picture is mirrored from its bottom rows (repeating the last row drew
           vertical stripes in a deep landing). Read from a copy, as a mirrored row may already have been written over. */
        static Uint32 gc[H - HOR][W];
        for (int y = HOR + 1; y < H; y++) memcpy(gc[y - HOR], PROW(y), W * 4);
        for (int y = HOR + 1; y < H; y++) {
            int sy = HOR + (int)((y - HOR) / k + 0.5f);
            if (sy > H - 1) sy = 2 * H - 1 - sy;
            memcpy(PROW(y), gc[(sy < HOR + 1 ? HOR + 1 : sy) - HOR], W * 4);
        }
    }
    #undef PROW
}

/* ---- 0.52: the empty pistol is thrown away. Frame 6 (slide locked back) with a rounded butt (the grip normally runs off the bottom edge,
   so a spinning copy would show a flat cut) is drawn rotated and scaled by an inverse map, so it tumbles up and away into the dark. ---- */
#define TOSS_PX 190.0f         /* pivot in the sprite (about the middle of the visible gun) */
#define TOSS_PY 264.0f
static Uint16 *toss_px, *toss_sg;
/* the image being thrown: pixels, size, pivot, half extents round the pivot, size on screen relative to the held gun */
static struct { const Uint16 *px; int w, h; float px0, py0, x0, x1, y0, y1; } tg;
#define SG_PX 188.9f
#define SG_PY 200.7f
#define SG_REST_X 201.9f
#define SG_REST_Y 230.9f
#define SG_K 1.65f       /* the whole-gun frame is drawn from farther away (a little under true size, or it looms) */
static void build_toss(void) {
    if (!pis_ok) return;
    toss_px = malloc((size_t)art->w * art->h * 2);
    if (!toss_px) return;
    memcpy(toss_px, art->px[6], (size_t)art->w * art->h * 2);
    const int y0 = art->h - 30;
    for (int y = y0; y < art->h; y++) {
        int a = art->span[6][y * 2], b = art->span[6][y * 2 + 1];
        if (a >= b) continue;
        float t = (y - y0 + 0.5f) / 30.0f, f = sqrtf(1 - t * t), c = (a + b) * 0.5f, hw = (b - a) * 0.5f * f;
        for (int x = a; x < b; x++) {
            Uint16 *q = &toss_px[y * art->w + x];
            if (x < c - hw || x > c + hw) { *q = 0xF81F; continue; }
            int sh = 256 - (int)(110 * t * t);                       /* the rounded end turns away from the light */
            int r = ((*q >> 11) & 31) * sh >> 8, gg = ((*q >> 5) & 63) * sh >> 8, bb = (*q & 31) * sh >> 8;
            *q = (Uint16)((r << 11) | (gg << 5) | bb);
            if (*q == 0xF81F) *q ^= 1;
        }
    }
}

/* Draws toss_px with its pivot at (cx, cy), turned by ang (radians, clockwise on screen), scaled by sc, darkened by dark/256.
   Small sizes take four samples per pixel so the shrinking gun does not sparkle. */
static void toss_draw(float cx, float cy, float ang, float sc, float sq, int dark) {
    if (g.twpn == 1 && toss_sg) { tg.px = toss_sg; tg.w = art_s.w; tg.h = art_s.h; tg.px0 = SG_PX; tg.py0 = SG_PY; tg.x0 = -175; tg.x1 = 120; tg.y0 = -95; tg.y1 = 105; sc *= SG_K; }
    else if (g.twpn == 2) { tg.px = art_k.px[6]; tg.w = art_k.w; tg.h = art_k.h; tg.px0 = TOSS_PX; tg.py0 = TOSS_PY; tg.x0 = -150; tg.x1 = 110; tg.y0 = -170; tg.y1 = 160; }
    else { tg.px = toss_px; tg.w = art_p.w; tg.h = art_p.h; tg.px0 = TOSS_PX; tg.py0 = TOSS_PY; tg.x0 = -94; tg.x1 = 93; tg.y0 = -135; tg.y1 = 123; }
    if (!tg.px || sc < 0.03f) return;
    if (hard) dark = 150 + (dark * 106 >> 8);        /* 0.82: the thrown gun is dark too */
    float c = cosf(ang), sn = sinf(ang), inv = 1.0f / sc;
    float lx[4] = { tg.x0, tg.x1, tg.x1, tg.x0 }, ly[4] = { tg.y0, tg.y0, tg.y1, tg.y1 };       /* the visible part of the frame, round the pivot */
    float mnx = 1e9f, mxx = -1e9f, mny = 1e9f, mxy = -1e9f;
    for (int k = 0; k < 4; k++) {
        float X = cx + (lx[k] * c - ly[k] * sn) * sc, Y = cy + (lx[k] * sn + ly[k] * c) * sc * sq;
        if (X < mnx) mnx = X;
        if (X > mxx) mxx = X;
        if (Y < mny) mny = Y;
        if (Y > mxy) mxy = Y;
    }
    int xa = (int)mnx - 1, xb = (int)mxx + 2, ya = (int)mny - 1, yb = (int)mxy + 2;
    if (xa < 0) xa = 0;
    if (ya < 0) ya = 0;
    if (xb > SW) xb = SW;
    if (yb > SH) yb = SH;
    if (xa >= xb || ya >= yb) return;
    int fine = sc * sq < 0.75f;
    float du = c * inv, dv = -sn * inv;
    float ox[4] = { -0.25f, 0.25f, -0.25f, 0.25f }, oy[4] = { -0.25f, -0.25f, 0.25f, 0.25f }, tu[4], tv[4];
    for (int k = 0; k < 4; k++) { tu[k] = (ox[k] * c + oy[k] / sq * sn) * inv; tv[k] = (-ox[k] * sn + oy[k] / sq * c) * inv; }
    for (int y = ya; y < yb; y++) {
        float dx = xa + 0.5f - cx, dy = (y + 0.5f - cy) / sq;
        float u = tg.px0 + (dx * c + dy * sn) * inv, v = tg.py0 + (-dx * sn + dy * c) * inv;
        for (int x = xa; x < xb; x++, u += du, v += dv) {
            if (!fine) {
                if (u < 0 || v < 0 || u >= tg.w || v >= tg.h) continue;
                unsigned px = tg.px[(int)v * tg.w + (int)u];
                if (px == 0xF81F) continue;
                Uint32 col = X565(px);
                *pxp(x, y) = dark ? scale3(col, 256 - dark) : col;
            } else {
                int n = 0, r = 0, gg = 0, b = 0;
                for (int k = 0; k < 4; k++) {
                    float uu = u + tu[k], vv = v + tv[k];
                    if (uu < 0 || vv < 0 || uu >= tg.w || vv >= tg.h) continue;
                    unsigned px = tg.px[(int)vv * tg.w + (int)uu];
                    if (px == 0xF81F) continue;
                    n++; r += (px >> 11) & 31; gg += (px >> 5) & 63; b += px & 31;
                }
                if (!n) continue;
                Uint32 col = (Uint32)(((r * 8 / n) << 16) | ((gg * 4 / n) << 8) | (b * 8 / n));
                if (dark) col = scale3(col, 256 - dark);
                if (n == 4) *pxp(x, y) = col; else mixpx(pxp(x, y), col, n * 64);
            }
        }
    }
}

/* The throw (0.68): a quick pull in and down (0-0.2 s), then the pistol is tossed to the right. It does not spin: it turns once onto its
   side on the way down, bounces, and lies on the ground, where the run carries the player past it. */
static void toss_anim(void) {
    if (!pis_ok || !(g.twpn == 1 ? toss_sg != NULL : toss_px != NULL)) return;
    float t = g.toss;
    int hopdy = (int)(hop_h() * 70);
    int cx, cy;
    gun_carry(g.twpn, &cx, &cy);
    float px0 = SW - art_p.w + 16 + cx + (g.twpn == 1 ? SG_REST_X : TOSS_PX), py0 = SH - art_p.h + 64 + cy + hopdy + (g.twpn == 1 ? SG_REST_Y : TOSS_PY);   /* where the gun was resting */
    const float WIND = 0.20f, LIE = 1.40f, FLAT = 0.50f, LEN = 0.45f;      /* lying: angle, height squash, drawn length in metres (a little large, to read) */
    if (t < WIND) {                                            /* wind-up: in towards the middle and down, muzzle tipping up */
        float e = smooth01(t / WIND);
        toss_draw(px0 - 40 * e, py0 + 36 * e, -0.35f * e, 1, 1, 0);
        return;
    }
    float z = g.tu - g.dist;                                   /* the landing spot is fixed to the ground and comes closer */
    if (z < 1.2f) return;
    float gx = SW / 2 + F * (g.tx - g.camx) / z, gy = SHOR + eyeh * F / z, gs = LEN * F / z / 190.0f;
    if (t < TOSS_LAND) {
        float e = (t - WIND) / (TOSS_LAND - WIND);
        float cx = px0 - 40 + (gx - px0 + 40) * e, cy = py0 + 36 + (gy - py0 - 36) * e * e - 130 * sinf(3.14159f * e);
        float r = smooth01(e);
        toss_draw(cx, cy, -0.35f + (LIE + 0.35f) * r, 1 + (gs - 1) * (e * (2 - e)), 1 + (FLAT - 1) * r, (int)(60 * r));
        return;
    }
    float since = t - TOSS_LAND, hopz = since < 0.16f ? sinf(since / 0.16f * 3.14159f) * 0.07f : 0;   /* one small bounce */
    int rx = (int)(gs * 120), ry = (int)(gs * 34);             /* contact shadow */
    for (int y = -ry; y <= ry; y++)
        for (int x = -rx; x <= rx; x++) {
            int sx = (int)gx + x, sy = (int)gy + y;
            float d = (float)x * x / (rx * rx + 1) + (float)y * y / (ry * ry + 1);
            if (d < 1 && sx >= 0 && sx < SW && sy >= 0 && sy < SH) *pxp(sx, sy) = scale3(*pxp(sx, sy), 256 - (int)(120 * (1 - d)));
        }
    toss_draw(gx, gy - hopz * F / z, LIE, gs, FLAT, 60);
}

/* The check (0.60): before the empty pistol is thrown the player looks at it. The slide is already locked back from the last shot; the pistol
   tilts up (as in a reload), the magazine comes out and is held up close and turned to look into it, goes back in, the pistol comes down
   with the slide still back, and then it is thrown (see update()). CHK_T is the whole check; the frames are the reload frames. */
#define CHK_T 1.34f
/* 0.86: the reload, in seconds from the press. The empty magazine is ejected and falls away, then a loaded one is brought up and
   pushed in, then the gun tilts back and the locked-back slide is let go. */
#define RELOAD_T 2.25f          /* the whole reload (0.9 s before) */
#define RL_EJECT 0.40f          /* the empty magazine starts out of the grip */
#define RL_DROP 0.62f           /* clear of the grip: from here it falls */
#define RL_NEW 1.00f            /* the loaded magazine comes up from below */
#define RL_LINE 1.35f           /* lined up under the grip */
#define RL_SEAT 1.62f           /* home */
#define RL_TILT 1.80f           /* the gun tilts back */
#define RL_RELEASE 2.02f        /* the slide goes forward */
#define MAGIN_AT (RL_SEAT - 0.13f)      /* the seat click is 0.13 s into the file */
#define SK_RACK_AT (RL_RELEASE - 0.47f) /* the Skorpion slide goes home about 0.47 s into its file */
#define RACK_AT (RL_RELEASE - 0.35f)    /* the slide release is 0.35 s into the file */
#define MAG_AXIS_X -1166.0f     /* screen travel (px) per metre the magazine is pulled out (`pistol_render.py X 2 --axis`) */
#define MAG_AXIS_Y 512.0f
#define SK_MAG_AXIS_X -1171.0f  /* 1.49: the Skorpion's own (`skorpion_render.py X 2 --axis`): straight out of its well, ahead of the guard */
#define SK_MAG_AXIS_Y 240.0f
#define SK_MAG_PVX 135.0f       /* 1.49: middle of the seated Skorpion magazine in its frames 13 and 14 */
#define SK_MAG_PVY 146.0f
#define MAG_OUT 0.12f           /* metres out when it is clear of the grip */
#define MAG_PVX 177.0f          /* middle of the seated magazine in frames 13 and 14 (it turns about this) */
#define MAG_PVY 256.0f
#define CK_IN_AT 0.88f          /* 0.62: the same when the magazine goes back in after the check (CK_LOOK1 + 0.02 s) */
#define CK_LOOK0 0.26f         /* the magazine is clear: from here it is held up */
#define CK_LOOK1 0.86f         /* and from here it goes back in */
static int chk_frame(float t) {
    return t < 0.14f ? 7 : t < CK_LOOK0 ? 4 : t < CK_LOOK1 ? 8 : t < CK_LOOK1 + 0.12f ? 4 : t < CK_LOOK1 + 0.20f ? 5 : t < CK_LOOK1 + 0.36f ? 7 : 6;
}

/* 0.91: the lupara. Reload: tip up, break open, both empties fly out, two new shells go in, snap shut.
   Dry with nothing spare: break open, shells out, snap shut, throw. */
#define SG_RELOAD_T 3.00f
#define SG_OPEN 0.45f
#define SG_EJECT 0.65f
#define SG_NEW 1.45f
#define SG_SEAT 2.15f
#define SG_SHUT 2.55f
#define SG_CHK_T 1.75f
#define SG_PULL (SG_EJECT - 0.05f)     /* 1.06: the empties start to slide out */
#define SG_SLIDE_T 0.16f               /* and are clear of the chambers this much later */
#define SG_ALIGN 1.90f                 /* the new pair is lined up behind the chambers, then pushed in until SG_SEAT */
#define SG_SLIDE 56.0f                 /* px along the barrel from seated to clear (the hull is about 49 px long on screen) */
#define SG_AX 0.976f                   /* screen direction out of the chambers, along the open barrels */
#define SG_AY -0.217f
/* 1.06: shell k (0 left, 1 right) `out` px out of its chamber plus (ox, oy), drawn from frame 7 (the left shell, seated). What is
   still inside the barrel is hidden: a pixel shows if it is on the outer side of the chamber mouth, or within the mouth's
   opening. M = mouth centre, A and B = its half axes in sprite pixels (frame 5 pose, `shotgun_render.py`). */
static void sg_shell(int k, int x, int y, float out, float ox, float oy) {
    static const float M[2][2] = { {224.5f, 167.4f}, {254.4f, 179.7f} };
    const float Ax = 13.0f, Ay = 5.4f, Bx = 2.4f, By = -14.85f, inv = 1.0f / (Ax * By - Bx * Ay);
    int dx = (int)lroundf(out * SG_AX + ox + (M[k][0] - M[0][0])), dy = (int)lroundf(out * SG_AY + oy + (M[k][1] - M[0][1]));
    const Uint16 *src = art->px[7], *spans = art->span[7];
    const float *mz = art->muz[7];
    for (int sy = 0; sy < art->h; sy++) {
        int gy = sy + dy, yy = y + gy;
        if (yy < 0 || yy >= SH) continue;
        for (int sx = spans[sy * 2]; sx < spans[sy * 2 + 1]; sx++) {
            unsigned c = src[sy * art->w + sx];
            int gx = sx + dx, xx = x + gx;
            if (c == 0xF81F || xx < 0 || xx >= SW) continue;
            float qx = gx + 0.5f - M[k][0], qy = gy + 0.5f - M[k][1];
            if (qx * SG_AX + qy * SG_AY < 0) {
                float a = (qx * By - qy * Bx) * inv, b = (Ax * qy - Ay * qx) * inv;
                if (a * a + b * b > 1) continue;
            }
            float back = -((sx - mz[0]) * mz[2] + (sy - mz[1]) * mz[3]), off = -(sx - mz[0]) * mz[3] + (sy - mz[1]) * mz[2];
            *pxp(xx, yy) = gun_shade(X565(c), back, off, xx, yy);
        }
    }
}
/* 0.92: faint powder smoke out of the chambers (and a wisp from the muzzles) once the barrels are broken open. t = time since the
   reload or the dry check began; puffs are born until `until`. */
static void breech_smoke(float t, float until, int x, int y) {
    static const float P[2][2][2] = { { {204, 187}, {244, 197} }, { {224, 167}, {254, 180} } };   /* half open, open (`shotgun_render.py`) */
    for (int k = 0; k < 16; k++) for (int c = 0; c < 3; c++) {
        float born = SG_OPEN - 0.14f + k * 0.055f + c * 0.018f, a = t - born;
        if (born > until || a < 0 || a > 1.1f) continue;
        int open = born >= SG_OPEN;
        float sx = c < 2 ? P[open][c][0] : art->muz[open ? 4 : 3][0], sy = c < 2 ? P[open][c][1] : art->muz[open ? 4 : 3][1];
        unsigned q = hashu(g.fseed * 41 + (unsigned)(k * 3 + c));
        float f = a / 1.1f, side = (q & 255) / 127.5f - 1;
        float px = x + sx + 10 * a + side * (2 + 10 * a) + sinf(a * 5.5f + k * 0.7f + c * 2) * 7 * a;
        float py = y + sy - 4 - (44 * a + 16 * a * a);
        int r = 4 + (int)(15 * f) + (int)((q >> 8) & 3);
        int al = (int)((c < 2 ? 122 : 76) * (1 - f) * (1 - f * 0.4f) * (a < 0.08f ? a / 0.08f : 1) * (k > 9 ? (16 - k) / 7.0f : 1));
        blob((int)px, (int)py, r, r, rgb(150, 154, 170), al, 0);
    }
}

static void shotgun(int x, int y) {
    int fr = 2 - (g.mag > 2 ? 2 : g.mag), shell = 0, xf = 0, chk = g.chk > 0 && g.reload <= 0, ej = 0;
    float t = 0, dx = 0, dy = 0, ang = 0, sc = 1;
    if (g.reload > 0) {
        t = SG_RELOAD_T - g.reload;
        fr = t < 0.20f ? 2 : t < SG_OPEN ? 3 : t < SG_PULL ? 4 : t < SG_SEAT ? 5 : t < SG_SHUT - 0.14f ? 4 : t < SG_SHUT ? 3 : 0;
        ej = 1;
        shell = t >= SG_NEW && t < SG_SEAT;
        if (t >= SG_SHUT && t < SG_SHUT + 0.14f) y += (int)(9 * sinf((t - SG_SHUT) / 0.14f * 3.14159f));   /* the snap */
    } else if (chk) {
        t = g.chk;
        fr = t < 0.20f ? 2 : t < SG_OPEN ? 3 : t < SG_PULL ? 4 : t < 1.40f ? 5 : t < 1.55f ? 9 : 2;            /* 1.07: closed again with empty chambers */
        ej = 1;
    } else xf = sg_recoil(g.since, &dx, &dy, &ang, &sc);
    const float *mz = art->muz[fr];
    float mxf = x + mz[0], myf = y + mz[1], mdx = mz[2], mdy = mz[3];
    if (xf) sg_muzzle(mz, (float)x, (float)y, g.since, &mxf, &myf, &mdx, &mdy);
    int mx = (int)(mxf + 0.5f), my = (int)(myf + 0.5f), fl = g.reload <= 0 && !chk && g.since < 1.0f;
    shot_new(x, y);
    if (fl && shotfx.brl) {                                      /* 0.93: the flash leaves the barrel that fired, leaning a little outward */
        const float *bz = SG_BRL[shotfx.brl > 0];
        mxf = x + bz[0]; myf = y + bz[1]; mdx = bz[2]; mdy = bz[3];
        if (xf) sg_muzzle(bz, (float)x, (float)y, g.since, &mxf, &myf, &mdx, &mdy);
        float lean = 0.14f * shotfx.brl, c = cosf(lean), sn = sinf(lean), ux = mdx;
        mdx = ux * c - mdy * sn; mdy = ux * sn + mdy * c;
        mx = (int)(mxf + 0.5f); my = (int)(myf + 0.5f);
    }
    if (fl) flash_burst(mx, my, mdx, mdy);
    if (xf) gun_xf(fr, (float)x, (float)y, 230, 330, dx, dy, ang, sc); else pistol_sprite(fr, x, y);
    if (shell) {                                              /* 1.06: in from the right, line up behind the chambers, push home */
        float out = SG_SLIDE, ox = 0, oy = 0;
        if (t < SG_ALIGN) {
            float e = 1 - smooth01((t - SG_NEW) / (SG_ALIGN - SG_NEW));
            ox = 180 * e; oy = 80 * e * e - 30 * sinf(e * 3.14159f);
        } else out = SG_SLIDE * (1 - smooth01((t - SG_ALIGN) / (SG_SEAT - SG_ALIGN)));
        for (int k = 0; k < 2; k++) sg_shell(k, x, y, out, ox, oy);
    }
    if (ej && t >= SG_PULL) {                                 /* the empties: slide straight back out, then fly off to the right */
        float u = t - SG_PULL, a = u - SG_SLIDE_T;
        if (a < 0) {
            float e = u / SG_SLIDE_T;
            for (int k = 0; k < 2; k++) sg_shell(k, x, y, SG_SLIDE * e * e, 0, 0);
        } else if (a < 0.6f) for (int k = 0; k < 2; k++)      /* turning about its own middle (200, 173) */
            gun_xf(7, (float)x, (float)y, 200, 173, SG_SLIDE * SG_AX + k * 30 + (430 + 70 * k) * a,
                   SG_SLIDE * SG_AY + k * 12 - (340 - 70 * k) * a + 750 * a * a, (8.0f + 3 * k) * a, 1 + 0.25f * a);
    }
    if (fl) flash_after(mx, my, mdx, mdy, x, y, fr);
    shot_fx();
    if (ej) breech_smoke(t, chk ? 1.05f : 1.45f, x, y);
}

static void pistol(void) {
    if (g.toss > 0) toss_anim();                              /* the thrown gun flies, then lies there, also after the other one is drawn */
    if (!g.gun) return;                                       /* empty-handed until the first crate */
    int hopdy = (int)lroundf(hop_gun());                      /* 1.30: its own weight through the jump */
    int rise = hopdy + (g.draw > 0 ? (int)(g.draw / 0.45f * g.draw / 0.45f * (pis_ok ? art->h : 300)) : 0);   /* the pistol comes up from below */
    float lag = g.stg - 0.07f;                                /* 1.23: in a stagger the arm trails the body and drops */
    int cx, cy;
    gun_carry(g.wpn, &cx, &cy);                               /* 1.25: it has weight of its own */
    int gx = cx + (int)(60 * stg_lean(lag) * g.stg_dir), gy = cy + (int)(55 * stg_dip(lag) + 14 * stg_step());
    if (gx < -14) gx = -14;                                   /* further left would show where the arm is cut off */
    rise += gy;
    art = g.wpn == 1 ? &art_s : g.wpn == 2 && sk_ok ? &art_k : &art_p;
    if (pis_ok && g.wpn == 1 && sg_ok) { shotgun(SW - art->w + 16 + gx, SH - art->h + 64 + rise); return; }
    if (pis_ok) {
        int fr = g.mag == 0 ? 6 : 0;                         /* empty: slide stays back */
        int x = SW - art->w + 16 + gx;
        int y = SH - art->h + 64 + rise;
        float tdx = 0, tdy = 0, tang = 0, tsc = 1, pvx = REC_PVX, pvy = REC_PVY;   /* a turned or moved draw (recoil, looking at the magazine) */
        int xf = 0, chk = g.chk > 0 && g.reload <= 0;
        int mag_fr = 0;                                      /* 0.86: a magazine drawn apart from the gun, behind it */
        float mag_dx = 0, mag_dy = 0, mag_ang = 0;
        int sk = art == &art_k;                              /* 1.49: its magazine has its own path and pivot */
        if (g.reload > 0) {
            float t = RELOAD_T - g.reload;
            fr = t < 0.10f ? 6 : t < 0.22f ? 7 : t < RL_TILT ? 12 : t < RL_TILT + 0.12f ? 7 : t < RL_RELEASE ? 6 : t < RL_RELEASE + 0.09f ? 3 : 0;
            y -= (int)(80 * smooth01((t - 0.10f) / 0.30f) * (1 - smooth01((t - (RL_SEAT + 0.04f)) / 0.18f)));   /* lifted, so the magazine is on screen */
            if (t >= RL_SEAT && t < RL_SEAT + 0.10f) y -= (int)(7 * sinf((t - RL_SEAT) / 0.10f * 3.14159f));     /* the push home */
            if (t >= RL_TILT + 0.12f && t < RL_RELEASE) x += (int)(8 * sinf((t - RL_TILT - 0.12f) / (RL_RELEASE - RL_TILT - 0.12f) * 3.14159f));   /* tug on the slide */
            float d = 0;                                     /* metres out of the grip */
            if (fr == 12) {
                if (t < RL_DROP) {                           /* the empty one: seated, then slides out, faster and faster */
                    float e = fminf(fmaxf((t - RL_EJECT) / (RL_DROP - RL_EJECT), 0), 1);
                    mag_fr = 13; d = MAG_OUT * e * e;
                } else if (t < RL_NEW) {                     /* and falls, turning */
                    float u = t - RL_DROP;
                    mag_fr = 13; d = MAG_OUT;
                    mag_dx = -(sk ? 420 : 260) * u; mag_dy = 220 * u + 1900 * u * u; mag_ang = -3.5f * u;
                } else if (t < RL_LINE) {                    /* the loaded one comes up into line */
                    float e = 1 - smooth01((t - RL_NEW) / (RL_LINE - RL_NEW));
                    mag_fr = 14; d = MAG_OUT;
                    mag_dx = -60 * e; mag_dy = 240 * e; mag_ang = -0.5f * e;
                } else {                                     /* and goes in: a steady slide, then a firm push */
                    float a1 = smooth01((t - RL_LINE) / (RL_SEAT - 0.08f - RL_LINE)), a2 = fminf(fmaxf((t - (RL_SEAT - 0.08f)) / 0.08f, 0), 1);
                    mag_fr = 14; d = MAG_OUT + (0.03f - MAG_OUT) * a1 - 0.03f * a2;
                }
                mag_dx += (sk ? SK_MAG_AXIS_X : MAG_AXIS_X) * d; mag_dy += (sk ? SK_MAG_AXIS_Y : MAG_AXIS_Y) * d;
            }
        } else if (chk) {                                    /* 0.60: the check of the empty magazine */
            float t = g.chk;
            fr = chk_frame(t);
            y += (int)(sinf(fminf(t / 1.2f, 1.0f) * 3.14159f) * 8);
            float look = smooth01((t - CK_LOOK0) / 0.14f) * (1 - smooth01((t - (CK_LOOK1 - 0.10f)) / 0.10f));   /* brought up close to the eyes and back */
            if (look > 0.001f) {
                xf = 1; pvx = 190; pvy = 215;
                tsc = 1 + 0.10f * look; tdy = -10 * look; tdx = -8 * look;
                tang = 0.07f * look * sinf((t - CK_LOOK0) * 10.0f);   /* turned this way and that to look into it */
            }
        } else {
            if (g.kick > 0.09f) fr = 1;
            else if (g.kick > 0.05f) fr = 2;
            else if (g.kick > 0) fr = 3;
            xf = recoil_xf(g.since, &tdx, &tdy, &tang, &tsc);   /* 0.60: the whole gun kicks back and the muzzle flips up */
        }
        const float *mz = art->muz[fr];                          /* the muzzle of this frame (the gun moves in recoil) */
        float mxf = x + mz[0], myf = y + mz[1], mdx = mz[2], mdy = mz[3];
        if (xf) {                                            /* the muzzle goes with the turned gun, so the flash stays on the barrel */
            float c = cosf(tang), sn = sinf(tang), rx = mz[0] - pvx, ry = mz[1] - pvy;
            mxf = x + pvx + tdx + (rx * c - ry * sn) * tsc; myf = y + pvy + tdy + (rx * sn + ry * c) * tsc;
            mdx = mz[2] * c - mz[3] * sn; mdy = mz[2] * sn + mz[3] * c;
        }
        int mx = (int)(mxf + 0.5f), my = (int)(myf + 0.5f), fl = g.reload <= 0 && !chk && g.since < 1.0f;
        shot_new(x, y);
        if (fl) flash_burst(mx, my, mdx, mdy);               /* behind the gun, so slide and barrel cover what is behind them */
        if (mag_fr) {
            if (mag_ang != 0) gun_xf(mag_fr, (float)x, (float)y, sk ? SK_MAG_PVX : MAG_PVX, sk ? SK_MAG_PVY : MAG_PVY, mag_dx, mag_dy, mag_ang, 1);
            else pistol_sprite(mag_fr, x + (int)mag_dx, y + (int)mag_dy);
        }
        if (xf) gun_xf(fr, (float)x, (float)y, pvx, pvy, tdx, tdy, tang, tsc); else pistol_sprite(fr, x, y);
        if (fl) flash_after(mx, my, mdx, mdy, x, y, fr);
        shot_fx();
        return;
    }
    int y = 350 + (int)(sinf(g.time * 9) * 5) + (int)(g.kick * 220) + rise;
    if (g.reload > 0) y += (int)(sinf(g.reload / (g.wpn == 1 ? SG_RELOAD_T : RELOAD_T) * 3.14159f) * 120);
    if (g.kick > 0.07f) {
        rect(296, y - 46, 48, 40, rgb(255, 170, 50));
        rect(308, y - 62, 24, 62, rgb(255, 235, 150));
    }
    rect(298, y, 44, 70, rgb(70, 72, 78));       /* slide */
    rect(304, y, 32, 70, rgb(96, 100, 108));
    rect(316, y - 8, 8, 10, rgb(40, 40, 44));    /* front sight */
    rect(292, y + 70, 56, 30, rgb(45, 46, 50));  /* frame */
    rect(300, y + 100, 40, SH, rgb(32, 30, 30));  /* grip */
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

/* 1.36: as out_of_wall(), for a new zombie: a random place inside the path, not all of them on its two edges */
static float into_path(float x) {
    if (out_of_wall(x) == x) return x;
    return floorf(x / LANE + 0.5f) * LANE + rnd(-1.6f, 1.6f);
}

/* Would a zombie starting at (x, z) walk into a trunk before it reaches the player? */
static int trunk_in_way(float x, float z, float v) {
    float start = g.dist + z, end = start - 1.3f * v * z / (SPEED + v) - 0.5f;
    for (int c = (int)floorf(end / PCELL) - 1; c <= (int)floorf(start / PCELL) + 1; c++) {
        float u, tx; unsigned h;
        if (path_tree(c, &u, &tx, &h) && u > end && u < start + 0.5f && fabsf(tx - x) < (path_rad(h) > 0.7f ? path_rad(h) : 0.7f) + 0.2f) return 1;
    }
    return 0;
}

/* 1.18: trunks and gravestones that zombies walk around. Positions are the ones world() draws. */
typedef struct { float u, x, r; int found; } Solid;
#define ZBODY 0.35f
static void solid_try(Solid *s, float x, float u, float look, float ou, float ox, float r) {
    r += ZBODY;
    if (fabsf(x - ox) >= r || ou > u + r || ou < u - look - r) return;
    if (!s->found || ou > s->u) { s->u = ou; s->x = ox; s->r = r; s->found = 1; }     /* the first one he would meet */
}
/* The first obstacle in the way of a zombie at (x, u) walking toward smaller u, within `look` metres. */
static Solid solid_ahead(float x, float u, float look) {
    Solid s = {0, 0, 0, 0};
    float lo = u - look - 2.0f, hi = u + 2.0f;
    for (int c = (int)floorf(lo / PCELL) - 1; c <= (int)floorf(hi / PCELL); c++) {     /* trunks in the run area */
        float tu, tx; unsigned h;
        if (path_tree(c, &tu, &tx, &h)) solid_try(&s, x, u, look, tu, tx, path_rad(h));
    }
    for (int c = (int)floorf(lo / TCELL) - 1; fabsf(x) > XLIM && c <= (int)floorf(hi / TCELL); c++) {   /* trees beyond the run area */
        for (int side = 0; side < 2; side++)
            for (int j = 0; j < 2; j++) {
                unsigned h = hashu((unsigned)c * 977 + side * 131 + j * 7919 + 12345);
                float tu = (c + (h >> 8) % 100 * 0.01f) * TCELL, tf = treef(tu), gf = gravef(tu), rest = 1 - tf - gf - pylonf(tu);
                if ((h >> 16) % 100 >= (unsigned)(int)(tf * 55 + gf * 7 + (rest < 0 ? 0 : rest) * 3.0f)) continue;
                solid_try(&s, x, u, look, tu, (side ? 1 : -1) * (XLIM + 1.4f + (h >> 24) * 0.03f + ((h >> 13) % 6 == 0 ? 1.4f : 0)), path_rad(h >> 1));
            }
        for (int j = 0; j < 4; j++) {
            unsigned h = hashu((unsigned)c * 1531 + j * 389 + 99);
            float tu = (c + (h >> 8) % 100 * 0.01f) * TCELL;
            if ((h >> 16) % 100 >= (unsigned)(treef(tu) * 60)) continue;
            solid_try(&s, x, u, look, tu, (j & 1 ? 1 : -1) * (XLIM + 4.0f + (h >> 24) * 0.035f), path_rad(h >> 1));
        }
    }
    for (int c = (int)floorf(lo / HCELL); c <= (int)floorf(hi / HCELL); c++) {
        float tu, tx; unsigned h;
        if (hang_tree(c, &tu, &tx, &h)) solid_try(&s, x, u, look, tu, tx, 0.7f);
    }
    for (int c = (int)floorf(lo / GCELL) - 1; c <= (int)floorf(hi / GCELL); c++) {     /* giant bare trees */
        unsigned h = hashu((unsigned)c * 4099 + 31337);
        float tu = (c + ((h >> 16) % 100) * 0.01f) * GCELL;
        if ((h >> 8) % 100 < (unsigned)(gravef(tu) * 85))
            solid_try(&s, x, u, look, tu, ((h >> 3) & 1 ? 1 : -1) * (XLIM + 1.5f + ((h >> 24) % 40) * 0.1f), 1.1f);
    }
    for (int c = (int)floorf(lo / SCELL) - 1; c <= (int)floorf(hi / SCELL); c++)       /* gravestones */
        for (int j = 0; c >= 0 && j < SSLOT; j++) {
            float su, sx; unsigned h;
            if (stone_slot(c, j, &su, &sx, &h)) solid_try(&s, x, u, look, su, sx, stone_rad(h >> 12));
            int fr, mir; float rad;
            if (coffin_slot(c, j, &su, &sx, &fr, &mir, &rad)) solid_try(&s, x, u, look, su, sx, rad);
        }
    return s;
}

static float first_dist = 0;   /* test hook: first run starts here (--shot N START) */

/* Puts a new zombie between zlo and zhi, beyond the steering limit on either side (1.12). Of up to 8 clear spots, the one
   farthest from the others wins. */
static void place(Zombie *q, float zlo, float zhi) {
    int r = rand() % 100, tp = 0;
    for (int acc = ZT[0].weight; tp < SPR_TYPES - 1 && r >= acc; ) acc += ZT[++tp].weight;     /* pick a look by its weight */
    float v = rnd(ZT[tp].vlo, ZT[tp].vhi), bx = 0, bz = zhi, best = -1e9f;
    const Zombie *mate = NULL;                          /* 1.36: now and then beside another one */
    if (rand() % 100 < PAIR_PCT) {
        const Zombie *o = &g.zed[rand() % ZN];
        if (o != q && o->hp > 0 && o->st == 0 && o->z >= zlo && o->z <= zhi) mate = o;
    }
    for (int t = 0; t < 48; t++) {
        float z = rnd(zlo, zhi), w = fminf(IN_WIDE, fmaxf(IN_MIN, IN_SPREAD * z)), x = g.camx + rnd(-w, w);
        if (mate && t < 8) x = mate->x + (rand() & 1 ? 1.0f : -1.0f) * rnd(0.9f, 1.9f), z = fmaxf(zlo, fminf(zhi, mate->z + rnd(-1.5f, 1.5f)));
        else if (rand() % 100 >= IN_PCT) {              /* beyond the steering limit, on a side that is in view */
            float o = (x > g.camx ? 1.0f : -1.0f) * (XLIM + rnd(ZOUT_LO, ZOUT_HI));
            if (fabsf(o - g.camx) < z * (W / 2) / F) x = o;
        }
        if (fabsf(x) > XLIM - 0.5f && fabsf(x) < XLIM + ZOUT_LO) x = (x > 0 ? 1.0f : -1.0f) * (XLIM - 0.5f - rnd(0, 4.0f));
        x = into_path(x);
        float near = 1e9f;
        int line = 0;
        for (int i = 0; i < ZN; i++) {
            const Zombie *o = &g.zed[i];
            if (o == q || o->hp <= 0) continue;
            float dx = fabsf(o->x - x), dz = fabsf(o->z - z), d = dx + 0.6f * dz;
            if (d < near) near = d;
            if (dz < LINE_Z && fabsf(o->x - g.camx) < LINE_X) line++;
        }
        /* the first spot that is clear is taken: taking the farthest from the others spaced them too evenly */
        float score = fminf(near, 1.0f) - (fabsf(x - g.camx) < LINE_X && line >= LINE_MAX ? 10.0f : 0) - (trunk_in_way(x, z, v) ? 5.0f : 0);
        if (score > best) best = score, bx = x, bz = z;
        if (score >= 1.0f) break;
    }
    memset(q, 0, sizeof *q);
    q->x = bx; q->z = bz; q->hp = 2; q->type = tp; q->v = v;
    q->sz = 1.0f;                       /* 0.98: all zombies are the same height */
    {   /* 0.41: from 2000 m on some zombies hunt; the share and their sideways speed grow with every full cycle */
        int lv = (int)((g.dist + bz) / CYCLE_M);
        if (lv > 0 && rand() % 100 < (lv * 15 + 15 > 60 ? 60 : lv * 15 + 15)) {
            q->hs = (1.3f + 0.4f * lv > 3.2f ? 3.2f : 1.3f + 0.4f * lv) * rnd(0.85f, 1.15f);
            q->v *= 1.0f + (0.06f * lv > 0.3f ? 0.3f : 0.06f * lv);
        }
    }
    q->wob = rnd(0, 6.28f); q->phase = rnd(0, SPR_WALK); q->mir = rand() & 1;
    q->calm = 1; q->al = rnd(ALERT_LO, ALERT_HI);
    q->aim = rand() % 100 < AIM_PCT ? 0 : (q->x > g.camx ? 1.0f : -1.0f) * rnd(AIM_LO, AIM_HI);
}

/* A crate far ahead, away from path trunks. The first one is close, near the player's line and carries the pistol. */
static void box_lane(float z, int first) {
    float x = 0;
    for (int t = 0; t < 10; t++) {
        x = lane_x_at(first ? 0 : 20, g.dist + z, first ? 3.0f : 4.5f);
        if (!trunk_at(x, g.dist + z)) break;
    }
    g.boxx = x;
}
#define SG_CHANCE 30      /* 0.91: percent of crates that hold the lupara */
static void new_box(int first) {
    int roll = rand() % 100;
    g.boxw = sg_ok && roll < SG_CHANCE ? 1 : sk_ok && !first && roll < SG_CHANCE + SK_CHANCE ? 2 : 0;
    float z = first ? 40 : BOX_FAR + rnd(0, 20);
    g.boxpend = 0;
    if (!first) { z += rnd(BOX_GAP_LO, BOX_GAP_HI); g.boxpend = z > BOX_VIS; }     /* 0.54: crates are scarce: a long gap first, the lane is picked when it is near enough to see */
    box_lane(z, first);
    g.boxz = z; g.boxside = rand() & 1 ? 1 : -1;
}

/* place(), and in the graveyard now and then the zombie starts buried in a new grave far ahead. */
static void spawn(Zombie *q, float zlo, float zhi) {
    place(q, zlo, zhi);
    int dug = 0, me = (int)(q - g.zed);                     /* at most 4 are buried or rising at once, so the others keep coming */
    for (int i = 0; i < ZN; i++) if (g.zed[i].hp > 0 && g.zed[i].st && &g.zed[i] != q) dug++;
    if (dug >= 4 || !rise_ok || !stones_ok || sc_n < 2 || q->z < 30 || gravef(g.dist + q->z) < 0.9f || rand() % 100 >= 45) return;
    /* 1.32: the grave goes where the stones leave room: in one of their columns, half way between two rows, where no coffin lies */
    int c = (int)floorf((g.dist + q->z) / SCELL + 0.5f), k = (int)floorf((fabsf(q->x) - 2.3f) / 2.6f + 0.5f);
    k = k < 0 ? 0 : k > 6 ? 6 : k;
    int j = k * 2 + (q->x > 0), fr, mir; float u, x, rad;
    if (coffin_slot(c, j, &u, &x, &fr, &mir, &rad)) return;
    u = c * SCELL; x = (j & 1 ? 1 : -1) * (2.3f + k * 2.6f);
    for (int i = 0; i < GVN; i++) if (gv[i].on && fabsf(gv[i].u - u) < 1.0f && fabsf(gv[i].x - x) < 3.0f) return;
    if (gv[gvi].on && gv[gvi].u - g.dist > 0) return;       /* the ring is full */
    q->x = x; q->z = u - g.dist;
    q->st = 1; q->calm = 0; q->gn = gvi; q->var = rand() & 1;
    q->trig = rnd(25, 29);                                  /* RISE_T 4.0 s and the crawl: it stands 6-10 m ahead */
    gv[gvi].u = u; gv[gvi].x = x; gv[gvi].id = rand() & 0xFFFF; gv[gvi].on = 1;
    gv[gvi].zi = me; gv[gvi].var = q->var; gv[gvi].mir = q->mir; gv[gvi].type = q->type; gv[gvi].dead = gv[gvi].gib = 0;
    gv[gvi].box = rand() % 3 != 0;                          /* two in three lie in a casket */
    if (gv[gvi].box) { q->box = 1; q->trig = rnd(19, 22); }
    gv[gvi].trig = q->trig;
    gvi = (gvi + 1) % GVN;
}
/* 1.32: one step of getting up. A casket riser ends beside its casket, a ground riser crawls a little way toward the player. */
static void rise_step(Zombie *q, float dt) {
    static const float OUT_X[2] = {-0.67f, -0.35f}, OUT_Z[2] = {0.47f, 0.74f};    /* tools/rise_render.py, casket_keys() */
    float p;
    q->rt += dt * (q->box ? RISE_T / BOX_T : 1.0f);
    rise_cut(q, &p);
    if (!q->box && p > 0.3f && p < 0.75f) q->z -= CRAWL_M * dt / (0.45f * (RISE_T - RISE_BODY));
    if (q->rt < RISE_T) return;
    if (q->box) { q->x += q->mir ? -OUT_X[q->var] : OUT_X[q->var]; q->z -= OUT_Z[q->var]; q->box = 0; }
    q->st = 0;
}

static void respawn(Zombie *q);
static void zgroan(const Zombie *q, float pitch, float minvol);
/* ---- 0.89: Hardcore intro. Wake in the dark field; the flashlight fails, is shaken, flickers and comes on with zombies in front;
   then a scripted run that weaves between them. It plays in the real game world, so the run goes on from the last frame. ---- */
#define HI_RAISE 1.7f    /* the flashlight is brought up */
#define HI_SHAKE 3.1f
#define HI_FLICK 4.0f
#define HI_ON    4.95f   /* steady light */
#define HI_RUN   5.8f
#define HI_END   9.1f    /* the player takes over */
#define HI_RAMP  0.7f    /* seconds to reach running speed */
#define HI_DIST  (SPEED * (HI_END - HI_RUN - HI_RAMP / 2))
static const struct { float z, x; int type; } HI_Z[] = {   /* metres from the eye when the light comes on; the first three are dodged */
    {5.5f, 0.35f, 0}, {8.5f, -0.9f, 4}, {11.5f, 0.6f, 6}, {6.8f, 2.4f, 1}, {7.5f, -2.7f, 5}, {10.0f, -3.6f, 3}, {12.5f, 2.9f, 2}};
#define HI_ZN ((int)(sizeof HI_Z / sizeof HI_Z[0]))
static void hi_clear(void) { torch_pow = 256; torch_shx = torch_shy = torch_low = 0; }
static void hi_setup(void) {                       /* an empty, dark field */
    for (int i = 0; i < ZN; i++) g.zed[i].z = 1000;
    g.boxz = 1000; g.camx = 0; torch_lean = 0;
}
static void hi_skip(void) {                        /* A: straight to an ordinary start */
    hi_clear();
    g.camx = 0; torch_lean = 0; g.run0 = g.dist;
    for (int i = 0; i < ZN; i++) spawn(&g.zed[i], 12, FAR_Z);
    new_box(1);
    g.intro = -1;
}
/* where the run has the player sideways, s seconds after setting off */
static float hi_path(float s) {
    static const float K[][2] = {{0, 0}, {0.5f, -0.2f}, {1.2f, -1.0f}, {1.9f, 0.9f}, {2.6f, -0.7f}, {3.3f, 0}};
    for (int i = 1; i < 6; i++)
        if (s < K[i][0]) { float a = (s - K[i - 1][0]) / (K[i][0] - K[i - 1][0]); return K[i - 1][1] + (K[i][1] - K[i - 1][1]) * a * a * (3 - 2 * a); }
    return 0;
}
static void hi_step(float was, float dt) {
    float t = g.intro;
#define AT(x) (was < (x) && t >= (x))
    if (was == 0) hi_setup();
    if (AT(2.4f)) snd(SN_CLICK, 1.0f, -0.4f, 1.0f, 0);
    if (AT(2.8f)) snd(SN_CLICK, 1.0f, -0.4f, 0.96f, 0);
    for (int i = 0; i < 4; i++) if (AT(HI_SHAKE + 0.05f + i * 0.23f)) snd(SN_CLICK, 0.6f, -0.45f, 0.6f + 0.07f * i, 0);   /* rattling */
    if (AT(HI_FLICK)) {                            /* there all along: the first flicker shows them */
        for (int i = 0; i < ZN; i++) spawn(&g.zed[i], 26, FAR_Z);        /* the rest of the horde, far off */
        for (int i = 0; i < HI_ZN; i++) {
            Zombie *q = &g.zed[i]; memset(q, 0, sizeof *q);
            q->hp = 2; q->sz = 1; q->v = 0.35f; q->type = HI_Z[i].type; q->x = HI_Z[i].x; q->z = HI_Z[i].z;
            q->phase = fmodf(i * 3.7f, SPR_WALK); q->mir = i & 1;
        }
    }
    if (AT(HI_ON)) { zgroan(&g.zed[0], 0, 0); zgroan(&g.zed[1], 0.85f, 0.35f); }
    float spd = 0;
    if (AT(HI_RUN)) g.boxz = 40 + HI_DIST;         /* the first crate ends up where it would normally start */
    if (t > HI_RUN) {
        float s = fminf(t, HI_END) - HI_RUN, x = hi_path(s);
        spd = SPEED * fminf(1, s / HI_RAMP);
        torch_lean += ((x - g.camx) / (4.5f * dt + 1e-6f) - torch_lean) * fminf(1, dt * 6);
        g.camx = x; g.time += dt; g.dist += spd * dt; g.boxz -= spd * dt;
    } else torch_lean = 0;
    for (int i = 0; t > HI_ON && i < ZN; i++) {
        Zombie *q = &g.zed[i];
        if (q->hp <= 0 || q->z > 900 || q->st != 0) { if (q->z < 900) q->z -= spd * dt; continue; }
        float z0 = q->z;
        q->z -= (spd + q->v) * dt;
        q->phase = fmodf(q->phase + q->v * dt / ZT[q->type].stride * SPR_WALK, SPR_WALK);
        if (i < 3 && z0 >= 1.8f && q->z < 1.8f) snd(SN_NEAR, 0.8f, q->x > g.camx ? 0.7f : -0.7f, rnd(0.95f, 1.05f), 0);
        if (q->z < 1.0f) respawn(q);
    }
#undef AT
    if (t >= HI_END) { hi_clear(); g.run0 = g.dist; g.intro = -1; }
}

static void reset(void) {
    memset(&shotfx, 0, sizeof shotfx); memset(&shotold, 0, sizeof shotold); memset(skcase, 0, sizeof skcase);
    memset(&g, 0, sizeof g);
    pan_have = 0;
    snd_stop_all(); grn_t = rnd(2.0f, 4.0f); crow_t = rnd(4.0f, 9.0f);
    memset(gv, 0, sizeof gv); gvi = 0;
    lg.t = -1; lg.next = rnd(3.0f, 6.0f);
    g.dist = first_dist; first_dist = 0;
    g.intro = (hard || heli) && scene_ok && spr_ok ? 0 : -1;
    hi_clear();
    g.since = 9; memset(gore, 0, sizeof gore);
    g.gun = 0; g.mag = 0; g.spare = 0;                      /* empty-handed until the first crate */
    g.have = g.wpn = 0; memset(g.smag, 0, sizeof g.smag); memset(g.sspare, 0, sizeof g.sspare);
    new_box(1);
    for (int i = 0; i < ZN; i++) spawn(&g.zed[i], 12, FAR_Z);
}

static void respawn(Zombie *q) { spawn(q, FAR_Z - 15, FAR_Z); }

/* One step of a living zombie. It lurches once per step; the animation advances by the distance walked, so feet stay planted. */
static void zgroan(const Zombie *q, float pitch, float minvol);
static unsigned zstep;                   /* 1.36: counts update steps, to spread the obstacle checks */
static void walk(Zombie *q, float dt) {
    int look_now = q->z < FAR_CHECK || ((zstep + (unsigned)(q - g.zed)) & 3) == 0;
    if (q->calm) {                       /* 1.14: not yet aware: stands, or shuffles about, a few seconds at a time */
        if (q->z <= q->al || q->flash > 0) { q->calm = 0; q->woke = 1; q->turn = TURN_T; q->phase = SPR_WALK / 4; zgroan(q, 0, 0); }   /* phase: it walks off with its feet together */
        else {
            if ((q->wt -= dt) <= 0) {
                q->wt = rnd(1.2f, 3.5f);
                int go = rand() % 100 < 55;
                if (go && rand() % 100 < 30) { q->mir ^= 1; go = 0; q->wt = 0.8f; }   /* 1.31: turns, stands, then sets off */
                q->wx = go ? (q->mir ? -1 : 1) * rnd(0.3f, 0.7f) : 0;      /* 1.15: always the way it faces */
                q->wz = go ? rnd(-0.08f, 0.08f) : 0;
            }
            float nx = q->x + q->wx * dt;
            if (q->wx != 0 && (out_of_wall(nx) != nx || (look_now && solid_ahead(nx + 0.15f * q->wx, g.dist + q->z, 0).found))) { q->wx = 0; q->mir ^= 1; q->wt = 0.8f; } else q->x = nx;
            q->z -= (RUN + q->wz) * dt;
            if (q->wx != 0) q->phase = fmodf(q->phase + hypotf(q->wx, q->wz) * dt / fminf(ZT[q->type].stride, SIDE_STRIDE) * SPR_WALK, SPR_WALK);
            return;
        }
    }
    if (q->turn > 0) { q->turn -= dt; q->z -= RUN * dt; return; }
    float v = q->v, pass = 0;
    for (int i = 0; i < ZN; i++) {
        const Zombie *o = &g.zed[i];
        float gap = q->z - o->z;
        if (o == q || o->hp <= 0 || fabsf(q->x - o->x) >= 0.7f || gap < 0 || gap >= 1.2f || (gap == 0 && o > q)) continue;
        float lim = gap < 0.6f ? 0.5f * o->v : o->v;
        if (v > lim) pass = q->x > o->x + 0.02f ? 1.0f : q->x < o->x - 0.02f ? -1.0f : q->mir ? 1.0f : -1.0f;   /* 1.36: steps round it */
        if (gap < 0.9f && v > lim) v = lim;
    }
    if (!q->side && q->st == 0 && q->hp > 0 && q->z < REACH_Z && q->z > 1.2f) {   /* 0.95: close and dodged: pick one side, once */
        float off = g.camx - q->x;
        if (fabsf(off) > REACH_MIN && fabsf(off) < REACH_MAX) { q->side = off > 0 ? 1 : -1; q->hd = 0; q->at = 0; q->phase = 0; zgroan(q, 0, 0.6f); }
    }
    if (q->side) {                       /* feet planted: no walking, no hunting; only the player's run closes the gap */
        q->at += dt * (q->flash > 0 ? 0.2f : 1.0f);
        q->z -= RUN * dt;
        return;
    }
    /* 1.31: it only ever moves the way it faces. Pick a heading, turn toward it at a limited rate, then step along it. */
    float want = 0, dx = g.camx - q->x, rate = HD_RATE;
    if (q->woke && q->z > 3.0f) want = fmaxf(-HD_STEER, fminf(HD_STEER, atanf((dx + q->aim) / fmaxf(q->z, 4.0f))));
    if (pass != 0 && q->z > 3.0f) want = fmaxf(-HD_AVOID, fminf(HD_AVOID, want + 0.4f * pass));
    if (q->hs > 0 && q->st == 0 && q->hp > 0) {   /* 0.41: a hunter goes after a player who dodges it */
        if (q->z < HUNT_SEE && q->z > 1.4f && fabsf(dx) > HUNT_DODGE) q->rx += dt; else if (fabsf(dx) < 0.25f) q->rx = 0;
        if (q->rx > HUNT_REACT && fabsf(dx) > 0.12f && q->z > 1.4f) {
            want = fmaxf(-HD_AVOID, fminf(HD_AVOID, atan2f(dx, q->z - 1.4f)));
            if (v < q->hs * 1.1f) v = q->hs * 1.1f;
        }
    }
    if (q->clr > 0) { q->clr -= dt; want = 0; }           /* just past an obstacle: do not cut back into it */
    float u = g.dist + q->z;
    if (look_now) { Solid n = solid_ahead(q->x, u, SKIRT_LOOK); q->su = n.u; q->sx = n.x; q->sr = n.r; q->sfound = n.found; }
    Solid s = {q->su, q->sx, q->sr, q->sfound && u > q->su - q->sr};
    if (s.found && q->st == 0) {
        float off = q->x - s.x, dir = off > 0.02f ? 1.0f : off < -0.02f ? -1.0f : q->mir ? 1.0f : -1.0f;
        float a = atan2f(s.r - fabsf(off) + 0.15f, fmaxf(u - s.u - 0.5f * s.r, 0.05f));
        want = dir * (a > HD_AVOID ? HD_ACROSS : a);      /* too close to angle past: turn and walk across */
        q->clr = 0.7f; rate = HD_RATE * 1.6f;
    }
    float turn = want - q->hd, most = rate * dt * (q->flash > 0 ? 0.2f : 1.0f);
    q->hd += fmaxf(-most, fminf(most, turn));
    int across = fabsf(q->hd) > HD_PROFILE;
    float stride = ZT[q->type].stride;
    if (across) { v = fminf(v, SKIRT_SIDE); stride = fminf(stride, SIDE_STRIDE); }
    else v *= 1 + 0.3f * cosf(q->phase * (4 * 3.14159265f / SPR_WALK));
    if (q->flash > 0) v *= 0.2f;                          /* staggers when hit */
    q->phase = fmodf(q->phase + v * dt / stride * SPR_WALK, SPR_WALK);
    float nx = q->x + sinf(q->hd) * v * dt, nz = q->z - (RUN + cosf(q->hd) * v) * dt;
    float du = g.dist + nz - s.u, ox = nx - s.x;
    if (s.found && du > 0 && du * du + ox * ox < s.r * s.r) nz = q->z - RUN * dt;   /* against it: no further forward */
    q->z = nz;
    if (out_of_wall(nx) == nx && !trunk_at(nx, g.dist + q->z)) q->x = nx;
}


/* ---- 0.62: sounds of the world: zombie groans and crow calls ----
   A groan every 1.8-4.5 s from a random living zombie ahead (4-24 m): louder and nearer the middle the closer it is, panned to its side,
   higher for women and for fast zombies (the one recording is pitched per zombie), at most three at once. A zombie that starts to dig
   out of its grave groans low and never quieter than 0.4. Crows call every 7-18 s wherever crows are drawn (corn and graveyard). */
static void zgroan(const Zombie *q, float pitch, float minvol) {
    float f = 1.0f - (q->z - 3.0f) / 21.0f;
    f = f < 0 ? 0 : f > 1 ? 1 : f;
    float vol = 0.12f + 0.88f * f * f, pan = (q->x - g.camx) / 5.0f * 0.8f;
    if (vol < minvol) vol = minvol;
    if (pitch <= 0) {
        float v = q->v < 2.2f ? q->v : 2.2f;
        pitch = (0.82f + 0.16f * v) * (q->type == 2 || q->type == 5 || q->type == 6 || q->type == 7 ? 1.12f : 1.0f);
    }
    snd(SN_GROAN, vol, pan, pitch * rnd(0.95f, 1.05f), 0);
}
static void snd_ambient(float dt) {
    if ((grn_t -= dt) <= 0) {
        int cand[ZN], nc = 0;
        grn_t = rnd(1.8f, 4.5f);
        for (int i = 0; i < ZN; i++) { const Zombie *q = &g.zed[i]; if (q->hp > 0 && q->st == 0 && q->z > 3.5f && q->z < 24.0f) cand[nc++] = i; }
        if (nc && snd_playing(SN_GROAN) < 3) zgroan(&g.zed[cand[rand() % nc]], 0, 0);
    }
    if ((crow_t -= dt) <= 0) {
        crow_t = rnd(7.0f, 18.0f);
        if (cornf(g.dist + 60) >= 0.5f || gravef(g.dist + 20) > 0.5f) snd(SN_CROW, rnd(0.35f, 0.7f), rnd(-0.8f, 0.8f), rnd(0.92f, 1.1f), 0);
    }
}

static int mag_size(int w) { return w == 1 ? 2 : w == 2 ? SK_MAG : MAG; }
static void draw_gun(void) { g.gun = 1; g.draw = 0.45f; g.since = 9; g.reload = g.chk = g.kick = g.toss = 0; }
static int next_gun(void) {                                     /* the next carried weapon after the one in hand */
    for (int i = 1; i < 3; i++) if (g.have & (1 << (g.wpn + i) % 3)) return (g.wpn + i) % 3;
    return g.wpn;
}
static void swap_ammo(int w) {                                  /* holster this one, take up weapon w */
    if (w == g.wpn) return;
    g.smag[g.wpn] = g.mag; g.sspare[g.wpn] = g.spare; g.wpn = w; g.mag = g.smag[w]; g.spare = g.sspare[w];
}
static void switch_gun(void) {                                  /* Y */
    if (!g.gun || next_gun() == g.wpn || g.draw > 0 || g.reload > 0 || g.chk > 0 || g.mag + g.spare == 0) return;
    swap_ammo(next_gun()); g.hint = g.msg = 0; draw_gun();   /* 1.35: switching shows no text */
    snd(SN_MAGIN, 0.6f, 0.2f, 1.25f, 0);
}
static void add_spare(int *sp, int n) { *sp += n; if (*sp > MAX_SPARE) *sp = MAX_SPARE; }
static void take_crate(void) {
    int w = g.boxw, n = __builtin_popcount(g.have);
    if (w != 2 && (g.have & (1 << w)) && n > 1) {          /* 1.39: a Skorpion crate is not shared */                         /* carried, with others: shared out */
        for (int i = 0; i < 3; i++) if (g.have & (1 << i)) add_spare(i == g.wpn ? &g.spare : &g.sspare[i], (i == 2 ? SK_MAG : MAG) / n);
        g.msgk = g.have == 3 ? 3 : 6;
    } else if (g.have & (1 << w)) {
        add_spare(&g.spare, w == 2 ? SK_MAG : MAG);
        g.msgk = w == 2 ? 7 : w == 1 ? 4 : 1;
    } else {                                                    /* a new weapon, straight into the hand */
        if (g.have) swap_ammo(w); else g.wpn = w;
        g.have |= 1 << w;
        g.mag = mag_size(w); g.spare = w == 2 ? 0 : MAG - g.mag;
        draw_gun();
        g.msgk = w == 2 ? 5 : w == 1 ? 2 : 0;
    }
}

static void reload(void) {
    if (g.gun && g.wpn == 1 && g.draw <= 0 && g.reload <= 0 && g.chk <= 0 && g.mag == 0 && g.spare > 0) {
        g.reload = SG_RELOAD_T;
        snd(SN_SGOPEN, 1.0f, 0.25f, 1.0f, SG_OPEN - 0.10f);      /* 0.93: break open */
        snd(SN_SGSHELL, 1.0f, 0.25f, 1.0f, SG_SEAT - 0.11f);     /* shells home (the loud tap is 0.11 s into the file) */
        snd(SN_SGOPEN, 1.0f, 0.25f, 1.0f, SG_SHUT - 0.05f);      /* snapped shut: the same recording */
        return;
    }
    if (g.wpn == 1) return;
    if (g.gun && g.draw <= 0 && g.reload <= 0 && g.chk <= 0 && g.mag == 0 && g.spare > 0) {   /* 0.86: only an empty magazine, and only with rounds from a crate */
        g.reload = RELOAD_T;
        snd(SN_MAGIN, 1.0f, 0.25f, 1.0f, MAGIN_AT);                     /* 0.63: the magazine goes in first ... */
        if (g.wpn == 2) {                                              /* 1.39: magazine out, magazine in, then the Skorpion's slide */
            snd(SN_MAGIN, 0.8f, 0.25f, 0.92f, RL_EJECT - 0.14f);
            snd(SN_SKSLIDE, 1.0f, 0.25f, 1.0f, SK_RACK_AT);
        } else snd(SN_RELOAD, 0.9f, 0.25f, 1.0f, RACK_AT);              /* ... then the reload sound, as the slide is racked */
    }
}

/* 0.91: a lupara blast spreads: it widens with distance, hits everything in the cone, kills outright up close
   (SG_KILL m) and only wounds farther out (to SG_REACH m). */
#define SG_KILL 10.0f
#define SG_REACH 22.0f
static void blast(void) {
    snd(SN_SGFIRE, 1.0f, g.mag > 0 ? 0.3f : 0.1f, rnd(0.97f, 1.03f), 0);   /* 0.93: right barrel, then left */
    for (int i = 0; i < ZN; i++) {
        Zombie *q = &g.zed[i];
        if (q->hp <= 0 || q->st == 1 || (q->st == 2 && q->rt < RISE_T * 0.45f) || q->z > SG_REACH) continue;
        float off = fabsf(q->x - g.camx);
        if (off > 0.45f + 0.05f * q->z) continue;
        int kill = q->z <= SG_KILL, head = kill && off < 0.4f;
        q->hp -= kill ? 4 : 1;
        q->flash = head ? 0 : 0.08f;
        bleed(q, head);
        if (head) snd(SN_HEAD, 1.0f - q->z / 60.0f, 0.2f * (q->x - g.camx), rnd(0.9f, 1.0f), 0.04f);
    }
}

/* The nearest zombie lined up with the centre dot takes the hit. */
static float aim_x(const Zombie *q) {      /* 1.32: one getting up is aimed at where it is drawn */
    if (q->st != 2) return q->x;
    float x, y; head_world(q, &x, &y); return x;
}
static void fire(void) {
    if (!g.gun || g.draw > 0 || g.cool > 0 || g.reload > 0 || g.chk > 0) return;
    if (g.mag == 0) { reload(); return; }
    g.mag--; g.cool = g.wpn == 1 ? 0.5f : g.wpn == 2 ? SK_COOL : 0.3f; g.kick = 0.12f; g.since = 0; g.fseed = (unsigned)rand();
    if (g.wpn == 1) { blast(); return; }
    snd(g.wpn == 2 ? SN_SKFIRE : SN_FIRE, 1.0f, 0.2f, rnd(0.97f, 1.03f), 0);                     /* 0.62: the shot (the pistol is held on the right) */
    Zombie *hit = NULL;
    for (int i = 0; i < ZN; i++) {
        Zombie *q = &g.zed[i];
        if (q->hp > 0 && q->st != 1 && !(q->st == 2 && q->rt < RISE_T * 0.45f) && q->z < 30 && fabsf(aim_x(q) - g.camx) < 0.45f && (!hit || q->z < hit->z)) hit = q;
    }
    if (!hit) return;
    int head = fabsf(aim_x(hit) - g.camx) < 0.18f;           /* dead centre = headshot */
    hit->hp -= head ? 2 : 1;
    hit->flash = head ? 0 : 0.08f;
    bleed(hit, head);
    if (head) snd(SN_HEAD, 1.0f - hit->z / 60.0f, 0.2f * (hit->x - g.camx), rnd(0.95f, 1.05f), 0.03f);   /* 0.68: just after the shot, quieter far off */
}

/* 0.83: field of view (horizontal, degrees). 77 is the view of every earlier version. */
/* 1.26: 45-80 (was 62-92). 77, the default, stays a stop so the usual view does not change. */
#define FOV_DEF 77
static const int FOVS[] = { 45, 50, 55, 60, 65, 70, 77, 80 };
#define NFOV (int)(sizeof FOVS / sizeof FOVS[0])
static int fov = FOV_DEF, fov_i = 6;
static void set_fov(int v) {                     /* snaps to the nearest stop, also for an old or hand-edited fov.txt */
    fov_i = 0;
    for (int i = 1; i < NFOV; i++) if (abs(FOVS[i] - v) < abs(FOVS[fov_i] - v)) fov_i = i;
    fov = FOVS[fov_i];
    focal = fov == FOV_DEF ? 400.0f : SW / 2 / tanf(fov * 3.14159265f / 360);
}
/* the tables made from the focal length */
static void apply_fov(void) {
    for (int y = 1; y < H - HOR; y++)
        for (int i = 0; i < 16; i++) pal[y][i] = fogged(30 + i * 3, 34 + i * 3, 20 + i * 2, EYE * F / y);
    if (scene_ok) build_scene();
    build_torch();
}
static void load_fov(void) {
    FILE *f = fopen("fov.txt", "r");
    int v = FOV_DEF;
    if (f) { if (fscanf(f, "%d", &v) != 1) v = FOV_DEF; fclose(f); }
    set_fov(v);
}
static void save_fov(void) {
    FILE *f = fopen("fov.txt", "w");
    if (f) { fprintf(f, "%d\n", fov); fclose(f); }
}

static void load_options(void) {                /* options.txt: tilt shake volume vibration fps */
    FILE *f = fopen("options.txt", "r");
    int t, k, v, m = 1, n = 0, l = 0;
    if (!f) return;
    if (fscanf(f, "%d %d %d %d %d %d", &t, &k, &v, &m, &n, &l) >= 3) { opt_30 = !!l; opt_vib = !!m; opt_fps = !!n; opt_tilt = !!t; opt_shake = !!k; opt_vol = v < 0 ? 0 : v > 10 ? 10 : v; }
    fclose(f);
}
static void save_options(void) {
    FILE *f = fopen("options.txt", "w");
    if (f) { fprintf(f, "%d %d %d %d %d %d\n", opt_tilt, opt_shake, opt_vol, opt_vib, opt_fps, opt_30); fclose(f); }
}

static void load_best(void) {                   /* each mode keeps its own record */
    FILE *f = fopen(hard ? "best_hard.txt" : "best.txt", "r");
    best = 0;
    if (f) { if (fscanf(f, "%d", &best) != 1) best = 0; fclose(f); }
}

static void save_best(void) {
    FILE *f = fopen(hard ? "best_hard.txt" : "best.txt", "w");
    if (f) { fprintf(f, "%d\n", best); fclose(f); }
}

/* ---- 0.45: the others come. While the player lies there the world stands still, but the living zombies keep walking toward him at
   their own pace and gather round (each stops 2.7-4.3 m away, to the side, so none stands inside the face). At the moment of the
   kill death_stage() makes sure at least 5 are in view: any that was far away or in the line of the face is set down 5.5-15 m
   out, left and right alternately. ---- */
static void death_stage(void) {
    int have = 0, slot = 0;
    for (int i = 0; i < ZN; i++) g.zed[i].calm = 0, g.zed[i].turn = 0, g.zed[i].hd = 0;
    for (int i = 0; i < ZN; i++) {
        Zombie *q = &g.zed[i];
        if (i == g.killer || q->hp <= 0 || q->st != 0) continue;
        int ok = q->z >= 5.0f && q->z <= 16.0f && fabsf(q->x - g.camx) >= 1.1f;
        if (ok) { have++; continue; }
        if (q->z > 16.0f && have + slot >= 5) continue;                  /* far enough away not to matter, and enough in view */
        float side = ((slot + have) & 1) ? 1.0f : -1.0f;
        q->z = 4.5f + slot * 2.0f + rnd(0, 1.2f);
        q->x = g.camx + side * (1.2f + rnd(0, 2.2f));
        q->hs = 0; q->rx = 0; q->hd = 0; q->flash = 0; q->calm = 0; q->turn = 0;
        slot++;
    }
    for (int i = 0; i < ZN; i++) {                                       /* nobody walks slower than a shuffle */
        Zombie *q = &g.zed[i];
        if (q->hp > 0 && q->v < 0.85f) q->v = 0.85f + rnd(0, 0.2f);
    }
}

static void death_step(float dt) {
    for (int i = 0; i < ZN; i++) {
        Zombie *q = &g.zed[i];
        if (i == g.killer) continue;
        if (q->flash > 0) q->flash -= dt;
        if (q->hp <= 0) { q->fall += dt; continue; }                     /* corpses stay where they lie */
        if (q->st == 1) continue;
        if (q->st == 2) { rise_step(q, dt); continue; }
        float stop = i < 20 ? 2.0f + (i % 4) * 0.45f : 7.0f + (i % 9) * 1.5f;   /* 1.36: the rest of the horde stays back */
        if (q->z <= stop) continue;                                      /* arrived: stands over him */
        float v = q->v * (1 + 0.3f * cosf(q->phase * (4 * 3.14159265f / SPR_WALK)));
        q->phase = fmodf(q->phase + v * dt / ZT[q->type].stride * SPR_WALK, SPR_WALK);
        q->z -= v * dt;
    }
}

/* 0.65: the player runs into a trunk or a gravestone: the stumble sound, from the side the object is on (it pushes him the other way) */
static void stumble_snd(float push_side) {
    if (snd_playing(SN_STUMBLE)) return;
    snd(SN_STUMBLE, 1.0f, -push_side * 0.45f, rnd(0.94f, 1.06f), 0);
}

/* 0.65: crossing a corn wall sideways: one rustle as the player enters the wall (|d| < 0.85 m from its middle), re-armed once he is
   clear of it (|d| > 1.1 m). Quieter where the wall has gaps and thin patches (planes missing at this spot). */
static void corn_pass_snd(float oldx) {
    static int in;
    if (!wall_ok || !veg || cornf(g.dist + 2.0f) < 0.9f) { in = 0; return; }
    int k = (int)floorf(g.camx / LANE);
    float d = fabsf(g.camx - (k + 0.5f) * LANE);
    if (d > 1.1f) { in = 0; return; }
    if (in || d >= 0.85f || g.camx == oldx) return;
    in = 1;
    int solid = 0;
    for (int pg = 0; pg < WPL; pg++) if (!plane_gap(k, pg, g.dist + 0.6f) && !plane_thin(k, pg, g.dist + 0.6f)) solid++;
    if (!solid || snd_playing(SN_CORN) > 1) return;
    snd(SN_CORN, 0.55f + 0.45f * solid / WPL, (g.camx > oldx ? 1.0f : -1.0f) * 0.35f, rnd(0.95f, 1.08f), 0);
}

/* 1.32: a coffin or casket on the line: the same shove and stagger as a gravestone */
static void coffin_push(float u, float x, float rad, float dt) {
    if (u - g.dist > 1.3f || u - g.dist < -0.5f) return;
    float off = g.camx - x, side = off > 0 ? 1.0f : off < 0 ? -1.0f : x > 0 ? -1.0f : 1.0f, need = rad - fabsf(off);
    if (need <= 0) return;
    if (need > 0.05f && bump <= 0) { bump = 0.8f; stumble_snd(side); stagger(side, 0.85f, STG_SOLID); }
    g.camx += side * (need < 6 * dt ? need : 6 * dt);
}
static void update(float dt, int steer, int shot) {
    if (g.intro >= 0) {                                                                 /* the run waits */
        float was = g.intro;
        g.intro += dt;
        if (hard) hi_step(was, dt);
        else if (g.intro >= I_END) g.intro = -1;
        return;
    }
    if (g.time < 0.7f) dt *= 0.3f + g.time;                                            /* from standing to full speed */
    pace = hop_pace();
    g.time += dt; g.dist += RUN * dt;
    float oldx = g.camx;
    float grip = 1;                                        /* 1.23: little control until the feet are under him again */
    if (g.stg > 0) {
        if (g.stg < 0.45f) grip = 0.35f + 0.65f * (g.stg / 0.45f) * (g.stg / 0.45f);
        g.camx += g.stg_dir * g.stg_pv * dt;               /* 1.24: nothing holds him back: the shove can carry him into another zombie */
        g.stg_pv *= expf(-6.0f * dt);
        if ((g.stg += dt) >= STG_T) g.stg = 0;
    }
    {   float want = steer * STEER_V * grip, rate = (want * g.vx > 0 && fabsf(want) > fabsf(g.vx)) || g.vx == 0 ? STEER_ON : STEER_OFF;
        g.vx += fmaxf(-rate * dt, fminf(rate * dt, want - g.vx));
    }
    g.camx += g.vx * dt;
    if (clampx(g.camx) != g.camx) { g.camx = clampx(g.camx); g.vx = 0; }
    weight_step(dt);
    corn_pass_snd(oldx);
    g.since += dt;
    if (g.spl > 0) g.spl -= dt;
    gore_step(dt);
    if (g.cool > 0) g.cool -= dt;
    if (g.kick > 0) g.kick -= dt;
    if (g.hurt > 0) g.hurt -= dt;
    if (g.draw > 0) g.draw -= dt;
    if (g.toss > 0) {
        g.toss += dt;
        if (g.toss >= TOSS_T) g.toss = 0;
    }
    if (!g.gun && g.have && (g.toss <= 0 || g.toss >= TOSS_LAND)) {   /* 0.91: threw one away: draw the one still carried as it lands */
        float keep = g.toss; swap_ammo(next_gun()); draw_gun(); g.toss = keep;
    }
    else if (g.chk > 0) {                                      /* 0.60: looking at the empty magazine; a crate (rounds) ends the check, the gun stays */
        g.chk += dt;
        if (g.spare > 0 || g.mag > 0 || !g.gun) g.chk = 0;
        else if (g.chk >= (g.wpn == 1 ? SG_CHK_T : CHK_T)) { g.chk = 0; g.gun = 0; g.toss = 0.0001f; g.twpn = g.wpn; g.have &= ~(1 << g.wpn); g.mag = g.spare = 0;
            g.tu = g.dist + SPEED * TOSS_LAND + TOSS_Z; g.tx = g.camx + TOSS_X; }   /* checked, empty: now the pistol is thrown away, empty-handed until the next crate */
    }
    else if (g.gun && g.mag == 0 && g.spare == 0 && g.cool <= 0 && g.kick <= 0 && g.draw <= 0 && g.reload <= 0) {
        g.chk = 0.0001f;                                       /* 0.52: nothing left to shoot: check the magazine (0.60), then throw the pistol away */
        if (g.wpn == 1) { snd(SN_SGOPEN, 1.0f, 0.25f, 1.0f, SG_OPEN - 0.10f); snd(SN_SGOPEN, 1.0f, 0.25f, 1.0f, 1.45f); }
        else if (g.wpn == 2) { snd(SN_MAGIN, 0.8f, 0.25f, 0.92f, 0); snd(SN_MAGIN, 0.9f, 0.25f, 0.96f, CK_IN_AT); }
        else { snd(SN_RELOAD, 0.8f, 0.25f, 0.96f, 0); snd(SN_MAGIN, 0.9f, 0.25f, 0.96f, CK_IN_AT); }   /* 0.62: the magazine out, and back in after the look */
    }
    if (g.pick > 0) g.pick -= dt;
    if (g.msg > 0) g.msg -= dt;
    if (g.hint > 0) g.hint -= dt;
    if (g.reload > 0 && (g.reload -= dt) <= 0) {
        int n = mag_size(g.wpn) - g.mag < g.spare ? mag_size(g.wpn) - g.mag : g.spare;
        g.mag += n; g.spare -= n;
    }
    if (bump > 0) bump -= dt;
    if (g.hopping) { float was = g.hop; g.hop += dt; if (was < HOP_DOWN + HOP_T && g.hop >= HOP_DOWN + HOP_T) { stumble_snd(0); vib_pulse(80); } if (g.hop >= HOP_DOWN + HOP_T + HOP_LAND) g.hopping = 0; }          /* the hop over a fence */
    else if (fence_ok) {
        float fu;
        if (next_fence(g.dist, &fu) && fu - g.dist < SPEED * (HOP_DOWN + HOP_T * 0.5f)) { g.hopping = 1; g.hop = 0; }
    }
    float gd;                                       /* 1.17: the graveyard railing is hopped too, unless the player takes the open gate */
    if (gate_ok && !g.hopping && next_gate(g.dist, &gd) && fabsf(g.camx) > GATE_HALF) {
        float d = gd - g.dist;
        if (d < 1.2f) g.camx = g.camx > 0 ? GATE_HALF : -GATE_HALF;        /* too late to jump: the pillar keeps him in the gateway */
        else if (d < SPEED * (HOP_DOWN + HOP_T * 0.5f)) { g.hopping = 1; g.hop = 0; }
    }
    for (int c = (int)floorf(g.dist / PCELL) - 1; veg && c <= (int)floorf(g.dist / PCELL) + 1; c++) {
        float u, x; unsigned h;                     /* a trunk on the path pushes the player aside, without harm */
        if (!path_tree(c, &u, &x, &h) || u - g.dist > 0.9f || u - g.dist < -0.2f) continue;
        float off = g.camx - x, side = off > 0 ? 1.0f : off < 0 ? -1.0f : x > 0 ? -1.0f : 1.0f, need = (path_rad(h) > 0.55f ? path_rad(h) : 0.55f) - fabsf(off);
        if (need <= 0) continue;
        if (need > 0.05f && bump <= 0) { bump = 0.8f; stumble_snd(side); stagger(side, 0.85f, STG_SOLID); }
        g.camx += side * (need < 6 * dt ? need : 6 * dt);
    }
    for (int c = (int)floorf((g.dist - 0.2f) / SCELL); stones_ok && c <= (int)floorf((g.dist + 1.1f) / SCELL); c++) {
        for (int j = 0; j < SSLOT; j++) {                   /* 0.61: a gravestone on the line is solid too: same shove and stagger as a trunk, without harm */
            float u, x; unsigned h;
            if (!stone_slot(c, j, &u, &x, &h) || u - g.dist > 1.1f || u - g.dist < -0.2f) continue;
            float off = g.camx - x, side = off > 0 ? 1.0f : off < 0 ? -1.0f : x > 0 ? -1.0f : 1.0f, need = stone_rad(h >> 12) - fabsf(off);
            if (need <= 0) continue;
            if (need > 0.05f && bump <= 0) { bump = 0.8f; stumble_snd(side); stagger(side, 0.85f, STG_SOLID); }
            g.camx += side * (need < 6 * dt ? need : 6 * dt);
        }
    }
    for (int c = (int)floorf((g.dist - 0.8f) / SCELL); rise_ok && c <= (int)floorf((g.dist + 2.0f) / SCELL) + 1; c++)
        for (int j = 0; j < SSLOT; j++) {                   /* 1.32: so are the coffins */
            float u, x, rad; int fr, mir;
            if (coffin_slot(c, j, &u, &x, &fr, &mir, &rad)) coffin_push(u, x, rad, dt);
        }
    for (int i = 0; i < GVN; i++) if (gv[i].on && gv[i].box) coffin_push(gv[i].u, gv[i].x, gv[i].var ? 1.1f : 0.95f, dt);
    for (int c = (int)floorf((g.dist - 1) / HCELL); grave_ok && c <= (int)floorf((g.dist + 9) / HCELL); c++) {
        float u, x; unsigned h;                     /* 1.45: the hanging trees */
        if (!hang_tree(c, &u, &x, &h)) continue;
        float z = u - g.dist, off = g.camx - x;
        if (z < 8 && z + RUN * dt >= 8) { Zombie t = {0}; t.x = x; t.z = z; zgroan(&t, 0.85f, 0.7f); }
        if (z < 0.9f && z > -0.2f && fabsf(off) < 0.7f) {       /* the trunk is solid */
            float side = off >= 0 ? 1.0f : -1.0f;
            if (bump <= 0) { bump = 0.8f; stumble_snd(side); stagger(side, 0.85f, STG_SOLID); }
            g.camx += side * fminf(0.7f - fabsf(off), 6 * dt);
        }
        float hx = x + (off >= 0 ? HG_ARM : -HG_ARM);       /* the body on his side */
        if (z < 1.1f && z > 0.2f && fabsf(g.camx - hx) < 0.9f && g.hurt <= 0) {   /* caught at: a shove, not death */
            float side = g.camx >= hx ? 1.0f : -1.0f;
            g.hurt = 1.5f; g.hside = -side;
            snd(SN_NEAR, 1.0f, -0.7f * side, 0.85f, 0); snd(SN_STUMBLE, 0.8f, 0, 1.0f, 0);
            stagger(side, 1.0f, STG_PUSH);
        }
    }
    lightning_step(dt);
    snd_ambient(dt);
    zstep++;
    for (int i = 0; i < ZN; i++) {
        Zombie *q = &g.zed[i];
        if (q->flash > 0) q->flash -= dt;
        if (q->hp <= 0) {
            q->fall += dt; q->z -= RUN * dt;
            if (q->st == 2) {                               /* 1.32: shot while getting up: it drops back */
                q->rt -= dt * 3; if (q->rt < RISE_BODY) q->rt = RISE_BODY;
                if (in_casket(i)) { gv[q->gn].dead = 1; gv[q->gn].gib = q->gib; }
            }
            if (q->gib && q->fall < 0.8f) spurt(q, dt);
            if (q->fall > (q->gib ? 1.2f : 0.9f) || q->z < 1) respawn(q);
            continue;
        }
        if (q->st == 1) { q->z -= RUN * dt; if (q->z <= q->trig) { q->st = 2; q->rt = 0; zgroan(q, 0.78f, 0.4f); } continue; }   /* asleep in the grave until the player is near */
        if (q->st == 2) { q->z -= RUN * dt; rise_step(q, dt); continue; }      /* getting up */
        walk(q, dt);
        if (stress && q->z < 3) { q->z = 12 + rnd(0, 3); q->x = lane_x(0); continue; }  /* stay close, never hit */
        if (q->z < 1.0f) {
            float off = fabsf(q->x - g.camx);
            if (off < KILL_X) {                        /* direct hit: the run ends, the killer stays in front of the camera */
                g.over = 0.001f; g.killer = i; g.hurt = 0; g.stg = 0;
                snd_stop_all(); snd(SN_CATCH, 0.9f, 0, 1.0f, 0); snd(SN_YELL, 1.0f, 0, 1.0f, 0.10f);                  /* 0.62: it has him (3.5 s, the bites run to about 3 s) */
                q->z = 1.15f; q->x = g.camx; q->flash = 0;
                death_stage();
                if ((int)(g.dist - g.run0) > best) { best = (int)(g.dist - g.run0); if (!shot) save_best(); }
                return;
            }
            if (q->side && (g.camx - q->x) * q->side > 0 && off < GRAB_X && g.hurt <= 0) {   /* 0.95: the hand catches at him */
                g.hurt = 1.5f; g.hside = (float)-q->side;
                snd(SN_NEAR, 1.0f, q->side > 0 ? -0.7f : 0.7f, 0.85f, 0); snd(SN_STUMBLE, 0.8f, 0, 1.0f, 0);
                stagger((float)q->side, 1.0f, STG_PUSH);
            } else if (off < BRUSH_X && g.hurt <= 0) {
                g.hurt = 1.5f; g.hside = (q->x >= g.camx ? 1.0f : -1.0f) * (1.0f - 0.4f * (off - KILL_X) / (BRUSH_X - KILL_X));
                snd(SN_NEAR, fabsf(g.hside), g.hside > 0 ? 0.7f : -0.7f, rnd(0.95f, 1.05f), 0);   /* 0.62: it passed on that side; closer is louder */
                stagger(g.hside > 0 ? -1.0f : 1.0f, 0.35f + 0.4f * fabsf(g.hside), STG_PUSH);
            }
            respawn(q);
        }
    }
    g.boxz -= RUN * dt;
    if (g.boxpend && g.boxz <= BOX_VIS) { g.boxpend = 0; box_lane(g.boxz, 0); }   /* 0.54: choose the lane now, so it is near the player's line when it shows */
    if (g.boxz < 1.0f) {
        if (fabsf(g.boxx - g.camx) < 0.8f) {
            take_crate();
            g.pick = 0.3f; g.msg = 2.0f; g.hint = 2.0f;
            snd(SN_MAGIN, 0.8f, 0.2f, 0.9f, 0);                                 /* 0.62: no pickup file was supplied, so the magazine click stands in */
        }
        new_box(0);
    }
}

/* ---- Intro: wake beside the wreck, turn right, run. 0.88: the turn is a real camera rotation (see turn_view). ---- */
static int heli_w, heli_h;
/* wreck sprite (assets/heli.rgba, from tools/heli_blender.py): ground row in the sprite and on screen, and the fire sources in sprite pixels
   (copy the numbers printed in emit.txt if the model is re-rendered) */
#define HELI_ROW 240          /* the ground line inside the wreck picture */
#define HELI_GROUND (278 + MY)
#define HELI_CAB_X 406
#define HELI_CAB_Y 161
#define HELI_ENG_X 373
#define HELI_ENG_Y 65
#define HELI_ROOF_X 351
#define HELI_ROOF_Y 87
#define HELI_FUEL_X 554
#define HELI_FUEL_Y 246
#define HELI_TAIL_X 174
#define HELI_TAIL_Y 196
/* Views for the turn, screen coords: 0 the wreck (heading 0), 1 and 2 open field (60 and 120 degrees to the right), 3 the game view (180). */
static Uint32 pan[4][H][W];
static const float PAN_YAW[4] = {0, 60 * 0.01745329f, 120 * 0.01745329f, 3.14159265f};
#define SEAM_HW (6 * 0.01745329f)     /* half width of the cross-fade between the end views and their neighbours */
#define MID_HW  (8 * 0.01745329f)     /* and between the two side views */

/* Where view k hands over to view k + 1. The wreck and game views are never used past their own screen edge (half the FOV), and
   their cross-fades shrink to nothing as the head stops there, so the first and last pictures are exactly the real views. */
static float pan_seam(int k, float hw) {
    float half = atanf(W / 2 / F);
    return k == 0 ? half - hw : k == 2 ? 3.14159265f - half + hw : 1.57079633f;
}

/* Sky time offset that makes the clouds of a view continue those of the next one (the game view, 3, has offset 0). */
static float pan_sky(int v) {
    float cols = 0;
    for (int k = 2; k >= v; k--) cols -= F * 0.5f * (tanf(pan_seam(k, SEAM_HW) - PAN_YAW[k]) - tanf(pan_seam(k, SEAM_HW) - PAN_YAW[k + 1]));
    return cols / SKY_DRIFT;
}

static void load_heli(void) {
    FILE *f = asset_open("assets/heli.rgba");
    int d[2];
    if (!f) return;
    if (fread(d, 4, 2, f) == 2 && d[0] > 0 && d[0] <= W && d[1] > 0 && d[1] <= 320) {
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
    for (int y = 0; y < buf->h; y++) for (int x = 0; x < buf->w; x++) to[y * W + x] = *pxp(x, y);   /* canvas or screen */
}

/* 1.21: tall grass all round the crash site. Tufts are placed by compass heading and distance, so the three turn views agree.
   A burnt clearing is left under the wreck; tufts near the fire take its colour. */
#define IG_N 2000
typedef struct { float z, x, tall, warm; int fr, mir; } Tuft;
static int tuft_cmp(const void *a, const void *b) { float d = ((const Tuft *)b)->z - ((const Tuft *)a)->z; return d > 0 ? 1 : d < 0 ? -1 : 0; }
static int intro_grass(int view, Tuft *g_) {
    int n = 0;
    for (int i = 0; grass_ok && veg && i < IG_N; i++) {
        unsigned h = hashu((unsigned)i * 6151u + 29u), k = hashu((unsigned)i * 911u + 5u);
        float deg = -48.0f + (h % 1980) * 0.1f, d = sqrtf(2.6f * 2.6f + ((h >> 12) % 1000) * 0.001f * (22.0f * 22.0f - 2.6f * 2.6f));
        float a = deg * 0.01745329f - PAN_YAW[view];
        if (fabsf(a) > 0.95f) continue;
        float wa = deg * 0.01745329f, wx = d * sinf(wa), wz = d * cosf(wa);      /* place relative to the wreck, which stands at 0, 9 */
        float ex = wx / 5.6f, ez = (wz - 9.2f) / 2.3f, core = ex * ex + ez * ez;
        if (wz > 0 && core < 1.0f) continue;
        float low = k % 100 < 30, tall = low ? 1.0f : 0.85f + ((k >> 8) % 100) * 0.003f;
        if (wz > 0 && fabsf(wx) < 0.55f * wz && wz < 9.5f) {                     /* the line of sight to the wreck: short and thin */
            if ((k >> 24) % 100 < 45) continue;
            tall *= 0.75f;
        }
        float fx = (wx - 0.3f) / 7.5f, fz = (wz - 8.5f) / 4.5f;
        float warm = wz > 0 ? 1.0f - (fx * fx + fz * fz) : 0;
        g_[n++] = (Tuft){d * cosf(a), d * sinf(a), tall, warm > 0 ? warm : 0, (int)(low ? 16 + (k >> 16) % 4 : 10 + (k >> 16) % 6), (int)(h >> 30) & 1};
    }
    qsort(g_, n, sizeof *g_, tuft_cmp);
    return n;
}
static void intro_tuft(const Tuft *q, float t, float fl) {
    if (q->z < 1.3f) return;
    float s = F / q->z, f = fogf(q->z);
    int cx = W / 2 + (int)(q->x * s), warm = (int)(q->warm * fl * 120);
    float gust = sinf(t * 1.7f - q->x * 0.35f - q->z * 0.22f) + 0.4f * sinf(t * 3.9f + q->x * 1.3f + q->z * 0.7f);
    spr_tall = q->tall; spr_sway = (int)lrintf(gust * GRWIND * s); spr_half = q->z > 3.2f;        /* half resolution sooner than in play: cost */
    sprite(&grass, q->fr, cx, HOR + (int)(eyeh * s), s, q->z, warm > 40 ? -warm - 20 : -(105 + (int)(f * 140)),
           warm > 40 ? rgb(150, 70, 18) : lerp3(rgb(20, 22, 30), fog_at(cx), clampi((int)(f * 330), 0, 256)), zq(q->z), q->mir);
    spr_tall = 1.0f; spr_sway = 0; spr_half = 0;
}

static void intro_view(int view, float t) {
    int wreck = view == 0;
    float camx = view * 37.0f;
    no_moon = 1;
    eyeh = EYE;
    sky_scene(pan_sky(view) + (wreck && t < I_TURN ? t - I_TURN : 0)); fog_dm = 1; fglow = fx; ground_scene(camx); if (fx) ground_glow();
    no_moon = 0;
    memset(zb, 255, sizeof zb);
    if (fx) { far_ridges(camx); horizon_fog(camx); }
    static const struct { float x, z; int type; } Z[] = {          /* far to near */
        {-7, 17, 1}, {5.5f, 15, 4}, {-2.5f, 13, 6}, {7, 12, 0}, {-6, 10, 3}, {5.6f, 8.2f, 1}, {-4.6f, 7.4f, 0}, {4.2f, 6.2f, 4}, {-3.6f, 5.6f, 5}};
    float walked = 0.15f * t + (t > 2.6f ? 0.8f * (t - 2.6f) : 0);  /* they notice you */
    static Tuft tf[IG_N];
    int nt = intro_grass(view, tf), ti = 0;
    for (int i = 0; wreck && i < 9; i++) {
        float zlim = Z[i].z - walked;
        if (i == 5) while (ti < nt && tf[ti].z > 9.0f) intro_tuft(&tf[ti++], t, 1);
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
            blob(x0 + 430, HELI_GROUND + 8, 330, 46, rgb(230, 100, 25), (int)(90 * fl), zq(9));   /* firelight on the ground */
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
            static const short FL[][3] = {{HELI_CAB_X, HELI_CAB_Y, 32}, {HELI_ROOF_X, HELI_ROOF_Y, 25}, {HELI_ENG_X, HELI_ENG_Y, 19},
                                          {HELI_FUEL_X - 36, HELI_FUEL_Y, 14}, {HELI_FUEL_X, HELI_FUEL_Y - 2, 20}, {HELI_FUEL_X + 35, HELI_FUEL_Y + 1, 13},
                                          {HELI_TAIL_X, HELI_TAIL_Y, 13}};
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
        while (ti < nt && tf[ti].z > zlim) intro_tuft(&tf[ti++], t, 0.9f + 0.1f * sinf(t * 17));
        Zombie q = {0};
        q.x = camx + Z[i].x * (1 - walked * 0.05f); q.z = Z[i].z - walked; q.hp = 2; q.sz = 1; q.type = Z[i].type;
        q.phase = fmodf(i * 3.7f + walked * 9, SPR_WALK); q.mir = i & 1;
        zombie(&q, camx);
    }
    if (!wreck) {                                    /* 0.88: a few zombies out in the field, placed by compass angle so both side views agree */
        static const struct { float deg, d; int type; } S[] = {{62, 16, 3}, {100, 13, 0}, {76, 11, 1}, {48, 9, 6}, {86, 8.5f, 4}};
        for (int i = 0; i < 5; i++) {
            float a = S[i].deg * 0.01745329f - PAN_YAW[view], d = S[i].d - walked * 0.5f;
            if (fabsf(a) > 0.75f) continue;
            Zombie q = {0};
            q.x = camx + d * sinf(a); q.z = d * cosf(a); q.hp = 2; q.sz = 1; q.type = S[i].type;
            q.phase = fmodf(i * 2.9f + walked * 9, SPR_WALK); q.mir = i & 1;
            while (ti < nt && tf[ti].z > q.z) intro_tuft(&tf[ti++], t, 1);
            zombie(&q, camx);
        }
    }
    while (ti < nt) intro_tuft(&tf[ti++], t, 0.9f + 0.1f * sinf(t * 17));
}

static void rig_view(SDL_Surface *out, float ang, float dx, float dy);
static void draw(int fps, const int *t);
static int world_only;                   /* 1.51: draw() stops at the finished world on the canvas (a view for the intro turn) */

static void make_view(int v) {
    float keep = g.intro;
    no_vig = 1;
    if (v < 2) intro_view(v, I_TURN);
    else {                              /* 3: the game view, as the run will start. 2: another stretch of the same field, no moon */
        int none[8] = {0}, dbg = debug, hud_was = hide_hud, p = paused;
        static __typeof__(g) was;
        was = g;
        if (v == 2) {                                             /* 37 m further on: its own grass and bales; no crate, no zombies */
            g.dist += 37; g.boxz = 1000;
            for (int i = 0; i < ZN; i++) g.zed[i].z = 1000;
            sky_off = pan_sky(2); no_moon = 1;
        }
        g.intro = -1; hide_hud = 1; debug = 0; paused = 0;
        world_only = 1;
        draw(0, none);
        world_only = 0;
        g = was; sky_off = 0; no_moon = 0;
        g.intro = keep; hide_hud = hud_was; debug = dbg; paused = p;
    }
    no_vig = 0;
    grab(pan[v][0]);
    pan_have |= 1 << v;
}

/* 0.88: the turn. The head only rotates, so every column of the screen shows one compass angle and can be taken from the view that
   covers it: source column F tan(angle - view heading), and the rows stretched about the horizon by cos(screen angle) / cos(view angle).
   Neighbouring views cross-fade over up to 16 degrees. At heading 0 the result is exactly the wreck view, at 180 exactly the game view. */
typedef struct { const Uint32 *src[2]; int x[2][3], k[2], w; } TurnCol;
static TurnCol turn_col[W];

static inline Uint32 turn_tap(const Uint32 *src, const int *x, int k, int y) {
    int sy = HOR + (((y - HOR) * k + 32768) >> 16);
    if (sy < 0) sy = -sy;                                             /* past the edge of the view: mirror */
    if (sy >= H) sy = 2 * H - 1 - sy;
    const Uint32 *r = src + clampi(sy, 0, H - 1) * W;
    Uint32 a = r[x[0]], b = r[x[1]], c = r[x[2]];
    if (a == b && b == c) return b;
    Uint32 m = ((a >> 1) & 0x7F7F7F) + ((c >> 1) & 0x7F7F7F);
    return ((m >> 1) & 0x7F7F7F) + ((b >> 1) & 0x7F7F7F);
}

static void turn_rows(int y0, int y1, const void *arg) {
    (void)arg;
    for (int y = y0; y < y1; y++) {
        Uint32 *p = pxp(0, y);
        for (int x = 0; x < W; x++) {
            const TurnCol *c = &turn_col[x];
            Uint32 col = turn_tap(c->src[0], c->x[0], c->k[0], y);
            if (c->w) col = lerp3(col, turn_tap(c->src[1], c->x[1], c->k[1], y), c->w);
            *(flip ? p - x : p + x) = col;
        }
    }
}

static void turn_view(float yaw, float speed) {               /* yaw in radians to the right; speed in radians per second */
    float blur = speed * F / 60 / 3;                                   /* motion blur: a third of one frame's travel, at most 8 px */
    if (blur > 8) blur = 8;
    float hw[3] = {yaw / 2, MID_HW, (3.14159265f - yaw) / 2};
    if (hw[0] > SEAM_HW) hw[0] = SEAM_HW;
    if (hw[2] > SEAM_HW) hw[2] = SEAM_HW;
    for (int x = 0; x < W; x++) {
        TurnCol *c = &turn_col[x];
        float al = atanf((x - W / 2) / F), b = yaw + al;
        int v = 0;
        while (v < 3 && b >= pan_seam(v, hw[v]) + hw[v]) v++;
        int u = v;
        float w = 0;
        if (v < 3 && b > pan_seam(v, hw[v]) - hw[v]) { u = v + 1; w = (b - pan_seam(v, hw[v]) + hw[v]) / (2 * hw[v]); }
        for (int i = 0; i < 2; i++) {
            int s = i ? u : v;
            float phi = b - PAN_YAW[s];
            if (phi > 1.2f) phi = 1.2f;
            if (phi < -1.2f) phi = -1.2f;
            float sx = W / 2 + F * tanf(phi);
            for (int j = 0; j < 3; j++) {
                int q = (int)floorf(sx + (j - 1) * blur + 0.5f);
                if (q < 0) q = -q;
                if (q >= W) q = 2 * W - 1 - q;
                c->x[i][j] = clampi(q, 0, W - 1);
            }
            c->src[i] = pan[s][0];
            c->k[i] = (int)(65536 * cosf(al) / cosf(phi) + 0.5f);
        }
        c->w = (int)(w * 256);
    }
    par_rows(turn_rows, 0, H, NULL);
}

/* The eyes open (one blink), the blur clears and the view rises. Works on the picture already drawn. */
static void eyes_open(float t) {
    grab(pan[0][0]);
    float open = t < 0.25f ? 0 : t < 0.65f ? (t - 0.25f) : t < 0.9f ? 0.4f - (t - 0.65f) * 1.6f : (t - 0.9f) / 0.6f;
    int r = t < 1.9f ? (int)((1.9f - t) * 6) : 0;                /* blur, then sharp */
    int dy = (int)(70 * (1 - ramp(t, 1.3f, 2.6f)));              /* lying low, then standing up */
    unsigned sr = 0, sg = 0, sb = 0;                             /* mean colour of the top row */
    for (int x = 0; x < SW; x++) { Uint32 c = pan[0][0][x]; sr += c >> 16 & 255; sg += c >> 8 & 255; sb += c & 255; }
    Uint32 avg = (Uint32)(sr / SW) << 16 | (sg / SW) << 8 | sb / SW;
    if (open < 1.3f || r || dy)
        for (int x = 0; x < SW; x++) {
            float nx = (x - SW / 2) / (float)(SW / 2), half = open * 340 * (1 - 0.25f * nx * nx);
            for (int y = 0; y < SH; y++) {
                int sy = clampi(!hard && y < dy ? dy - y : y - dy, 0, SH - 1);   /* 1.21: mirror the sky above the picture (no streaks) */
                Uint32 a = pan[0][sy][clampi(x - r, 0, SW - 1)], b = pan[0][clampi(sy + r, 0, SH - 1)][clampi(x + r, 0, SW - 1)];
                Uint32 c = ((a >> 1) & 0x7F7F7F) + ((b >> 1) & 0x7F7F7F);
                float e = (half - fabsf((float)(y - SH / 2))) / 60;
                if (hard && y < dy) c = lerp3(c, avg, clampi((dy - y) * 12, 0, 256));   /* 0.89: above the picture: fade to plain sky, no streaks */
                if (open < 1.3f) c = e <= 0 ? 0 : e < 1 ? scale3(c, (int)(e * 256)) : c;
                *pxp(x, y) = c;
            }
        }
}

static void hi_draw(void) {
    float t = g.intro, keep = g.intro;
    int hud_was = hide_hud, dbg = debug, p = paused;
    /* the lamp: dead, then a few false starts, then on */
    static const float FL[][3] = {{4.05f, 4.11f, 150}, {4.30f, 4.34f, 90}, {4.46f, 4.66f, 210}, {4.74f, 4.78f, 120}, {4.86f, 4.90f, 256}};
    int pw = t >= HI_ON ? 256 : 0;
    for (int i = 0; i < 5; i++) if (t >= FL[i][0] && t < FL[i][1]) pw = (int)FL[i][2];
    torch_pow = pw;
    torch_low = (int)(200 * (1 - ramp(t, HI_RAISE, HI_RAISE + 0.5f)));
    float sh = ramp(t, HI_SHAKE, HI_SHAKE + 0.1f) * (1 - ramp(t, HI_FLICK - 0.05f, HI_FLICK + 0.15f));
    torch_shx = (int)(sh * 30 * sinf(t * 41)); torch_shy = (int)(sh * 38 * sinf(t * 29 + 1));
    if (t > 2.4f && t < 2.46f) torch_shy += 6;                        /* the thumb on the switch */
    if (t > 2.8f && t < 2.86f) torch_shy += 6;
    g.intro = -1; hide_hud = 1; debug = 0; paused = 0;
    draw(0, (const int[8]){0});
    g.intro = keep; hide_hud = hud_was; debug = dbg; paused = p;
    if (t < 2.6f) eyes_open(t);
}

static void intro_draw(void) {
    float t = g.intro;
    SDL_Surface *scr = buf;
    buf = canvas;
    if (t < I_TURN) {
        if (t < 0.25f)                                                /* 0.88: make the far views while the eyes are still shut, one a frame */
            for (int v = 1; v <= 3; v++)                             /* view 0 is taken later */
                if (!(pan_have & 1 << v)) { make_view(v); break; }
        intro_view(0, t);
        rig_view(scr, 0, 0, 0);
        vignette(fx, 1);
        eyes_open(t);
    } else {
        for (int v = 0; v <= 3; v++)                     /* the wreck view is taken as the turn starts */
            if (!(pan_have & 1 << v)) make_view(v);
        float a = ramp(t, I_TURN, I_END), e = a * a * (3 - 2 * a);
        turn_view(e * 3.14159265f, 6 * a * (1 - a) * 3.14159265f / (I_END - I_TURN));
        rig_view(scr, 0, 0, 0);
        vignette(fx, 1);                                              /* fixed to the screen, so no dark edge travels with the turn */
    }
}

/* 0.56: near miss. A red-black blood glow that comes in from the side the zombie passed on (a soft gradient over about 60% of the
   screen, plus a faint vignette on the other edges), with a quick rise, a heartbeat throb and a slow fade over 1.5 s. Replaces the red frame. */
static void near_miss_fx(void) {
    float t = g.hurt, side = g.hside >= 0 ? 1.0f : -1.0f, power = fabsf(g.hside);
    float env = t > 1.4f ? (1.5f - t) / 0.1f : powf(t / 1.4f, 1.4f);
    env *= 0.88f + 0.12f * sinf(t * 22.0f);                          /* throb */
    if (env <= 0.01f) return;
    static int cs[1024], cv[1024], rv[1024], built = 0;
    if (!built) {                                                    /* fixed shapes, 0-256 */
        for (int x = 0; x < SW && x < 1024; x++) {
            float e = (x < SW - 1 - x ? x : SW - 1 - x) / (SW * 0.22f); cv[x] = e < 1 ? (int)(256 * (1 - e) * (1 - e)) : 0;
        }
        for (int y = 0; y < SH && y < 1024; y++) {
            float e = (y < SH - 1 - y ? y : SH - 1 - y) / (SH * 0.25f); rv[y] = e < 1 ? (int)(256 * (1 - e) * (1 - e)) : 0;
        }
        built = 1;
    }
    for (int x = 0; x < SW; x++) {                                    /* distance from the hit side, squared falloff */
        float d = (side > 0 ? (SW - 1 - x) : x) / (SW * 0.6f);
        cs[x] = d < 1 ? (int)(256 * (1 - d) * (1 - d)) : 0;
    }
    int amax = (int)(215 * env * (0.65f + 0.35f * power));
    Uint32 deep = rgb(120, 6, 8);
    for (int y = 0; y < SH; y++) {
        Uint32 *p = pxp(0, y);
        int ry = rv[y] * 80 >> 8;                                    /* faint all-round vignette */
        int sy = 256 - (rv[y] >> 2);                                 /* the side glow thins a little toward the top and bottom corners */
        for (int x = 0; x < SW; x++) {
            int v = (cs[x] * sy >> 8) * 235 >> 8;
            int w = (cv[x] * 80 >> 8); if (ry > w) w = ry;
            if (w > v) v = w;
            int a = v * amax >> 8;
            if (a > 0) mixpx(flip ? p - x : p + x, deep, a > 255 ? 255 : a);
        }
    }
}

/* 1.08: the running camera. The finished world (not the gun or HUD) is moved: a bob with each footfall and the head in a jump. */
/* 1.30: the camera moves the finished world as a rigid picture: turned about the middle and shifted, always at 1:1.
   1.51: the screen is cut out of the middle of the larger world canvas, so no edge is ever mirrored or filled in. A movement
   that would reach past the canvas (a hard stumble while steering) is cut short instead. */
typedef struct { const SDL_Surface *src; SDL_Surface *dst; int dx, dy, c, s; } RigArg;   /* c, s: cosine and sine, 16.16 */
static void rig_rows(int y0, int y1, const void *arg) {
    const RigArg *a = arg;
    for (int y = y0; y < y1; y++) {
        Uint32 *d = (Uint32 *)((Uint8 *)a->dst->pixels + y * a->dst->pitch);
        if (!a->s) {                                                   /* no tilt: whole rows */
            memcpy(d, (const Uint8 *)a->src->pixels + (y + MY - a->dy) * a->src->pitch + (MX - a->dx) * 4, SW * 4);
            continue;
        }
        /* where the first pixel of the row comes from, measured from the middle (in half pixels, so it is exact) */
        int px = -(SW - 1) - 2 * a->dx, py = 2 * (y - a->dy) - (SH - 1);
        int u = (int)((((long long)a->c * px - (long long)a->s * py) >> 1) + ((W - 1) << 15) + 32768);
        int v = (int)((((long long)a->s * px + (long long)a->c * py) >> 1) + ((H - 1) << 15) + 32768);
        for (int x = 0; x < SW; x++, u += a->c, v += a->s) {
            int sx = clampi(u >> 16, 0, W - 1), sy = clampi(v >> 16, 0, H - 1);
            d[x] = ((const Uint32 *)((const Uint8 *)a->src->pixels + sy * a->src->pitch))[sx];
        }
    }
}
static void rig_view(SDL_Surface *out, float ang, float dx, float dy) {   /* ang > 0: the right end of the horizon rises; dx, dy: picture moves right, down */
    RigArg a;
    const float hw = (SW - 1) / 2.0f, hh = (SH - 1) / 2.0f;
    if (flip) { dx = -dx; dy = -dy; }
    if (fabsf(ang) < 0.0015f) ang = 0;                        /* under half a pixel at the edges */
    /* keep the turned and shifted screen inside the canvas: first the angle, then the shift with what room is left */
    float sn = fminf(fabsf(sinf(ang)), (MY - 1) / hw), cs = sqrtf(1 - sn * sn);
    ang = copysignf(asinf(sn), ang);
    float ex = fmaxf(0, cs * hw + sn * hh - hw), ey = fmaxf(0, sn * hw + cs * hh - hh);
    float rx = fmaxf(0, MX - 1 - ex), ry = fmaxf(0, MY - 1 - ey);
    float k = 1, ux = cs * fabsf(dx) + sn * fabsf(dy), uy = sn * fabsf(dx) + cs * fabsf(dy);
    if (ux > rx) k = rx / ux;
    if (uy * k > ry) k = ry / uy;
    a.dx = (int)(dx * k); a.dy = (int)(dy * k);
    a.c = (int)lroundf(cosf(ang) * 65536); a.s = (int)lroundf(sinf(ang) * 65536);
    a.src = buf; a.dst = out;
    par_rows(rig_rows, 0, SH, &a);
    buf = out;                                                 /* from here on everything is drawn on the screen */
}
static void run_cam(SDL_Surface *out) {
    static int flat = -1;
    if (flat < 0) flat = getenv("NOTILT") != NULL;             /* 1.25: to compare speed on the device */
    float n = g.dist / STRIDE, p = n - floorf(n), side = sinf(n * 3.14159265f), on = step_weight();
    float u = p < 0.12f ? p + 0.88f : p - 0.12f;               /* steps since the foot came down */
    float ring = expf(-12.0f * u) * sinf(32.0f * u), foot = (int)floorf(n) & 1 ? -1.0f : 1.0f;
    float bob = on * (7.0f * gait(g.dist) + 2.5f * ring), head = hop_pitch();
    float dx = on * (4.0f * side + 1.5f * ring * foot);
    float l = 0, d = 0;
    if (g.stg > 0) {                                           /* off balance: the footfalls break up and the view tips */
        l = stg_lean(g.stg) * g.stg_dir; d = stg_dip(g.stg);
        float k = 1 - fminf(1, d);
        bob *= 1 - 0.7f * fminf(1, d); dx *= k;
    }
    if (!opt_shake) bob = dx = d = head = 0;                   /* 1.26: shake off: no footfall, jump head or stumble movement */
    float ang = flat || !opt_tilt ? 0 : CAM_BANK * g.lean + STG_ROLL * l;   /* 1.29: every lean is tilt, every jolt is shake */
    float foot_y = opt_shake ? 16.0f * stg_step() : 0;
    rig_view(out, ang, dx, bob + head - 24.0f * d + foot_y);
}

static unsigned char *mn_bg;
static void draw(int fps, const int *t) {
    rim_set(!hard);                                  /* 0.87 */
    if (g.intro >= 0) { if (hard) hi_draw(); else intro_draw(); return; }
    SDL_Surface *scr = buf;
    buf = canvas;                                    /* 1.51: the world is drawn on the large canvas */
    char s[32];
    float camx = g.camx + (opt_shake && g.over > 0 && g.over < 0.4f ? sinf(g.over * 90) * 0.08f : 0);   /* 1.29: running no longer sways the eye (near things slid against far ones) */
    long long q0 = now_us();
    fog_dm = 1 - 0.25f * pylonf(g.dist + 10) - 0.12f * gmistf(g.dist + 25) - 0.12f * cornf(g.dist + 10);
    fglow = fx;
    lg_lvl = lg.t >= 0 ? lg_env(lg.t, lg.kind) * gravef(g.dist + 20) : 0;
    if (scene_ok) { sky_scene(g.time + sky_off); if (lg_lvl > 0.02f) { lightning_sky(); lightning_bolt(); } ground_scene(camx); if (fx) { puddle_moon(); ground_glow(); } }
    else { sky(); ground(camx); }
    float lie = g.over > 0 ? lie_k(g.over) : 0;
    eyeh = EYE + hop_h() + (LIE_EYE - EYE) * lie;           /* 0.35: the camera really rises; everything drawn from here on uses it. 0.46: and in the death it goes down to the ground */
    if (g.hopping || lie > 0.01f) hop_view(eyeh - EYE);     /* the ground (only) is re-projected for the other eye height */
    long long q1 = now_us();
    if (scene_ok && veg) draw_canopy(camx);
    memset(zb, 255, sizeof zb);
    memset(lz, 255, sizeof lz);
    memset(sm, 0, sizeof sm);
    float bwf = bandf(g.dist + 60), bwg = bandg(g.dist + 60), bw = bandall(g.dist + 60);
    if (fx) { far_ridges(camx); far_details(camx); far_lone(camx, bw < 1 ? 0 : cornf(g.dist + 60)); }
    if (corn_ok && bw < 1) far_corn(camx, bw);
    if (bwg > 0 && stones_ok) far_graves(camx, bwg);                  /* behind the trees */
    if (bwf > 0 || bwg > 0) far_forest(camx, bwf, bwg);
    if (pylon_ok) pylons(camx);                                       /* 0.36: before the haze, so towers and the low treeline are fogged and their feet melt into it */
    if (fx) horizon_fog(camx);
    if (wall_ok && veg) walls(camx);
    world(camx);
    gore_draw(camx);
    if (lg_lvl > 0.02f) lightning_wash();
    /* 1.51: the flashlight works from where things were drawn (their depth, the sky, the ground rows), so it must light the
       picture before the camera tilts and shakes it. The vignette stays fixed to the screen. */
    if (hard && !no_vig) torch();
    if (world_only) return;                          /* buf is still the canvas */
    if (g.over <= 0) run_cam(scr); else rig_view(scr, 0, 0, 0);   /* from here on: the screen */
    if (!hard && !no_vig) vignette(fx, 1);
    long long q2 = now_us();
    if (g.over > 0) {
        death_view(g.over);
        death_grass(g.over, 0);
        death_fade(g.over);
        if (closeup) death_face(g.over, g.zed[g.killer].type, g.zed[g.killer].mir);
        if (!pinbody) death_grass(g.over, 1);                      /* 0.51: with the body there is nothing for the grass to cover */
        if (fx) vignette(1, 0);                                    /* the dimming was applied once, to the standing picture */
        {   static int seen;                                       /* each bite that lands adds blood on the lens */
            Bite bt = bite_at(g.over);
            if (g.over < 0.05f) seen = 0;
            while (seen < bt.n && seen < 12) bite_blood(g.over, seen++);
            if (seen < bt.n) seen = bt.n;
        }
        blood(g.over);
        if (hard) death_dark(g.over);
        if (g.over > OVER_TEXT_T) {
            char d[32];
            for (int y = 216; y < SH; y++) {                /* darken the foot of the picture behind the text */
                int l = 256 - (y - 216) * 4; if (l < 70) l = 70;
                for (int x = 0; x < SW; x++) *pxp(x, y) = scale3(*pxp(x, y), l);
            }
            label_mid("GAME OVER", 236, F_TITLE, 240);
            commas(d, (int)(g.dist - g.run0)); strcat(d, "m");       label_mid(d, 322, F_BIG, 240);
            strcpy(d, "BEST "); commas(d + 5, best); strcat(d, "m"); label_mid(d, 368, F_MID, 170);
            label_mid("A   CONTINUE", 412, F_MID, 230);
            if (mn_bg) label_mid("B   MAIN MENU", 446, F_MID, 230);
            if (hard) label("HARDCORE", 24, 100, F_SMALL, 150);
        }
    } else {
        if (g.pick > 0) {                                             /* a short green flash when a crate is taken */
            Uint32 gc = rgb(70, 255, 110);
            int a = (int)(g.pick / 0.3f * 46);
            for (int y = 0; y < SH; y++) { Uint32 *p = pxp(0, y); for (int x = 0; x < SW; x++) mixpx(flip ? p - x : p + x, gc, a); }
        }
        if (hard && !no_vig) torch_body();
        pistol();
        screen_gore();
        if (g.hurt > 0) near_miss_fx();
        if (!hide_hud) hud();
    }
    if (debug) {                                          /* FPS, timings and test switches; no button */
        snprintf(s, sizeof s, "%d", fps);          text(s, SW - 52, 16, 4);
        static const char *lab = "DBFTMGSP";
        for (int i = 0; i < 8; i++) {      /* draw, blit, flip, total, worst, ground, sprites, pistol+HUD; in 0.1 ms steps */
            snprintf(s, sizeof s, "%c %d.%d", lab[i], t[i] / 10, t[i] % 10);
            text(s, SW - 12 * (int)strlen(s), 44 + i * 18, 3);
        }
        if (stress) center("STRESS", 70, 4);
        snprintf(s, sizeof s, "VEG %d", veg);  text(s, 16, 100, 3);
        snprintf(s, sizeof s, "FOG %d", fx);   text(s, 16, 124, 3);
    }
    split[0] += q1 - q0; split[1] += q2 - q1; split[2] += now_us() - q2;
}

/* ---- 0.69: main menu. Art from tools/menu_gen.py (assets/menu.mn); if the file is missing the game starts straight away. ---- */

static unsigned char *mn_dark;
static struct { int x, y, w, h; unsigned char *px; } mn_it[11];   /* play, exit, then 0.71: normal, hardcore (each plain and selected), the B BACK hint, and 0.83: options */

static int load_menu(void) {
    FILE *f = asset_open("assets/menu.mn");
    if (!f) return 0;
    char magic[4];
    mn_bg = malloc(SW * SH * 3);
    int ok = mn_bg && fread(magic, 1, 4, f) == 4 && !memcmp(magic, "MN03", 4) && fread(mn_bg, 3, SW * SH, f) == SW * SH;
    for (int i = 0; ok && i < 11; i++) {
        unsigned short hd[4];
        ok = fread(hd, 2, 4, f) == 4 && hd[2] <= SW && hd[3] <= SH;
        if (!ok) break;
        mn_it[i].x = hd[0]; mn_it[i].y = hd[1]; mn_it[i].w = hd[2]; mn_it[i].h = hd[3];
        mn_it[i].px = malloc(hd[2] * hd[3] * 4);
        ok = mn_it[i].px && fread(mn_it[i].px, 4, hd[2] * hd[3], f) == (size_t)(hd[2] * hd[3]);
    }
    if (ok) {                                                  /* 0.75: the dark background for HARDCORE, if the file has it */
        mn_dark = malloc(SW * SH * 3);
        if (mn_dark && fread(mn_dark, 3, SW * SH, f) != SW * SH) { free(mn_dark); mn_dark = NULL; }
    }
    fclose(f);
    return ok;
}

static void menu_item(int n) {
    for (int y = 0; y < mn_it[n].h; y++)
        for (int x = 0; x < mn_it[n].w; x++) {
            const unsigned char *c = mn_it[n].px + (y * mn_it[n].w + x) * 4;
            blend(mn_it[n].x + x, mn_it[n].y + y, c[0], c[1], c[2], c[3]);
        }
}
static void menu_draw(int page, int sel) {
    static const int first[3] = { 0, 9, 2 };                 /* PLAY, OPTIONS, EXIT */
    for (int y = 0; y < SH; y++)
        for (int x = 0; x < SW; x++) {
            const unsigned char *c = (page == 1 && sel == 1 && mn_dark ? mn_dark : mn_bg) + (y * SW + x) * 3;
            *pxp(x, y) = rgb(c[0], c[1], c[2]);
        }
    if (page) { for (int i = 0; i < 2; i++) menu_item(4 + i * 2 + (sel == i)); menu_item(8); }
    else for (int i = 0; i < 3; i++) menu_item(first[i] + (sel == i));
}

/* 1.26: the settings page: a panel over the game's own view (standing still, so the FOV can be judged). */
enum { O_FOV, O_TILT, O_SHAKE, O_VOL, O_VIB, O_FPS, O_CAP, O_RESET, O_N };
static void box(int x, int y, int w, int h, int r, int gr_, int b, int a) {
    Uint32 c = rgb(r, gr_, b);
    for (int j = y; j < y + h; j++) {
        Uint32 *p = pxp(0, j);
        for (int i = x; i < x + w; i++) mixpx(flip ? p - i : p + i, c, a);
    }
}
static void slider(int y, int pos, int steps, int on) {
    const int x = 330, w = 170;
    box(x, y, w, 4, 110, 108, 104, 255);
    for (int i = 0; i <= steps; i++) box(x + w * i / steps - 1, y - 4, 2, 12, 110, 108, 104, 255);
    box(x, y, w * pos / steps, 4, on ? 200 : 170, on ? 26 : 165, on ? 20 : 160, 255);
    box(x + w * pos / steps - 5, y - 8, 10, 20, 240, 240, 236, 255);
}
static void toggle(int y, int v) {
    box(330, y, 22, 22, 200, 196, 190, 255);
    box(332, y + 2, 18, 18, 14, 10, 10, 255);
    if (v) box(336, y + 6, 10, 10, 200, 26, 20, 255);
    label(v ? "ON" : "OFF", 366, y - 1, F_MID, v ? 235 : 150);
}
static void options_draw(int sel) {
    static const char *NAME[O_N] = { "FIELD OF VIEW", "CAMERA TILT", "CAMERA SHAKE", "SOUND VOLUME", "VIBRATION", "FPS COUNTER", "LOCK 30 FPS", "RESET TO DEFAULT" };
    static const int Y[O_N] = { 112, 148, 184, 220, 256, 292, 328, 372 };
    int t[8] = {0};
    char s[16];
    draw(0, t);
    box(0, 0, SW, SH, 0, 0, 0, 70);
    box(64, 46, SW - 128, 364, 8, 6, 8, 165);
    box(64, 46, SW - 128, 3, 170, 22, 18, 255);
    label_mid("SETTINGS", 64, F_BIG, 240);
    for (int i = 0; i < O_N; i++) {
        int on = i == sel, lum = on ? 250 : 165;
        if (on) { box(76, Y[i] - 8, SW - 152, 38, 120, 16, 12, 120); box(76, Y[i] - 8, 4, 38, 230, 40, 30, 255); }
        if (i >= O_RESET) label_mid(NAME[i], Y[i], F_MID, lum);
        else label(NAME[i], 96, Y[i], F_MID, lum);
    }
    slider(Y[O_FOV] + 9, fov_i, NFOV - 1, sel == O_FOV);
    snprintf(s, sizeof s, "%d", fov);      label(s, 518, Y[O_FOV], F_MID, 240);
    toggle(Y[O_TILT], opt_tilt);
    toggle(Y[O_SHAKE], opt_shake);
    toggle(Y[O_VIB], opt_vib);
    toggle(Y[O_FPS], opt_fps);
    toggle(Y[O_CAP], opt_30);
    slider(Y[O_VOL] + 9, opt_vol, 10, sel == O_VOL);
    snprintf(s, sizeof s, "%d", opt_vol);  label(s, 518, Y[O_VOL], F_MID, 240);
    int bx = SW - 20 - label("BACK", 0, 0, F_MID, -1);        /* 1.27: only B BACK, at the right edge of the screen */
    label("BACK", bx, 436, F_MID, 220);
    label_rgb("B", bx - 14 - label("B", 0, 0, F_MID, -1), 436, F_MID, 255, 230, 40, 30);
}

/* 1.34: the pause menu, over the stopped run */
static void pause_draw(void) {
    box(0, 0, SW, SH, 0, 0, 0, 90);
    box(180, 130, SW - 360, 200, 8, 6, 8, 180);
    box(180, 130, SW - 360, 3, 170, 22, 18, 255);
    label_mid("PAUSED", 148, F_BIG, 240);
    for (int i = 0; i < 2; i++) {
        int y = 224 + i * 46;
        if (i == psel) { box(192, y - 8, SW - 384, 38, 120, 16, 12, 150); box(192, y - 8, 4, 38, 230, 40, 30, 255); }
        label_mid(i ? "EXIT TO MENU" : "RESUME", y, F_MID, i == psel ? 250 : 165);
    }
}

/* 1.03: the only thing on screen until everything, the menu included, is ready */
static SDL_Surface *load_to;
static void load_rect(int x, int y, int w, int h, int r, int g_, int b) {
    SDL_Rect q = { flip ? SW - x - w : x, flip ? SH - y - h : y, w, h };
    SDL_FillRect(buf, &q, SDL_MapRGB(buf->format, r, g_, b));
}
static void load_bar(int permille) {
    load_rect(0, 0, SW, SH, 0, 0, 0);
    label("LOADING", 170, 214, F_SMALL, 220);
    load_rect(170, 250, 300, 14, 120, 116, 112);
    load_rect(172, 252, 296, 10, 14, 10, 10);
    if (permille > 0) load_rect(172, 252, 296 * permille / 1000, 10, 170, 22, 18);
    SDL_BlitSurface(buf, NULL, load_to, NULL);
    SDL_Flip(load_to);
}

int main(int argc, char **argv) {
    int shot = argc > 2 && !strcmp(argv[1], "--shot") ? atoi(argv[2]) : 0;
    if (shot && argc > 3) first_dist = (float)atof(argv[3]);               /* test: start distance and camera x */
    float cam0 = shot && argc > 4 ? (float)atof(argv[4]) : 0;
    if (SDL_Init(SDL_INIT_VIDEO)) return 1;
    FILE *sdump = shot && getenv("SNDDUMP") ? fopen(getenv("SNDDUMP"), "wb") : NULL;   /* test hook: SNDDUMP=file.raw writes what the mixer makes (44.1 kHz stereo s16), frame by frame, no device */
    snd_trace = sdump != NULL;
    SDL_Surface *screen = SDL_SetVideoMode(SW, SH, 32, SDL_SWSURFACE);
    if (!screen) return 1;
    SDL_ShowCursor(SDL_DISABLE);
    buf = SDL_CreateRGBSurface(SDL_SWSURFACE, SW, SH, 32, screen->format->Rmask,
                               screen->format->Gmask, screen->format->Bmask, 0);
    canvas = SDL_CreateRGBSurface(SDL_SWSURFACE, W, H, 32, screen->format->Rmask,
                               screen->format->Gmask, screen->format->Bmask, 0);
    if (!buf || !canvas) return 1;
    build_font();
    load_to = screen;
    if (!shot) { load_bar(0); pre_tick = load_bar; }
    pre_start();
    int menu = load_menu();
    if (!shot || sdump) snd_init(sdump != NULL);                           /* 0.62: sound; a failure only means silence */
    par_init();
    build_fog();
    load_fov();                        /* before any table made from the focal length */
    load_options();
    vib_open();
    if (shot && getenv("FOV")) set_fov(atoi(getenv("FOV")));   /* test hook: FOV=degrees */
    scene_ok = load_scene("assets/field.sc", &gr[0], 1);     /* sets the fog colour, so it comes before every palette */
    forest_ok = scene_ok && load_scene("assets/forest.sc", &gr[1], 0);
    grave_ok = scene_ok && load_scene("assets/graveyard.sc", &gr[2], 0);
    pylon_ok = forest_ok;
    if (pylon_ok) gr[3] = gr[1];            /* 1.03: same file; copy instead of loading it twice */
      /* forest litter recoloured as dry turf */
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
    spr_ok = load_sprites();
    load_rise();
    pis_ok = spr_ok && load_gun("assets/pistol.ps", &art_p, PIS_FRAMES);      /* same 32-bit layout requirement as the zombie sprites */
    corn_ok = spr_ok && load_sheet("assets/corn.zs", &corn);
    fence_ok = spr_ok && load_sheet("assets/fence.zs", &fence);
    stones_ok = spr_ok && grave_ok && load_sheet("assets/stones.zs", &stones);
    if (stones_ok) { lean_sheet(&stones); stone_measure(); }
    if (grave_ok)                                                /* 0.37: less bright moss, more dead winter turf and soil */
        for (int i = 0; i < NG - 4; i++) {
            unsigned char *c = gr[2].col[i];
            int l = (c[0] * 3 + c[1] * 5 + c[2] * 2) / 10;
            c[0] = (c[0] + 2 * (l * 115 / 100)) / 3; c[1] = (c[1] + 2 * l) / 3; c[2] = (c[2] + 2 * (l * 82 / 100)) / 3;
        }
    gate_ok = spr_ok && grave_ok && load_sheet("assets/gate.zs", &gate);
    crypt_ok = spr_ok && grave_ok && load_sheet("assets/crypt.zs", &tombh);
    props_ok = spr_ok && grave_ok && load_sheet("assets/props.zs", &props);
    grass_ok = spr_ok && load_sheet("assets/grass.zs", &grass) && grass.n == 20;
    bales_ok = spr_ok && load_sheet("assets/bales.zs", &bales);
    tractor_ok = spr_ok && load_sheet("assets/tractor.zs", &tractor);
    scare_ok = spr_ok && load_sheet("assets/scarecrow.zs", &scare);
    if (scene_ok) build_scene();
    sg_ok = pis_ok && load_gun("assets/shotgun.sg", &art_s, SG_FRAMES);
    art_p.muz = MUZT; art_k.muz = MUZK; art_s.muz = MUZS;
    crate_ok = spr_ok && load_sheet("assets/crate.zs", &crate) && crate.n == 4;
    build_blob();
    build_band();
    build_bark();
    build_forest_band();
    build_forest_bark();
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
    build_zenith();
    build_grass_fg();
    wall_ok = spr_ok && load_walls();
    if (spr_ok) {
        for (int i = 0; i < SPR_TYPES; i++) tint_sheet(&spr[i], 180, 188, 220);
    }
    if (corn_ok) tint_sheet(&corn, 96, 106, 146);
    if (brush_ok) tint_sheet(&brush, 165, 175, 215);
    if (fence_ok) tint_sheet(&fence, 196, 188, 218);   /* paler than the corn: moonlit grey wood */
    if (stones_ok) tint_sheet(&stones, 128, 138, 186);  /* cold grey stone, much darker than the fog */
    if (gate_ok) tint_sheet(&gate, 152, 156, 198);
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
            if (i != 1) tint(art->px[i], art->w * art->h, 140, 145, 185);   /* the flash frame stays bright */
    sk_ok = pis_ok && load_gun("assets/skorpion.sk", &art_k, PIS_FRAMES);
    if (pre_tick) pre_tick(930);
    build_toss();
    if (sg_ok) toss_sg = art_s.px[8];
    load_best();
    build_torch();
    build_torch_body();
    load_heli();
    load_close();
    pre_stop();
    if (pre_tick) { pre_tick(1000); pre_tick = NULL; }
    for (int i = 0; spr_ok && i < SPR_TYPES; i++)          /* 1.08: built now, not when a frame is first seen in the run */
        for (int fr = 0; fr < spr[i].n; fr++) sh_mask(&spr[i], fr);
    if (!ftree_ok) build_ftree();
    {   extern char __executable_start[], etext[];         /* 1.08: the code stays in memory, no SD card read at the first pickup or shot */
        uintptr_t a0 = (uintptr_t)__executable_start & ~(uintptr_t)4095;
        if (mlock((void *)a0, (uintptr_t)etext - a0)) printf("mlock: code not locked\n"); }
    reset();
    pr_start(screen);
    const char *perf = getenv("PERFLOG");           /* 1.04: PERFLOG=1 prints frame times every 2 s (they end up in log.txt) */
    long long pf_mark = now_us(), pf_draw = 0, pf_wait = 0, pf_max = 0; int pf_n = 0;
    if (shot) g.intro = getenv("INTRO") ? (float)atof(getenv("INTRO")) : -1;   /* test: intro only on request */
    g.camx = cam0;
    if (shot && argc > 5) {                                  /* test: crate at this distance and x, zombies out of the way */
        g.boxz = (float)atof(argv[5]); g.boxx = argc > 6 ? (float)atof(argv[6]) : 0;
        for (int i = 0; i < ZN; i++) g.zed[i].x = cam0 + (i & 1 ? 1 : -1) * (6.0f + i);
    }

    int sel = 0, page = 0;                                  /* 0.71: page 0 Play/Options/Exit, page 1 Normal/Hardcore, 0.83: page 2 Options */
    if (shot && getenv("HARD")) { hard = 1; load_best(); }   /* test hook: HARD=1 */
                            /* 0.69: the game opens on the menu */
    if (shot) { if (getenv("MENU")) sel = atoi(getenv("MENU")) & 3, page = atoi(getenv("MENU")) >> 2 & 3; else menu = 0; }   /* test hook: MENU=page*4+item (0 play, 1 options, 2 exit, 4 normal, 5 hardcore, 8 options page) */
    if (shot && menu && page == 2) { g.intro = -1; hide_hud = 1; sel = getenv("OSEL") ? atoi(getenv("OSEL")) : 0; }
    int was_hidden = hide_hud;
    int run = 1, frames = 0, fps = 0, count = 0, wmax = 0;
    long long acc[4] = {0};
    int t[8] = {0};
    for (SDL_Event e; !shot && SDL_PollEvent(&e);)          /* 1.02: presses made during loading do not act; MENU still quits */
        if (e.type == SDL_QUIT || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)) run = 0;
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
            if (key == SDLK_RETURN && !menu) { paused = !paused; psel = 0; continue; }   /* START */
            if (menu && page == 2) {                               /* settings */
                if (key == SDLK_UP) sel = (sel + O_N - 1) % O_N;
                if (key == SDLK_DOWN) sel = (sel + 1) % O_N;
                int dir = (key == SDLK_RIGHT) - (key == SDLK_LEFT), a = key == SDLK_SPACE;
                int old_fov = fov, old = opt_tilt * 1000 + opt_shake * 100 + opt_vol + opt_vib * 10000 + opt_fps * 100000 + opt_30 * 1000000;
                if (sel == O_FOV && dir) set_fov(FOVS[fov_i + dir < 0 ? 0 : fov_i + dir >= NFOV ? NFOV - 1 : fov_i + dir]);
                if (sel == O_TILT && (dir || a)) opt_tilt = dir ? dir > 0 : !opt_tilt;
                if (sel == O_SHAKE && (dir || a)) opt_shake = dir ? dir > 0 : !opt_shake;
                if (sel == O_VOL && dir) { opt_vol += dir; opt_vol = opt_vol < 0 ? 0 : opt_vol > 10 ? 10 : opt_vol; snd(SN_CLICK, 0.8f, 0, 1, 0); }
                if (sel == O_VIB && (dir || a)) { int was = opt_vib; opt_vib = dir ? dir > 0 : !opt_vib; if (opt_vib && !was) vib_pulse(150); }
                if (sel == O_FPS && (dir || a)) opt_fps = dir ? dir > 0 : !opt_fps;
                if (sel == O_CAP && (dir || a)) opt_30 = dir ? dir > 0 : !opt_30;
                if (sel == O_RESET && a) { opt_30 = 0; opt_vib = 1; opt_fps = 0; set_fov(FOV_DEF); opt_tilt = opt_shake = 1; opt_vol = 10; }
                if (fov != old_fov) { apply_fov(); save_fov(); }
                if (old != opt_tilt * 1000 + opt_shake * 100 + opt_vol + opt_vib * 10000 + opt_fps * 100000 + opt_30 * 1000000) save_options();
                if (key == SDLK_LCTRL) { page = 0; sel = 1; hide_hud = was_hidden; }
                continue;
            }
            if (menu) {
                if (key == SDLK_UP && sel > 0) sel--;
                if (key == SDLK_DOWN && sel < (page ? 1 : 2)) sel++;
                if (key == SDLK_SPACE) {                           /* A */
                    if (page) { hard = sel; load_best(); menu = 0; paused = 0; reset(); }
                    else if (sel == 2) run = 0;                    /* Exit */
                    else if (sel == 1) { page = 2; sel = 0; hard = 0; paused = 0; reset(); g.intro = -1; was_hidden = hide_hud; hide_hud = 1; }   /* a fresh field to look at */
                    else { page = 1; sel = 0; }
                }
                if (key == SDLK_LCTRL) page = sel = 0;             /* B: back */
                continue;
            }
            if (key == SDLK_LALT && !paused && g.intro < 0 && g.over <= 0) switch_gun();   /* Y: switch weapon */
            if (paused) {                                          /* 1.34: pause menu */
                if (key == SDLK_UP) psel = 0;
                if (key == SDLK_DOWN) psel = 1;
                if (key == SDLK_LCTRL || (key == SDLK_SPACE && !psel)) paused = 0;          /* B or RESUME */
                else if (key == SDLK_SPACE && mn_bg) {             /* EXIT TO MENU keeps the best distance */
                    if (g.over <= 0 && (int)(g.dist - g.run0) > best) { best = (int)(g.dist - g.run0); save_best(); }
                    snd_stop_all(); paused = 0; menu = 1; page = sel = 0;
                }
                continue;
            }
            int a = key == SDLK_SPACE || key == SDLK_t;            /* A or R1 */
            if (g.intro >= 0) { if (a) { if (hard) hi_skip(); else g.intro = -1; } continue; }   /* A skips the intro */
            if (g.over > 0 && key == SDLK_LCTRL && g.over > OVER_TEXT_T && mn_bg) { snd_stop_all(); menu = 1; page = sel = 0; continue; }   /* B: main menu */
            if (g.over > 0) { if (a && g.over > OVER_TEXT_T) { reset(); if (blood_dirty) { memset(bl_a, 0, sizeof bl_a); build_blood(); blood_dirty = 0; } } continue; }
            if (a) fire();
            if (key == SDLK_LCTRL) reload();                       /* B */
        }
        Uint8 *k = SDL_GetKeyState(NULL);
        if (g.wpn == 2 && g.mag > 0 && !menu && !paused && g.intro < 0 && g.over <= 0 && (k[SDLK_SPACE] || k[SDLK_t])) fire();   /* 1.38: full automatic */
        if (shot && frames == 20 && getenv("DIE")) {       /* test hook: DIE=type, a zombie of that type walks into the player */
            g.zed[0].type = atoi(getenv("DIE")) & 7; g.zed[0].x = g.camx; g.zed[0].z = 1.0f; g.zed[0].hp = 1; g.zed[0].st = 0;
        }
        if (shot && getenv("LIGHTHOLD")) { lg.t = (float)atof(getenv("LIGHTHOLD")); lg.kind = 0; lg.x = 200; lg.seed = 12345; lg.next = 99; }   /* test hook: hold one moment of a stroke every frame (frame cost) */
        if (shot && frames == shot - 1 && getenv("LIGHT")) { lg.t = (float)atof(getenv("LIGHT")); lg.kind = getenv("LKIND") ? atoi(getenv("LKIND")) : 0; lg.x = getenv("LX") ? atoi(getenv("LX")) : 200; lg.seed = 12345; lg.next = 99; }   /* test hook: LIGHT=seconds into a stroke at the shot, LKIND=1 sheet, LX=column */
        if (shot && frames == shot - 1 && getenv("RISE")) {   /* test hook: RISE=seconds since the digging began (negative: still asleep), RZ=distance of the grave, RTYPE=look */
            float tr = (float)atof(getenv("RISE")), zz = getenv("RZ") ? (float)atof(getenv("RZ")) : 14.0f;
            for (int i = 1; i < ZN; i++) { g.zed[i].x = g.camx + (i & 1 ? 1 : -1) * (6.0f + i); g.zed[i].z = 40 + i; g.zed[i].st = 0; }
            Zombie *q = &g.zed[0]; memset(q, 0, sizeof *q);
            q->hp = 2; q->sz = 1; q->v = 0.8f; q->z = zz; q->type = getenv("RTYPE") ? atoi(getenv("RTYPE")) & 7 : 0; q->x = g.camx + 0.4f;
            q->st = tr < 0 ? 1 : 2; q->rt = tr < 0 ? 0 : tr; q->trig = zz + SPEED * tr;
            memset(gv, 0, sizeof gv); gv[0].u = g.dist + zz; gv[0].x = q->x; gv[0].trig = q->trig; gv[0].id = 4321; gv[0].on = 1; q->box = gv[0].box = getenv("CASKET") != NULL; gv[0].type = q->type;
            q->gn = 0; q->var = gv[0].var = getenv("CVAR") ? atoi(getenv("CVAR")) & 1 : 0; q->mir = gv[0].mir = getenv("MIR") != NULL; gv[0].zi = 0;
        }
        if (shot && frames == 2 && getenv("CORNDBG")) { for (int d = 0; d < 2200; d += 50) printf("d%d corn %.2f\n", d, cornf((float)d)); }   /* test hook */
    if (shot && frames == 2 && getenv("STONEDBG")) {       /* test hook: list the stones within 40 m of the start with their hold-off radius */
            for (int c = (int)floorf(g.dist / SCELL); c <= (int)floorf((g.dist + 40) / SCELL); c++)
                for (int j = 0; j < SSLOT; j++) { float u, x; unsigned h; if (stone_slot(c, j, &u, &x, &h) && fabsf(x) < 4) printf("stone u=%.2f x=%.2f rad=%.2f\n", u, x, stone_rad(h >> 12)); }
        }
        if (shot && frames == shot - 1 && getenv("STONEDBG")) printf("camx=%.3f dist=%.2f\n", g.camx, g.dist);
        if (shot && getenv("STAG")) { int f, d; float m; if (sscanf(getenv("STAG"), "%d,%d,%f", &f, &d, &m) == 3 && frames == f) stagger((float)d, m, STG_PUSH); }   /* test hook: STAG=frame,side,strength */
        if (shot && getenv("STAGDBG")) printf("f%d camx %.2f stg %.2f lean %.2f dip %.2f\n", frames, g.camx, g.stg, stg_lean(g.stg), stg_dip(g.stg));
        if (shot && frames == 3 && getenv("HURT")) { g.hurt = 1.3f; g.hside = (float)atof(getenv("HURT")); }   /* test hook: HURT=1 or -1 (or 0.7): near-miss glow from that side */
        if (shot && frames == 3 && getenv("GUN")) { g.gun = 1; g.mag = 8; g.spare = 16; g.draw = 0; if (atoi(getenv("GUN")) == 2) { g.mag = 1; g.spare = 0; } if (atoi(getenv("GUN")) == 3) g.mag = 0; g.have = 1; if (getenv("SK")) { g.wpn = 2; g.have = 4; } if (getenv("SG")) { g.wpn = 1; g.have = 2; g.mag = atoi(getenv("GUN")) == 3 ? 0 : atoi(getenv("GUN")) == 2 ? 1 : 2; g.spare = atoi(getenv("GUN")) == 2 ? 0 : 6; if (atoi(getenv("SG")) == 2) { g.have = 3; g.smag[0] = 8; g.sspare[0] = 4; } } }   /* GUN=2: one round, no spare (the throw); GUN=3: empty magazine, 16 spare (the reload) */
        if (shot && frames == 18 && getenv("ZAT")) {       /* test hook: ZAT=z ZTYPE=t ZX=offset puts a zombie in the line of fire */
            for (int i = 1; i < ZN; i++) { g.zed[i].x = g.camx + (i & 1 ? 1 : -1) * (5.0f + i); g.zed[i].z = 30 + i; }
            Zombie *q = &g.zed[0]; memset(q, 0, sizeof *q);
            q->hp = 2; q->sz = 1; q->calm = 0; q->v = 0.05f; q->z = (float)atof(getenv("ZAT")); q->type = getenv("ZTYPE") ? atoi(getenv("ZTYPE")) & 7 : 0;
            q->x = g.camx + (getenv("ZX") ? (float)atof(getenv("ZX")) : 0); q->mir = getenv("ZMIR") ? 1 : 0;
            if (getenv("CALM")) { q->calm = 1; q->al = (float)atof(getenv("CALM")); q->wt = 99; q->wx = getenv("ZWALK") ? (q->mir ? -0.5f : 0.5f) : 0; q->wz = 0; }   /* test hook: CALM=depth it notices at, ZWALK=1 shuffling */
        }
        if (shot && frames % 40 == 20 && g.over <= 0) fire();
        if (shot && getenv("RELOADAT") && frames == atoi(getenv("RELOADAT"))) reload();   /* test hook: RELOADAT=frame presses B (use with GUN=1 and a shot before it) */
        if (shot && frames == shot - 1 && getenv("PAUSE")) { paused = 1; psel = atoi(getenv("PAUSE")); }   /* test hook: PAUSE=row */
        if (!paused && !menu) {
            if (g.over > 0) { g.over += dt; death_step(dt); }
            else {
                int st = k[SDLK_RIGHT] - k[SDLK_LEFT];
                if (shot && getenv("STEER")) { int f0, f1, d; if (sscanf(getenv("STEER"), "%d,%d,%d", &f0, &f1, &d) == 3 && frames >= f0 && frames < f1) st = d; }   /* test hook: STEER=from,to,dir steers that way in those frames */
                torch_lean += (st - torch_lean) * fminf(1, dt * 6);
                update(dt, st, shot);
            }
        }
        snd_hold = paused;
        if (sdump) { short tmp[735 * 2]; snd_mix(NULL, (Uint8 *)tmp, sizeof tmp); fwrite(tmp, 1, sizeof tmp, sdump); }   /* 735 frames = 1/60 s */

        long long a = now_us();
        if (menu) { if (page == 2) options_draw(sel); else menu_draw(page, sel); } else draw(fps, t);
        if (paused && !menu) pause_draw();
        vib_step();
        if (opt_fps && !menu && !debug && (fps > 0 || shot)) {          /* 1.28: the value only, top right */
            char f[8]; snprintf(f, sizeof f, "%d", fps);
            text(f, SW - 16 - ((int)strlen(f) * 4 - 1) * 3, 12, 3);
        }
        long long b = now_us();
        if (shot && frames + 1 == shot) SDL_SaveBMP(buf, "shot.bmp");
        long long c = now_us();
        present();                        /* with the thread on, this only waits if the last picture is still going out */
        long long now = now_us();
        if (perf && *perf == '1') {
            pf_draw += b - a; pf_wait += now - c; pf_n++;
            if (b - a > pf_max) pf_max = b - a;
            if (now - pf_mark >= 2000000) {
                pthread_mutex_lock(&pr.mu); long long us = pr.us; pr.us = 0; pthread_mutex_unlock(&pr.mu);
                printf("perf: dist %d fps %.1f draw %.1f ms (worst %.1f) show %.1f ms wait %.1f ms %s%s\n", (int)g.dist,
                       pf_n * 1e6 / (now - pf_mark), pf_draw / 1000.0 / pf_n, pf_max / 1000.0, us / 1000.0 / pf_n, pf_wait / 1000.0 / pf_n,
                       pr.on ? "async" : "sync", hard ? " hard" : "");
                fflush(stdout);
                pf_mark = now; pf_draw = pf_wait = pf_max = 0; pf_n = 0;
            }
        }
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
        if (shot && ++frames == shot) run = 0;
        /* Fixed 16.667 ms schedule; a late frame is made up on the next one. */
        next += opt_30 ? 2 * FRAME_US : FRAME_US;             /* 1.34: half rate; the game runs on real time, so speed is the same */
        if (shot) next = now;                                  /* test shots run as fast as they can */
        else if (next - now > 0) usleep((useconds_t)(next - now));
        else next = now;
    }
    if (!shot && (int)(g.dist - g.run0) > best) { best = (int)(g.dist - g.run0); save_best(); }   /* quitting mid-run keeps the score */
    if (sdump) fclose(sdump);
    pr_stop();
    snd_close();
    vib_close();
    if (pr.spare) SDL_FreeSurface(pr.spare);
    SDL_FreeSurface(buf);
    SDL_FreeSurface(canvas);
    SDL_Quit();
    return 0;
}
