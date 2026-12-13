# Project changelog: zombie runner for Miyoo Mini v4

Last updated: 13 December 2026 (0.12)

## How to continue
Attach the project zip in a new chat and say: "Read CHANGELOG.md and continue from Next steps."
**Rule: update this file with every change to the project.**

## Goal
An original first-person endless zombie runner (genre of Into the Dead, own name, art and sounds).

## Confirmed decisions
- Realistic zombies; pistol only, no visible hand
- Pistol is a 1911 style (no maker markings), held on the right like Counter-Strike; dark blued with brown wood grips (finish suggested, not objected to)
- Worst-case stress mode (many zombies very close) was offered and declined; not needed
- Time of day cycles: day, dusk, evening, night
- Miyoo Mini v4, rendered at 640x480 for now (320x240 upscaled is the fallback if 60 fps fails)
- Target 60 fps
- Art source: option 3, models generated in Blender here (original, no outside assets or licences). Can be swapped for better models later without code changes
- Built with a GitHub Actions workflow
- Scenery: three backgrounds, open field, graveyard and forest, built one at a time, open field first
- More realistic ground, scenery and sky wanted. Ground is open grass, no track (decided)

- Corn field layout (0.11, replaces the broken rows of 0.10): clear paths between tall corn walls, with more paths left and right that the player reaches by running through the corn. Corn does not block, hurt or stop bullets
- Forest (0.12): the scenery flips every 500 m, field then forest then field and so on, until the graveyard is added. The transition is a short fence before the forest, and the forest is visible while still in the corn (treeline on the horizon, tall trunks over the corn). Forest stays night. Reference image supplied by me: tall dark trunks running off the top, fog glow between them, pale grass at ground level, zombies standing in open ground
- Night with thick fog, reference image supplied by me (dark blue-purple sky, moon glow, dirt path). Day, dusk and evening come later

## Performance
- v4, 0.10: not measured. Desktop, 600 frames: CPU time 0.92 s with full corn, 0.79 s half, 0.69 s off (about 0.4 ms per frame for full corn). Estimate on the v4: 2-4 ms
- v4, 0.1: 25 FPS (target 30). Version and rotation state at measurement not recorded
- v4, 0.2: 30 FPS (the 30 fps cap) at 7 ms per frame, feels smooth. The 7 ms is measured after the screen flip, so it includes drawing, copy to screen and flip
- Goal now: 60 FPS (16.6 ms budget; aim for about 12 ms of work)
- v4, 0.5 (16-bit sprites, row spans): 59-60 FPS. Stress off: D 3.2, B 1.4, F 1.9, T 6.8, M 6.9, G 2.4, S 0.5, P 0.2 ms. Stress on: D 4.5, B 1.4, F 1.9, T 7.8, M 7.9, G 2.4, S 2.0, P 0.2 ms. Start-up quite fast. About 4 ms left under the 12 ms aim. Biggest single part of D is now the ground (G 2.4)
- v4, 0.9: not measured yet. Expect G about the same as 0.5 (2.4 ms): the same number of pixels is written, the sky is now a lookup per pixel pair instead of a fill. On the desktop the old and new sky plus ground cost the same (about 90-100 us)
- v4, 0.8: pistol P 0.5 ms with stress on (reported); the other lines were not reported
- v4, 0.7: not measured yet. P may rise slightly (larger sprite)
- v4, 0.6: not measured yet. Expect P of about 0.5-1 ms (real pistol sprite, about 25,000 visible pixels per frame)
- v4, 0.4 (sprites), stress on: 59-60 FPS; D 5.0-6.3, B 1.4, F 1.7, T 8.2-9.5, M 8.2-11.5 ms. Sprites cost about 3 ms more than the 0.3 boxes on the device, though on the desktop they cost the same (the A7 cache is the likely reason). Worst frame was close to the 12 ms aim, so no room left for pistol, scenery and night effects
- v4, 0.3: 59-60 FPS; D 2.6, B 1.4, F 2.0, T 6.0, M 6.6 ms with stress on (confirmed). No tearing
- Decision (from 0.3): keep 640x480, 32-bit for now. Fallbacks if 0.5 is not enough: draw near sprites at half horizontal resolution; then render the 3D scene at 320x240 and upscale. About 10 ms of headroom, but sprites, full-screen light effects and sound must fit in roughly 6 ms more to stay under the 12 ms aim

