# Project changelog: zombie runner for Miyoo Mini v4

Last updated: 13 December 2026 (0.4)

## How to continue
Attach the project zip in a new chat and say: "Read CHANGELOG.md and continue from Next steps."
**Rule: update this file with every change to the project.**

## Goal
An original first-person endless zombie runner (genre of Into the Dead, own name, art and sounds).

## Confirmed decisions
- Realistic zombies; pistol only, no visible hand
- Time of day cycles: day, dusk, evening, night
- Miyoo Mini v4, rendered at 640x480 for now (320x240 upscaled is the fallback if 60 fps fails)
- Target 60 fps
- Art source: option 3, models generated in Blender here (original, no outside assets or licences). Can be swapped for better models later without code changes
- Built with a GitHub Actions workflow

## Performance
- v4, 0.1: 25 FPS (target 30). Version and rotation state at measurement not recorded
- v4, 0.2: 30 FPS (the 30 fps cap) at 7 ms per frame, feels smooth. The 7 ms is measured after the screen flip, so it includes drawing, copy to screen and flip
- Goal now: 60 FPS (16.6 ms budget; aim for about 12 ms of work)
- v4, 0.4: not measured yet (check start-up time too: it now reads 6.6 MB and converts it)
- v4, 0.3: 59-60 FPS; D 2.6, B 1.4, F 2.0, T 6.0, M 6.6 ms with stress on (confirmed). No tearing
- Decision: keep 640x480, 32-bit for now. About 10 ms of headroom, but sprites, full-screen light effects and sound must fit in roughly 6 ms more to stay under the 12 ms aim

## Planned design (suggested, not all confirmed)
- A/R1 fire, B reload; slight aim assist; headshot kills, body shots take 2-3
- Scarce ammo from pickups; score is distance; no grenades or weapon switching
- Phase changes about every 500 m. Day: grey, long view. Dusk: orange, silhouettes. Evening: blue fog. Night: muzzle flash lights the scene
- Zombies: Blender-rendered sprites, 3 types (done in 0.4, 6.4 MB). Source is an original procedural model, see Art pipeline

## Art pipeline
- `tools/zombie_blender.py`: builds the zombie in Blender (ellipsoid body parts, procedural skin and cloth materials, posed per frame) and renders RGBA PNGs. Run: `blender -b -P tools/zombie_blender.py -- TYPE walk|die FRAMES OUTDIR SAMPLES` (TYPE 0 walker, 1 heavy, 2 runner). Blender 4.0 from apt; no denoiser in that build
- `tools/pack_zombies.py RENDER_DIR assets`: grades, downsamples to 210x330 (150 px/m), adds 3 more mip levels, writes `assets/zombieN.zs` (RGB565, key colour 0xF81F = transparent)
- Per type 12 frames: 0-7 walk cycle, 8-11 fall. About 2.2 MB per type with mips, 6.4 MB total
- To change the look: edit the Blender script, re-render all 36 frames (about 4 min at 48 samples on one core), pack
- Game loads `assets/` from the working directory at start; if missing, it falls back to the old box zombies

## Changes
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
- Zombie look is "clay mannequin" up close (primitive-based model); fine at distance in fog, rough when near. A better model could replace it if wanted
- Zombies have no shadow, no attack animation; the fall frames show a corpse tipping back, then it vanishes after 0.6 s

## Open questions
- OnionOS assumed; confirm
- v4 screen: is 640x480 stretched, centred or cut off?
- Game title

## Next steps
1. Run 0.4 on the v4: report FPS, D B F T M with stress on and off, start-up time, and how the zombies look and move
2. Pistol art (same pipeline: Blender, frames for idle, fire, slide back, reload), then roadside objects and sky
3. Time-of-day cycle (day, dusk, evening, night) by tinting sprites and palettes
4. Sound, rumble
5. Still open from 0.2: button mapping, difficulty, scaling feedback
