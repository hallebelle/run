# Project changelog: zombie runner for Miyoo Mini v4

Last updated: 13 December 2026 (0.3)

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
- Built with a GitHub Actions workflow

## Performance
- v4, 0.1: 25 FPS (target 30). Version and rotation state at measurement not recorded
- v4, 0.2: 30 FPS (the 30 fps cap) at 7 ms per frame, feels smooth. The 7 ms is measured after the screen flip, so it includes drawing, copy to screen and flip
- Goal now: 60 FPS (16.6 ms budget; aim for about 12 ms of work). Decision on 320x240 internal resolution waits for 0.3 numbers
- v4, 0.3: not measured yet

## Planned design (suggested, not all confirmed)
- A/R1 fire, B reload; slight aim assist; headshot kills, body shots take 2-3
- Scarce ammo from pickups; score is distance; no grenades or weapon switching
- Phase changes about every 500 m. Day: grey, long view. Dusk: orange, silhouettes. Evening: blue fog. Night: muzzle flash lights the scene
- Zombies: CC0 (or similar) 3D models rendered in Blender to sprites, 3 types, under 10 MB (estimate)

## Changes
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

## Open questions
- OnionOS assumed; confirm
- v4 screen: is 640x480 stretched, centred or cut off?
- Game title

## Next steps
1. Run 0.3 on the v4; report FPS, D, B, F, T, M with stress off and on, and whether the picture tears
2. If T stays under about 12 ms with stress on: keep 640x480. Otherwise render at 320x240 and upscale
3. Then sprites (realistic zombies), time-of-day cycle, fog, pistol art, sound, rumble
4. Still open from 0.2: button mapping, difficulty, scaling feedback