## Planned design (suggested, not all confirmed)
- A/R1 fire, B reload; slight aim assist; headshot kills, body shots take 2-3
- Scarce ammo from pickups; score is distance; no grenades or weapon switching
- Phase changes about every 500 m. Day: grey, long view. Dusk: orange, silhouettes. Evening: blue fog. Night: muzzle flash lights the scene
- Zombies: Blender-rendered sprites, 3 types (done in 0.4, 6.4 MB). Source is an original procedural model, see Art pipeline
- Pistol: rendered sprite, 6 frames (done in 0.6, 1.1 MB), see Art pipeline
- Scenery (suggested): open field (ground and sky done in 0.9), graveyard (mist, trampled grass and gravel, low gravestones, crosses, dead trees, church or mausoleum far away), forest (needle and leaf ground, trunks only near the camera, canopy band across the top)
- Scenery objects stay outside about +-6 m so the +-5 m steering range is clear; near objects sparse and few big sprites per frame (overdraw is the cost risk)
- Scene changes by world distance (done in 0.12): each ground row is a world distance, so a row switches texture when its distance passes the boundary, dithered over 10 m. The graveyard will slot into the same scheme
- Time of day through palettes: ground and sky are palette driven, so blending phases is cheap; muzzle-flash light at night can brighten the ground palette for a few frames. Zombies and pistol need a cheap light multiplier in the blit (about 0.3-0.5 ms, estimate)

## Art pipeline
- Pistol (0.7): `tools/pistol_render.py OUT_DIR` ray-marches an original 1911-style model (numpy + Pillow, no Blender) into `pistol_00..06.png` (384x394 RGBA). `tools/pack_pistol.py RENDER_DIR assets` writes `assets/pistol.ps` (RGB565, key 0xF81F, 2 MB). Frames: 0 idle, 1 fire, 2 recoil, 3 slide returning, 4 reload mag out, 5 reload mag in, 6 empty (slide back). The canvas covers screen x 272-656, y 150-544; `pistol()` in main.c depends on this
- Scene (0.9): `python3 tools/scene_gen.py field|forest assets [PREVIEW_DIR]` (numpy, Pillow, scipy, about 2 s, fixed seed) writes `assets/field.sc`: ground rip-map 256x512 at 32 texels per metre (8 m x 16 m tile), 64 colours; cloud density image 512x201 and sky row colours. File layout is in the script header. `main.c` constants GW GH GLU GLV TPM NG SKW SKCOL must match the script. The format holds several phases (day, dusk, ...); only phase 0 (day) exists. To change the look: edit `make_field_ground`, `make_forest_ground`, `make_sky` or `sky_colours`, re-run. `forest.sc` (0.12) has the same layout but an empty sky; the game takes only its ground, and the sky and fog from `field.sc`, so the fog colour must stay the same in both
- Fence (0.12): `python3 tools/fence_gen.py OUT_DIR` draws 12 weathered panels (two posts, rails, some broken) and writes `assets/fence.zs` (same layout as `corn.zs`) and `fence_preview.png`. Posts are 1.6 m apart
- `tools/zombie_blender.py`: builds the zombie in Blender (ellipsoid body parts, procedural skin and cloth materials, posed per frame) and renders RGBA PNGs. Run: `blender -b -P tools/zombie_blender.py -- TYPE walk|die FRAMES OUTDIR SAMPLES` (TYPE 0 walker, 1 heavy, 2 runner). Blender 4.0 from apt; no denoiser in that build
- `tools/pack_zombies.py RENDER_DIR assets`: grades, downsamples to 210x330 (150 px/m), adds 3 more mip levels, writes `assets/zombieN.zs` (RGB565, key colour 0xF81F = transparent)
- Per type 12 frames: 0-7 walk cycle, 8-11 fall. About 2.2 MB per type with mips, 6.4 MB total
- To change the look: edit the Blender script, re-render all 36 frames (about 4 min at 48 samples on one core), pack
- Game loads `assets/` from the working directory at start; if missing, it falls back to the old box zombies

## Changes
### 0.12 (forest, scene change at 500 m)
- Request: add the forest next, with a scene transition at 500 m: a short fence before entering the forest, and the forest visible when nearing 500 m from the cornfield
- Scenes by world distance (`forestf()` in main.c): field up to 500 m, forest 500-1000 m, field again, repeating. Ramps in metres from the boundary: corn thins out from -40 to -12 (leaving the forest: +12 to +40), trunks thicken from -30 to +10 (leaving: -10 to +30), ground texture dithers from -5 to +5, horizon treeline from -40 to -10 measured 60 m ahead, so the treeline shows from about 100 m before the boundary. Everything runs off the one function, so the graveyard can be added to it
- Fence: 12 broken panels (`assets/fence.zs`) across x = -11 to +11 at 497 m (3 m before the boundary, repeated at 1497 m and so on), with a 3.2 m gate in the middle and about 12% of panels missing. It is scenery: like the corn, it does not block or stop bullets, so at the edges the player runs through it
- Forest ground: new `assets/forest.sc` (dark mossy litter, needles, sticks, pale grass tufts). `load_scene` now fills a `Ground`; the field supplies the sky and fog. Rows in the blend zone choose per pixel pair between the two grounds (noise table `dth`)
- Trunks: vertical bark strips with a round profile and a bark texture (`trunk()`), 15-22 m tall so they run off the top of the screen, radius 0.17-0.41 m, at |x| from 6.4 to 14 m (clear of the +-5 m steering range), drawn to 44 m in the same far-to-near list as zombies and depth-tested against the corn walls. They use softer fog (scale 16 m instead of 8 m) so the forest is visible from far. Trunks do not block or hurt
- Horizon: two layers of dark pine silhouettes (`far_forest`) replace the far corn band, appearing one by one as the forest nears; the corn band hands over in blocks of 8 columns
- Zombies and the ammo box spawn anywhere across +-4.5 m in the forest (no corn paths)
- X: VEG 2 everything, 1 walls and trunks (no stalks), 0 none
- `--shot N START CAMX` test hook: start at a distance and camera x (desktop only)
- If `forest.sc` is missing the game behaves like 0.11 (no forest, fence or thinning)
- Tested: desktop build with real SDL 1.2 (dummy video driver), no warnings with -Wall -Wextra; ASan and UBSan sweep over 42 runs (starts 0 to 100000 m, including both sides of 500, 1000, 1500 and 2500; camera at -5, 0, +5); `field.sc` regenerated byte-identical; screenshots every few metres from 400 to 540 m. Desktop draw time (per-stage timer): 1.2 ms in the field (1.3 in 0.11), 0.8 ms in the forest. ARM compile is syntax-only (`-fsyntax-only` with the Makefile flags, no warnings), not linked. Not tested: the v4, leaving the forest at 1000 m by eye, steering through the fence in play
- Known: the pines are blocky cone silhouettes; trunks are plain poles with little variety; no grass tufts as sprites (the ground has them painted on); forest to field at 1000 m has no fence; the pale grass band from the reference is not there yet
### 0.11 (corn paths, night, fog)
- Feedback on 0.10: corn moved toward the camera (stalks near the aim line were pushed aside and slid back in, and could jump sides when steering); corn needs a clear path; lighting and layout should follow the reference image
- Stalks no longer move aside (only a 2 cm sway)
- Paths every 5 m at x = -5, 0, +5, each 3.7 m wide; walls 1.3 m thick, 3.1 m tall, with random breaks. Walls are textured planes (`walls()` in main.c, `assets/wall.cw` from `tools/wall_gen.py OUT_DIR`); loose stalks stand inside them, drawn to 10 m
- Sprites are depth-tested against the walls (`zb`)
- Night: new `field.sc` (dark path, night sky), moon glow built at start, zombies, corn and pistol darkened once at load (flash frame stays bright), pale eyes on zombies 3-28 m away
- Fog is now exponential (clear to 1.5 m), thicker near the ground on the walls
- Zombies spawn on the player's path, about 30% on a neighbouring one, and push through the corn when near
- X: VEG 2 walls and stalks, 1 walls only, 0 no walls or stalks
- Tested: build against a stub SDL with ASan and UBSan, runs up to 3000 frames with steering, screenshots centre, inside a wall, side path, rotated; run without `wall.cw`. Desktop CPU time for 600 frames about 0.53 s (0.10) and 0.68 s (0.11). Not tested: real SDL, ARM build, the v4
- Known: near walls look blocky; walls are flat planes, visible when very close; a zombie behind a wall is hidden but can still be shot
### 0.10 (corn field)
- Ground: dry soil with furrows and fallen leaves (`tools/scene_gen.py`, same file format)
- Far wall of corn and tassels on the horizon, built at start in `main.c` (`build_band`, `far_corn`)
- Stalks: 12 variants in `assets/corn.zs` from `tools/corn_gen.py OUT_DIR` (same layout as zombie files). Rows 1.6 m apart with gaps, drawn to 13 m, sorted with zombies and ammo box, slight sway. Stalks ahead part around the aim line; very near ones swipe past
- X cycles corn density: VEG 2 full, 1 half, 0 off
- Tested: desktop build with real SDL 1.2, sanitizers over 900 frames, screenshots normal and rotated. Not tested: ARM build, the v4
- Not done: rustle sound; leaves do not react on contact. Far zombies (beyond 13 m) draw in front of the far corn wall

### 0.9 (step 9: open-field ground and sky)
- Ground: grass texture as a rip-map (width and height halved separately, 4 x 7 levels), 32 texels per metre at full size, tile 8 m across and 16 m deep, 64 palette colours. Each screen row picks its level from the ground one pixel covers, so far ground is smooth instead of shimmering. Palettes are fogged per row as before; rows beyond the fog distance are one fill
- Sky: grey overcast cloud image (512 columns of 2 px, wraps sideways) drifting 2 columns per second; one 64-colour palette per row between a thin-cloud and a dense-cloud colour. Clouds shrink toward the horizon and fade into the fog colour, so the horizon stays seamless
- New `assets/field.sc` (578 KB) from `tools/scene_gen.py`. The fog colour is now read from it (same value as before, 120/128/132). If the file is missing or invalid, the old noise ground and gradient sky are used
- Nothing else changed: zombies, pistol, HUD, controls, no track
- Tested: build against a stub SDL (no SDL 1.2 headers in the session) with ASan and UBSan, no warnings from `main.c` with -Wall -Wextra; screenshots normal, rotated, a long run, without `field.sc` and with a truncated one; sky wrap at three drift times (no seam); range test of the ground and sky routines with distances to 200 km and camera at +-5.2 m; desktop time of old vs new sky plus ground. Not tested: ARM build (no ARM compiler), the v4
- Not done: scenery objects, horizon silhouette, sun or moon, contact shadows, time-of-day palettes, graveyard and forest
### 0.8 (pistol pose)
- Feedback on 0.7 from the v4: too angled and too high. Now yaw 11 (was 21), pitch 1 (was 5), roll -2 (was -4), 50 px lower; recoil and reload poses follow
- Only `pistol.ps` and the render script changed. Not tested on the v4
### 0.7 (1911 pistol on the right)
- New 1911-style model: flat slide with rear serrations, spur hammer, beavertail, thumb safety, slide stop, trigger guard and trigger, checkered wood grips. No hand
- Moved to the lower right, muzzle angled toward the aim dot; small side-to-side bob added
- Slide stays back when the magazine is empty
- Ammo counter moved to bottom left so it does not cover the grip
- Tested: desktop build with real SDL 1.2, one in-game firing screenshot with sanitizers, frame previews. Not tested: rotated mode, ARM build, the v4
### 0.6 (step 6: pistol art)
- Real pistol sprite replaces the box placeholder: seen from behind and above, slide, sights with white dots, hammer, grip running off the bottom edge. No hand
- Firing: flash frame, then recoil, then slide returning (about 0.12 s, driven by the existing kick timer). Reloading: pistol rolls and dips with the mag out, then mag in, then back (1.2 s, same as before). The mag itself is barely visible, only the pistol tilt shows it
- The front sight now sits just below the aim dot
- New file `assets/pistol.ps`; if it or the zombie assets are missing, the old box pistol is used
- Drawn 1:1 with row spans, works in both rotation modes
- Tested: build against a stub SDL (no SDL 1.2 headers in the session) with sanitizers, no warnings from `main.c`; screenshots of idle, fire flash, recoil, reload, and rotated mode. Desktop P timing about 0.1 ms. Not tested on the v4, and ARM compile not checked here (no ARM compiler in the session)
- Not done: pistol shadow or night lighting (colours are baked for day), shell ejection, mag drop visible, no sound
### 0.5 (step 5: sprite speed)
- Timing display now has 8 lines: D draw, B copy, F flip, T total, M worst, then the split of D: G ground and sky, S zombies and ammo box, P pistol, HUD and the timing text itself
- Sprites stay 16-bit (RGB565) in memory instead of being converted to 32-bit: half the memory traffic, no conversion at start-up. Expanded to 32-bit only when drawn
- Each sprite row stores its first and last visible column; the blitter skips transparent edges. Desktop count in the stress scene: pixels visited per frame 109,000 -> 31,000
- Needs the usual 32-bit screen layout (red 16, green 8, blue 0); otherwise it falls back to the box zombies
- Colour: 565 expansion makes sprites up to 3% darker than 0.4, not visible
- Desktop draw time over 1500 frames, stress on: about 420 us -> 360 us (PC cannot show the cache effect)
- Tested: desktop with sanitizers in both rotation modes, run without `assets/` (fallback), screenshot, ARM syntax check. Not tested on the v4
- Expectation (estimate): D back to about 3-4 ms with stress on. Unmeasured

### 0.4 (step 4: zombie sprites)
- 3 zombie types (walker, heavy, runner) drawn as pre-rendered sprites: walk animation, fall animation on death, fog blend by distance, red flash on hit, correct in the rotated mode
- Types only differ in look and animation speed; speed, hit boxes and damage are unchanged
- Sprites are picked from mip levels and sampled nearest at draw time. Colours are baked for day; time-of-day tinting is still to do
- Makefile `package` now copies `assets/`; zip layout unchanged otherwise
- Estimate only: on the desktop (same conditions) the draw time is the same as 0.3 with box zombies, so I expect D of about 2-3 ms on the v4 with stress on. Not measured on the v4
- Tested: desktop build with sanitizers, screenshots (normal, stress, rotated), asset loading. Not tested on the v4
- Not done: ground shadow under zombies, attack animation, blood on hit beyond the flash, the look is rough (see Known issues)
### 0.3 (step 3: 60 fps test)
- Frame cap changed from 30 to 60 fps (16.667 ms schedule, microsecond clock instead of millisecond ticks)
- On-screen timing under the FPS number, in ms: D draw, B copy to screen, F flip, T total work, M worst frame in the last second
- Y toggles a stress test: zombies stay 3-15 m away and never hit you, to measure sprite cost (the old placeholder zombies, so real sprites will cost differently)
- Nothing else visible changed; resolution still 640x480, 32-bit
- Tested: desktop build with sanitizers, headless screenshots (normal and stress), ARM syntax check. Not tested on the v4
- Note: the zip of 0.2 was named 0.1.2 by mistake; its source was 0.2
### 0.2 (step 2)
- 3 hearts, 1.5 s protection, shake and red border after a hit
- Centre aim dot; A/R1 fire, B reload; dead centre is a headshot (1 shot), otherwise 2 shots; no vertical aim
- 8-round magazine, 16 spare (max 32); yellow ammo boxes give 8
- Placeholder pistol with recoil, flash, reload dip
- Game over with distance and best (saved to best.txt); A restarts
- Speed: rotation done while drawing, ground at half horizontal resolution, fog colours precomputed, frame timing fixed
- Screen shows FPS and, below it, work time per frame in ms
- Tested: desktop build with sanitizers, headless screenshots. Not tested on the v4

### 0.1.2
- 0.1.1 game runs on the device (reported by me)
- Miyoo build now rotates the picture 180 degrees by default; SELECT still toggles; desktop build is not rotated

### 0.1.1 (build fix)
- GitHub build of 0.1 failed: toolchain variables were empty in the Docker image, so the PC `gcc` was used
- Makefile now locates the ARM compiler and its sysroot itself
- Not yet confirmed by a successful GitHub run

### 0.1 (step 1 prototype)
- C + SDL 1.2: scrolling perspective ground with fog, D-pad steering, 14 placeholder zombies
- Distance (top left), FPS (top right), 30 fps cap
- START pause, SELECT rotate picture 180 degrees, MENU quit (Y: stress test since 0.3)
- No collisions or shooting yet
- Makefile, Onion app files, `.github/workflows/build.yml` (toolchain image `ghcr.io/onionui/miyoomini-toolchain:latest`)
- Tested: desktop build and one headless screenshot on Linux
- Not tested at release: GitHub workflow, Miyoo cross-build, anything on the device

## Build
- GitHub: push, then download the `ZombieRun-miyoo` artifact from the Actions run
- Desktop: `make desktop` (needs SDL 1.2 dev package)
- Install: unzip so that `App/ZombieRun` sits on the SD card root

## Known issues
- Ground is drawn in pixel pairs (half horizontal resolution): near ground shows blocks about 5 px wide at the bottom edge. The ground tile repeats every 8 m sideways and 16 m ahead (not obvious in grass, may show once objects sit on it)
- Sky: the horizon is a straight haze line (no silhouette strip yet); no sun, moon or lighting; ground and sky colours are for day only
- Zombie look is not convincing and the walk movement is wonky and basic (reported on the v4, 0.5). Left for later: new model, better animation
- Muzzle flash has hard edges (sprites have no partial transparency); the mag is not visible during reload
- Zombie look is "clay mannequin" up close (primitive-based model); fine at distance in fog, rough when near. A better model could replace it if wanted
- Zombies have no shadow, no attack animation; the fall frames show a corpse tipping back, then it vanishes after 0.6 s

## Open questions
- OnionOS assumed; confirm
- v4 screen: is 640x480 stretched, centred or cut off?
- Game title

## Next steps
1. Run 0.12 on the v4: report FPS and the timing lines with VEG 2, 1 and 0 (stress on) in the corn and in the forest (start the run and reach 500 m, or ask for a build that starts at 480 m). Walls count in S. Say how the transition looks and feels (fence, treeline, trunks, fog, seeing zombies)
2. Tune from that feedback; contact shadows for zombies
3. Time-of-day palettes (day, dusk, evening; night done in 0.11), muzzle-flash light on the scene
4. Graveyard (ground, objects), added to the scene order; tune the forest (grass band, trunk variety, ground fog)
5. Sound, rumble
6. Zombie model and animation upgrade (look and movement), when Blender is available again
7. Still open from 0.2: button mapping, difficulty, scaling feedback
