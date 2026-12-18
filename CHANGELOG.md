# Project changelog: zombie runner for Miyoo Mini v4

Last updated: 19 December 2026 (0.42)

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
- 0.13 (my request): trees must not look like they slide when steering; bigger, more realistic trees and trunks; this build the player cannot die (test build: `#define GOD 1` in main.c, set 0 to restore hearts and game over)
- 0.16 (my request): more realistic horror scenery and background; I asked for all five proposed steps in one go (grade and moonlight, ground fog and contact shadows, better forest, finer ground, atmosphere). Graveyard still to come
- 0.17 (my request): add the graveyard, reviewed first, then "go". Reference image supplied by me: full moon behind a huge bare tree, thick fog between rows of dark gravestones and crosses, wet mossy ground with dead leaves. My answers to the review: a plain 500 m block after the forest (field, forest, graveyard, then the field again); stones placed at random, not in strict rows, with fairly tight gaps; the moon disc in every scene but not too big; all four steps at once
- 0.18 (my request): more realistic zombies with a game screenshot as style reference, reviewed first. Same build for all types (the fastest looked small, the heavy too bulky), height about 1.9 m, then "go". Three types: man in bloodied shirt, man in dark suit and tie (slow), woman in blouse (runner). Original models
- 0.28 (my request): a more realistic, eerie graveyard and more realistic tombstones; reviewed first, then "do all four, go": (1) tombstones, (2) graveyard dressing (crypt, iron railing, flowers, open grave, lantern), (3) ground (wet mud, grave plots, leaf litter), (4) atmosphere (giant tree before the moon, crows, more distant stones)
- 0.19 (my request): more zombie variation and female zombies, reviewed first, then "go" with the 8-look plan: 4 men and 4 women, women about 1.80 m (blouse woman stays 1.87 m, not re-rendered). Same build rule kept, speed no longer tied to the look. Roster in the table in `main.c` (`ZT`)
- Night with thick fog, reference image supplied by me (dark blue-purple sky, moon glow, dirt path). Day, dusk and evening come later
- 0.20 (my request, reviewed first, then "go"): HUD laid out like my reference screenshot (distance and best top left, ammo top centre); ammo shown as one total; no aim dot; no pause icon; no health bar, only a direct collision kills, with a brush-past zone; god mode removed

- 0.21 (my request): more realistic eerie scenery, denser forest, more fog; reviewed first, then "go". Trunks on the path are solid but harmless (push aside); zombies should stay readable to about 18 m. Order: steps 1-3 first (dense forest, canopy, layered fog), then 4 (twisted and leaning trees on the horizon, darker sky, rare still figure that fades) and 5 (smoother chapel, farmhouse, moss)
- 0.23 (my request, reviewed first, then "do all 5 go"): more realistic scenery, background and sky. Five steps: sky, horizon objects, moonlight on the scenery, ground, depth layers. Review found: blocky flat clouds with a plain moon disc, stair-stepped farmhouse and chapel, repeating ground with one saturated moss green, little depth between the near scene and the horizon
- 0.24 (my request, reviewed first, then "build all the steps, go"): realistic ammo pickup, an airdrop crate with a green flare; the player starts empty-handed and gets the pistol from the first crate. Defaults I accepted from the review: empty hand means nothing on screen (still no visible hand); the first crate gives the pistol and one full magazine (8 loaded, no spare), later crates give +8 spare as before; crate frequency about the same (every 15 s or so)

- 0.25 (my request, reviewed first, then "go"): wake-up intro facing the burning crashed helicopter, turn, run. No moon in the intro (read as intro only). The intro with the helicopter plays on every run, replays included; A skips it
- 0.26 (my request, first item of an improvement list): more realistic helicopter wreckage. Reviewed first, then "go" for all three steps: a Blender-rendered 3D model at higher resolution, ground contact (furrow, scorch, debris), fire and smoke tied to the wreck's openings
- 0.27 (my request, reviewed first, then "go with all three"): fog looked like a layer instead of proper fog. Three steps: one fog by distance and height for everything, drifting clumps with depth, moonlight in the fog. Zombies stay readable to about 18 m

- 0.29 (my request): remove the "follow the green flare" text; on game over the zombie comes very close to the face and blood splashes on the screen

- 0.31 (my request, reviewed first, then "all four go"): open field with an electrical tower line, night tone like the other scenes. Added as a fourth scene and put first; the corn stays
- 0.32 (my request): bigger round hay bales and a tractor in the open field, scarecrows in the corn, tilted and nearly fallen trees in the forest
- 0.34 (my request): the tilted fallen trunks and the graveyard tree looked unrealistic (odd position, branches too long); wanted more realistic trees and thicker trunks in the forest
- 0.36 (my request): the horizon and the far background looked floating, and the ground seemed to disappear near the horizon
- 0.35 (my request): the jump looked like the screen stretching instead of a real jump, and the fence looked brand new instead of rundown old wood
- 0.33 (my request): zombies come out of graves in the graveyard; one single long fence when entering and when leaving the forest, with a jump animation as the player crosses it

- 0.38 (my request): when reloading, the gun should point upward and tilt to the side so removing and inserting the magazine is much more visible
- 0.39 (my request, reviewed first, then "go but skip the stalk sway"): more realistic cornfield, because 0.38 looked like a picture of a row of corn trees. Four steps agreed (layered walls, see-through gaps, new stalk art, variety); wind sway of the stalks left out

- 0.40 (my request): better gun flash when firing; better blood and the head exploding when shot

- 0.41 (my request): after a full map cycle (2000 m) the zombies get more aggressive and start attacking the player when he dodges them, but not all zombies

- 0.42 (my request, first item of a new list): no hunched zombies; all of them stand up and walk straight

## 0.42
- All 8 looks re-rendered upright. In the `T` table of `tools/zombie_blender.py`: `lean` .14-.36 -> .02 (torso pitch; the head counter-rotates with it, so it is level too), `drop` .03-.07 -> .015 (hips no longer sag with bent knees), `tilt` -.20..+.28 -> 0 (the sideways head loll is gone). Everything else is as in 0.41: arms still reach forward, same legs and stride logic, same wounds, same clothes, same sprite size and file layout (`assets/zombie0..7.zs`, 4.0 MB each)
- `main.c`: the stride numbers in `ZT` changed because the script scales each look to its height and the upright body needs a different scale: 1.04 -> 1.009, 0.83 -> 0.820, 1.76 -> 1.655, 1.72 -> 1.626, 1.31 -> 1.269, 0.67 -> 0.659, 1.16 -> 1.115, 0.61 -> 0.578 (the values the script prints). Heights are unchanged (1.78-1.93 m)
- `main.c`: the headshot position in the fall frames (`HFALL`) is now a table per look (`HFALL[SPR_TYPES][4][2]`), replacing the shared table plus `HFDY`. The upright body moves the head by 0-3 px sideways and 0-11 px down in frames 16-19, measured from the eye positions of old and new renders (old value plus the measured shift)
- Re-render: `blender -b -P tools/zombie_blender.py -- TYPE 0,1,...,19 OUTDIR 20` for TYPE 0-7 (about 100 s per type on one core, Blender 4.0.2 from apt), then `python3 tools/pack_zombies.py OUTDIR assets`
- Not changed on purpose: `assets/close.zc` (the death close-up face), which is a separate render; hunters still face forward while moving sideways. The runners (types 2 and 3) are upright too now, so they read less like sprinters; if wanted, a little lean for those two only is `lean` in their `T` entries (try .08)
- Tested: desktop build with real SDL 1.2, no warnings with -Wall -Wextra; AddressSanitizer + UBSan, 300 frames each from 0, 1010 and 1500 m with a shot, no reports; in-game line-up of all 8 looks at 6 m (all upright); headshot at 5 m for looks 0, 3 and 7 (cut sits on the head). Not tested: ARM build, the v4, how the walk reads in motion (feet sliding with the new strides), the fall frames of every look by eye, FPS (sprite size and cost unchanged)
- Tune: `lean`, `drop`, `tilt` per look in the `T` table of `tools/zombie_blender.py`; after any change re-render, re-pack and copy the printed strides into `ZT`

## 0.41
- Hunters (`Zombie.hs`, `Zombie.rx`; `place()` and `walk()` in `main.c`): the level is `(g.dist + z of the spawn) / CYCLE_M` (2000 m), so nothing changes before 2000 m. From level 1 a new zombie is a hunter with a chance of 30 % (level 1), 45 %, 60 % (cap, level 3 and up); the rest still walk straight as in 0.22. Reading of my request: one cycle = the four scenes = 2000 m, and the effect grows with every further 2000 m. If I meant 4 cycles = 8000 m before it starts, change the `lv > 0` test in `place()` to `lv > 3` and use `lv - 3` in the two formulas
- A hunter only reacts when the player is more than `HUNT_DODGE` 0.7 m off its line and it is closer than `HUNT_SEE` 22 m. After `HUNT_REACT` 0.35 s of seeing that, it steers sideways toward the player at `hs` m/s: 1.7 m/s at level 1, +0.4 per level, cap 3.2 (each +-15 %). The player steers at 4.5 m/s, so a hard dodge still wins, but a half-hearted one gets followed. It stops correcting in the last 1.4 m, so a late dodge still works. A zombie that was shot staggers (sideways speed x0.2). Sideways steps are blocked by path trunks and the +-`XLIM` edge. Hunters also walk 6 % faster per level (cap +30 %)
- No new art: a hunter looks like any other zombie and still faces forward while it moves sideways. A cue (red eyes, a different walk) would need a Blender re-render
- Tested: desktop build with real SDL 1.2, no warnings with -Wall -Wextra. Headless simulation (60 s of a player swinging left and right, AddressSanitizer + UBSan, no reports): at 500 m no hunters; at 2500 m 2 of 14 hunters, top sideways speed 1.65 m/s; at 8500 m 7 of 14, 3.26 m/s; normal zombies moved sideways 0.0000 m. Not tested: ARM build, the v4, feel in play, a screenshot of a hunter in action
- Tune: share and speed in `place()` (the `15` per level, cap `60`, `1.3f + 0.4f * lv`, cap `3.2f`); `HUNT_*` defines at the top of `main.c`

## 0.40
- Muzzle flash (all code, no new assets; `flash_back`, `flash_front`, `glow_add`, `disc_add` in `main.c`): additive, lasts `FLASH_T` 0.085 s, different every shot (`g.fseed`). Warm halo and a wash of light over the scene ahead (only with `fx` on, L1), ragged burst of 10 tapering spikes (long one along the barrel), hot white core, 7 sparks, warm light on the gun's own pixels, then 8 smoke puffs that curl off and rise (1 s) and the empty brass case flipping out to the right. `g.since` is the time since the shot. Muzzle point in the gun frames: `MUZ_X` 104, `MUZ_Y` 136. The baked flash in pistol frame 1 stays underneath
- Gore (`gore[]`, 300 particles, world space so it stays put when you run or steer; hidden behind corn via `zb`): droplets with streaks and wet shine (a drop that lands often becomes a ground splat that dries after 3 s), flesh and bone chunks that bounce, red mist puffs. Drawn by `gore_draw()` after `world()`
- Body hit (1 damage): spray toward the camera from the chest, small mist; the killing body shot is bigger with flesh chunks. Hit flash on the zombie shortened to 0.08 s
- Headshot (dead centre, always kills): `q->gib`. The head is cut out of the sprite (`hole_*` in `sprite()`: ragged edge, the lower part of the circle filled with torn red neck), burst of 4 mist puffs, 40 drops, 16 fast fine drops, 9 chunks, and the neck pumps blood for 0.8 s of the fall (`spurt()`). Head position: walking frames from `eye[]`, falling frames 16-19 from the table `HFALL` plus `HFDY` per look (read off the sheets by eye, not measured by a tool; check that the hole sits on the head for all 8 looks)
- Corpses stay a little longer: 0.9 s (was 0.6), 1.2 s if headless
- Close kills (under 8 m): blood lands on the lens (`screen_gore()`, up to 9 ragged blots with drips, 1.9 s)
- Test hooks (`--shot N START CAMX`): `GUN=1` gives the pistol, `ZAT=z ZTYPE=t ZX=offset ZMIR=1` puts a zombie in the line of fire at frame 18; the test shot fires at frame 20, so N 21-45 shows the effect
- Tested: desktop build with a stand-in for SDL 1.2 (no SDL headers in this chat), no warnings, normal and `-DDEFAULT_FLIP=1` builds, screenshots of headshots (types 0, 3, 5, 7, mirrored, 3 to 7 m), a body hit and the flash over time. Not tested: real SDL, ARM build, the v4, AddressSanitizer, FPS
- Cost to watch on the v4: the flash does additive fills for about 5 frames per shot (wash 250x200 px plus halo), so a dip right after a shot is possible; L1 (`FOG 0`) drops the wash. Gore is a few hundred small rects for about 1.5 s per kill
- Tune: flash size and length in `flash_front` (spike `len`, `FLASH_T`); amount of blood in `head_burst` and `chest_burst`; blot size in `screen_gore`; head cut size is `hole_rx` 21 and `hole_ry` 24 in `zombie()`

## 0.39
- My request: more realistic cornfield. Cause in 0.38: each wall was one flat picture (two planes 1.3 m apart, the same 16 m texture, a straight top and hard vertical cuts at every break), so it slid past like a poster. Reviewed first, then \"go but skip the stalk sway\"
- Layered walls: a wall is now four planes (`WPL`, offsets `POFF` +-0.62 and +-0.21 m from the middle). Planes 0 and 3 are the outer faces (variants 0-1: separate plants with ears, tassels, some yellowed, dead or broken ones, gaps between plants); planes 1 and 2 are darker inner planes (variants 2-3: lower, denser). The stalks now parallax against each other as you pass
- Breaks: every plane breaks on its own (`plane_cell_gap`, outer 16 %, inner 9 %, plus the thinning toward the forest per plane), and next to a break the plane thins out in 14 cm clumps over 0.55 m (`plane_thin`) instead of ending in a straight cut. Plane results are cached (`pgc`), because they are asked for every screen column. The old `wall_gap` is gone
- `tools/corn_art.py` (new, Pillow only): draws one plant: ribbon leaves with a ruffled edge, lit and shaded halves and a pale midrib, ribbed stem with nodes, ear in its husk with silk, tassel with specks; kinds green, dry, dead (tattered) and broken (bent over)
- `tools/wall_gen.py` rewritten on top of it: `assets/wall.cw` is now `CW02` with 4 variants (1.0 MB), about 2 s. `main.c` loads 4 variants
- `tools/corn_gen.py` rewritten: `assets/corn.zs` has 12 plants (same layout, 210x330): 0-5 lean left, 6-11 lean right; per side 0-2 healthy, 3 yellowed, 4 dead, 5 broken. Plants stand 0.66-0.96 m outside each outer face (both sides, `STEP` 0.9 -> 0.75 m) and use the frames that lean over the path; about 60 plants per frame instead of 25. Mix per plant: 70 % healthy, 10 % yellowed, 10 % dead, 10 % broken
- Not done on purpose: wind sway or rustle. The tiny 2 cm sway of the loose stalks that exists since 0.10 is unchanged
- Tested: desktop build with real SDL 1.2 (no warnings), screenshots at 560, 700, 760, 850 and 940 m with the camera at -1.5, 0 and 1.5 m, AddressSanitizer + UBSan 4 x 400 frames from 560, 760, 940 and 990 m (no reports). Not tested: ARM build, the v4
- Known: very close to the camera the wall planes are magnified blocks (64 texels per metre), as before. Stalk sprites also use the old 16-bit sprite path

## 0.38
- My request: reload view. The pistol now tilts up (muzzle up, canted about 55 degrees the other way, top leaning right, grip toward the lower left) so the magazine well and the magazine are in full view while the old magazine comes out and the new one goes in
- First 0.38 draft leaned the gun the wrong way (looked mirrored); fixed with negative roll in `RL` (a real re-render, not a flipped picture, so the slide stop and trigger stay on the correct side)
- `tools/pistol_render.py`: reload frames 4 and 5 re-rendered with the new pose (`RL`), two frames added: 7 (halfway into and out of the tilt) and 8 (magazine clear of the grip). `pistol.ps` now has 9 frames (2.6 MB), `tools/pack_pistol.py` packs 9
- `main.c`: `PIS_FRAMES` 9. Reload timeline (1.2 s, unchanged length): 0-0.12 tilt (7), -0.28 mag half out (4), -0.55 mag clear (8), -0.68 new mag rising (4), -0.88 mag going in (5), -1.05 tilt back (7), then slide returns (3). The old 30 px dip is now 8 px, because the tilted frames are drawn in place
- Tested: frames rendered and checked as pictures at the in-game position (canvas 384x394, nothing clipped). Not tested: the game build itself (no SDL in this chat, so the C change was not compiled; it is a few lines in `pistol()`), ARM build, the v4

## 0.37
- My request: the graveyard still did not feel like a realistic old graveyard; add a graveyard exit gate and a forest exit fence
- Stones lean (`lean_sheet()`, at load), sink up to 16 cm, have dead grass at the foot (within 18 m), are denser and come closer to the path (1.7 m)
- Graveyard ground palette shifted to dead turf and soil (`build_scene()` now runs after the sheets load)
- Exit gate: same iron railing and pillars 3 m before the graveyard ends; stones, trees and props stop there (`gravef`)
- Forest exit fence already existed since 0.33; moved from 14 to 22 m before the forest ends and made paler so it is noticed. Gate made paler too
- Tested: desktop SDL 1.2 build and screenshots. Not tested: ARM build, the v4 (FPS with the extra grass)

## 0.36
- Cause: (1) the ground was not drawn beyond `FAR_Z` (45 m), the rows below the horizon were one flat fog-coloured rectangle (`nfog`); (2) ground fog was about 98% at 30 m, so the last stretch had no texture or tone; (3) `pylons()` (tower line and the low treeline) was drawn after `horizon_fog`, so it stayed deep dark with a hard flat bottom edge on the light band
- Ground now drawn out to `GFAR` 130 m (new define, `nfog` uses it; `FAR_Z` unchanged for zombies and items). Palette fog in `build_scene` is multiplied by 0.86 (up to 25 m) rising to 0.98 (120 m), so far ground keeps a little tone and texture and runs into the horizon haze
- `pylons()` is now called before `horizon_fog()`: towers, wires and the low treeline are fogged and their feet melt into the haze. Low treeline alpha 255 (was 190), fading out over the lowest 10 px (hard bottom edge gone)
- Not changed: ridges, `far_lone`, `far_forest`, `far_graves` (already drawn before the haze), sky, near fog, zombie fog
- Tested: desktop build with real SDL 1.2 (dummy video driver), no warnings; screenshots before and after in the field (100 m), forest (1100 m), graveyard (1600 m); AddressSanitizer + UBSan 150 frames from 100, 495, 1010, 1600 m (no reports); desktop time for 600 frames the same within noise (about +10 ground rows, 10-130 m). Not tested: ARM build, the v4 (FPS, how the horizon reads on the real screen)
- Tune: if the far ground is too light or too dark, change the 0.86 / 0.12 factors in `build_scene` (lower = more ground colour); if the treeline is too faint or too strong, change the 255 in `pylons()`; `GFAR` can go up to about 200 m (smoother, but the far texture may shimmer)

## 0.35
- Jump: the camera now really rises. New `eyeh` (EYE plus `hop_h()`, set each frame in `draw()`) replaces `EYE` in everything drawn above the ground (zombies, trunks, canopy, stones, fence, corn walls, grass, crate, gate, tomb houses). Only the ground is re-projected for the higher eye (`hop_view()` now runs right after the ground, before anything else is drawn, so it is exact), so tall things keep their true shape and you look down on them. Before, the finished picture was stretched, which also stretched zombies and trunks. The ground tables (rows, fog, palettes, `ground_glow`) still use `EYE`. Hop timing and height unchanged (`HOP_T` 0.8 s, `HOP_H` 0.5 m); the pistol lag is as before
- Fence (`tools/fence_gen.py` rewritten, needs numpy, scipy, Pillow, about 8 s; `assets/fence.zs` replaced, same layout and size 1.5 MB): grey-brown silvered wood with streaked grain, knots, dark cracks, ragged board ends, posts that lean up to 6 px and have snapped, slanted or rotted tops, wet dark feet, moss on top edges and low on posts, rusty nail runs, sagging rails (up to 15 px) that stick out past the posts, a dirt film, shadows between parts. Still no missing or dropped rails (one unbroken fence); 15% of panels have a diagonal brace (was 22%). `main.c` tint and rim light for the fence are unchanged
- Tested: desktop build with a stub SDL, screenshots before, during and after the hop at the first fence, old and new side by side, AddressSanitizer + UBSan 400 frames from 990 and 1470 (no reports from the game). Not tested: real SDL, ARM build, the v4 (FPS in the hop: only the ground rows are copied now, so it should be cheaper than 0.33; how the new fence reads in the fog on the real screen; second fence not viewed after the change)

## 0.34
- Trunks (`trunk()`): about 1.5x thicker (radius 0.30-0.63 m, was 0.20-0.44; big old trees up to about 1 m; dead trees x0.95, was x0.8; path trunks x0.85, was x0.75). Limbs thicker (about 1.5x) and tapered more gently; dead-tree limbs 1.2x (was 1.7x) and get shorter toward the top so the outline is conical, not a web
- Path trunks are wider, so the push-aside and the zombies' trunk check use the trunk's own radius (`path_rad()`, at least the old 0.55 / 0.7 m)
- Leaning trees (`fallen_tree()` rewritten, kind 18, same placement rules, foot now 11.8-14.4 m from the centre line): no more stiff 40-64 degree log with a root plate. It is now a normal tree (bark, root flare, limbs, crown) leaning 12-27 degrees that bows back toward upright (`force_lean`, `toff()`); 2 in 3 lean toward the path, 1 in 4 is a dead snag. Pass-through scenery as before
- Graveyard tree (`build_ftree()` rewritten): thick bole 38 px at the root tapering to 6 px, bent; 7 main limbs 32-44 px (were up to 84 px with 5 generations of long thin forks); every limb is three bent pieces that taper, with a side twig and a fork, each generation clearly shorter. Moved to the right (trunk axis about x 450, was centred) with its foot a little lower in the mist. Giant trees close to the path (kind 7): radius 0.8-1.2 m (was 0.62-0.98), limbs no longer 2-3x longer
- Tested: desktop build with real SDL 1.2 (no warnings), screenshots in the forest and graveyard, forced leaning trees in a test build, AddressSanitizer + UBSan 5 runs of 1500 frames (starts 1000, 1300, 1480; camera -5, 0, 5), no errors; desktop time for 900 frames unchanged (no slower). Not tested: ARM build, the v4 (FPS in the forest with thicker trunks, feel of the wider push-aside)

## 0.33
- Graves: in the graveyard 45% of new zombies (only those placed 26+ m ahead, at most 4 buried or rising at once) start buried (`st` 1) in a new grave (`gv[]` ring of `GVN` 24, `spawn()` wraps `place()`). A fresh mound with a stone behind it is drawn (`grave_site()`, item kind 19); at 17-23 m (`trig`) the zombie digs out over `RISE_T` 2.2 s (`st` 2): drawn lower and clipped at the ground line (`sclip` in `sprite()`), soil heap and thrown clods (`grave_dirt()`), then it walks as before. Afterwards the grave stays as an open hole. A buried zombie cannot be shot; a rising one can after 1.2 s. Scenery only otherwise: no collision until it walks
- Fence: now one long unbroken fence across the whole width (no gate, no gap, 53 panels), 3 m before the forest and `FENCE_EXIT` 14 m before the forest ends (in the forest, 11 m before the graveyard railing). `next_fence()` finds both. `tools/fence_gen.py` re-run: panels have no missing or dropped rails (`assets/fence.zs` replaced)
- Hop: the player jumps each fence on its own (`g.hopping`, starts 1.6 m before it, `HOP_T` 0.8 s up and down, `HOP_H` 0.5 m, then a 0.22 s dip on landing). `hop_view()` redraws the finished picture as if the eye were higher: rows below the horizon are stretched about it (exact for ground, tall objects stretch a little at the top of the hop). Works on whole rows, so the flipped build is the same. The pistol lags down a little during the hop
- Tested: desktop build with a stub SDL (its `SDL_FillRect` must honour the rectangle), screenshots of the hop at both fences and of the rise at several stages, AddressSanitizer + UBSan 3000 frames from 990, 1470 and 1520 m. Not tested: real SDL, ARM build, the v4 (FPS in the hop: the stretch copies about 280 rows of 2.5 KB for 1 s per fence; zombie counts in the graveyard)

## 0.32
- New `tools/farm_gen.py assets` (numpy + Pillow, ray-marched original models, about 100 s): `assets/bales.zs` (2 views, roll 2.2 m high; was 1.3 m), `tractor.zs` (2 views, old red tractor with cab), `scarecrow.zs` (2 looks, about 4.1 m with its pole so it stands above the 3.1 m corn). About 1.1 MB together. If `bales.zs` is missing the old small bales are drawn; missing tractor or scarecrow files just leave them out
- Tractor: one per 110 m (`TRCELL`), first at about 36 m on the right, 13-14 m to the side, drawn 1.15x; no bales within 7 m of it
- Scarecrow: one per 40 m (`SCCELL`), inside a corn wall
- Falling trees (`fallen_tree()` in main.c, drawn in code): 40-64 degrees from upright, root plate and snapped branches, candidate every 6 m (`FTCELL`), foot 11.2-13.7 m from the centre line, 3 in 4 fall toward the path
- All three are scenery: pass-through, no collisions, bullets go through. At the far left or right of the steering range a low part of a leaning trunk can pass through the view
- Tested: desktop build with a stub SDL (no SDL headers in this session), screenshots, AddressSanitizer + UBSan (30 runs, plus the new files missing), flipped build matches. Desktop CPU time for 900 frames, 0.31 -> 0.32: field 2.59 -> 2.68 s, corn 3.19 -> 3.14, forest 3.89 -> 4.11 (+6%). Not tested: real SDL, ARM build, the v4

## 0.31
- Scene order: open field, corn, forest, graveyard, 500 m each (cycle 2000 m). `SC_PYLON` is the open field; `SC_FIELD` still means the corn
- Grass clumps, round bales and leaning fence posts: new `tools/grass_gen.py assets` writes `assets/grass.zs` (pass-through, no collisions). Posts at 12 m each side, bales beyond them
- Tower line far off across the horizon behind a low treeline (my request: background, not along the path); it never gets closer. Drawn in code (`pylons()`)
- Ground: forest litter recoloured as dry turf at load; fog 25% thinner in this scene
- X (VEG) thins the grass: 2 full, 1 half, 0 off
- Tested: desktop build, screenshots, AddressSanitizer + UBSan around the scene changes. Not tested: ARM build, the v4 (FPS, start-up time)

## 0.29
- Removed the start hint "FOLLOW THE GREEN FLARE"; crate messages (PISTOL, +8 ROUNDS) stay
- Death: the killer's face (its own look, one of 8) lunges in over 0.2 s, trembles and creeps closer; blood hits from about 0.15 s and drips; GAME OVER at 1.5 s (was 1 s), A restarts from then
- New asset `assets/close.zc` (4 MB): render with `CLOSE=1 blender -b -P tools/zombie_blender.py -- TYPE 0 DIR 32` for TYPE 0-7, then `python3 tools/pack_close.py DIR assets`
- Test hook: `DIE=type ./zombierun-desktop --shot N` (dies at frame 20)
- Tested: desktop build and headless screenshots. Not tested: ARM build, the v4 (FPS of the death view, start-up time)

- 0.30 (my request): more sunken, bloodier and gorier zombie face

## 0.30
- Death close-up only (`assets/close.zc` re-rendered, all 8): deeper sockets with eyes set back, hollow cheeks and temples, torn open wounds with bone and teeth, glossy wet blood running from eyes, wounds and scalp; wounds mirrored/shifted between types. Changes are behind `CLOSE` in `tools/zombie_blender.py`; walking sprites and `main.c` unchanged
- Tested: desktop build, headless screenshot. Not tested on the v4

## Performance
- v4, 0.39: not measured. Desktop (CPU time per frame, 900 frames minus 300, minimum of 4, 0.38 -> 0.39): corn at 760 m 5.8 -> 6.3-6.4 ms (+0.5 ms, about +9 %, noise about 0.3 ms). Profile: `walls` 0.40 -> about 0.6 ms (4 planes instead of 2), `sprite` calls per frame about 38 -> 63 with the same total sprite time. If the v4 is short of time: raise `STEP` back to 0.9 or draw stalks on one side only (`for side` loop in `main.c`), or drop to 3 planes (`WPL`, `POFF`)
- v4, 0.27: not measured. Desktop (CPU time per frame, median of 5, DEFAULT_FLIP=1, 0.26 -> 0.27): field 3.65 -> 3.15, forest 3.94 -> 3.53, graveyard 3.30 -> 2.33 ms (the old ribbon, ground patches, banks and wisps cost more than the new fog). Not proof for the A7: walls and trunks now do fog work per pixel
- v4, 0.24: not measured. Desktop (CPU s for 100 frames incl. start-up, crate hidden / far / near): field 0.35 / 0.34 / 0.35-0.49, forest 0.44-0.57 / 0.45-0.51 / 0.46-0.49, graveyard 0.32 / 0.33 / 0.35, all within noise (noise about 0.05 s); so about +0.1-0.5 ms per frame while the crate is within about 10 m, nothing measurable when it is far. Worst case is the smoke and the ground light close to the crate (areas grow with 1/z^2; both fade out under 6 m). L1 (`FOG 0`) switches off the smoke and the ground light; crate, glow and sparks stay on. `crate.zs` is 318 KB. Estimate on the A7: 3-4 times the desktop figure
- v4, 0.23: not measured. Desktop (uncapped frame time, 1500 frames, noisy by about 0.3 ms): field 3.5 -> 4.0, forest 4.9 -> 5.5, graveyard 3.3 -> 3.8 ms, about +0.5 ms (+13%). Parts (ablation, each within noise): ridges and lone trees about 0.15, sky light and edge lighting about 0.2, the rest small. L1 (`FOG 0`) switches off the ridges, lone trees, mist and the puddle moon; the sky, the horizon objects and the rim light stay on. Estimate on the A7: +3-4 ms, so the forest is still the risk
- v4, 0.21: not measured. Desktop (CPU s for 600 frames incl. start-up, 0.20 -> 0.21): field 1.24 -> 1.66, forest 1.11 -> 1.87, graveyard 0.88 -> 1.21. Forest is about +1.3 ms per frame on the desktop, perhaps 4-5 ms on the A7 (estimate): 60 fps is at risk. L1 switches off fog banks and wisps
- v4, 0.19: not measured yet. Zombie assets 32.2 MB (eight sheets of 4.0 MB; was 12.3 MB), so start-up reads about 20 MB more from the card; the draw cost per zombie is the same (same sprite size), but eight sheets instead of three may cost more cache misses on the A7 (estimate). Desktop: no change in the timing lines within noise
- v4, 0.17: not measured yet. Desktop (per-stage timer, 500 frames): forest unchanged from 0.16 within noise (sky and ground 0.15, far and mist 0.75, world 0.47, vignette 0.16 ms); graveyard is cheaper than the forest (far and mist 0.41, world 0.34-0.43 ms) because it has no pine treeline; field about the same as 0.16. Start-up reads 6.6 MB more from the card (`graveyard.sc` 2.1, `stones.zs` 1.4, `gate.zs` 2.9 MB) and builds one more palette set; on the desktop +6 ms. Expect the graveyard on the v4 to be no slower than the forest
- v4, 0.16: not measured yet. Desktop (CPU time per frame, 1500 frames): 0.15 about 2.1-2.4 ms; 0.16 about 3.2-3.4 ms. Of the +0.8-1.0 ms, about 0.8 ms is the FOG effects (mist, vignette, far details), which L1 switches off (`FOG 0` on screen); the rest is the pines, shadows and larger ground texture. Expect roughly 3-4 times that on the A7. If 60 fps fails, press L1 first, then tell me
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

- v4, 0.18: not measured yet. Zombie assets 11.8 MB (was 10.5 MB); sprites are 225x345 (was 210x330) and figures cover more pixels than the old walker and runner, so S may rise a little (estimate)

## Planned design (suggested, not all confirmed)
- A/R1 fire, B reload; slight aim assist; headshot kills, body shots take 2-3
- Scarce ammo from pickups; score is distance; no grenades or weapon switching
- Phase changes about every 500 m. Day: grey, long view. Dusk: orange, silhouettes. Evening: blue fog. Night: muzzle flash lights the scene
- Zombies: Blender-rendered sprites, 3 types (done in 0.4, 6.4 MB). Source is an original procedural model, see Art pipeline
- Pistol: rendered sprite, 6 frames (done in 0.6, 1.1 MB), see Art pipeline
- Scenery (suggested): open field (ground and sky done in 0.9), graveyard (mist, trampled grass and gravel, low gravestones, crosses, dead trees, church or mausoleum far away), forest (needle and leaf ground, trunks only near the camera, canopy band across the top)
- Scenery objects stay outside about +-6 m so the +-5 m steering range is clear; near objects sparse and few big sprites per frame (overdraw is the cost risk)
- Scene changes by world distance (done in 0.12, three scenes since 0.17): each ground row is a world distance, so a row switches texture when its distance passes the boundary, dithered over 10 m
- Time of day through palettes: ground and sky are palette driven, so blending phases is cheap; muzzle-flash light at night can brighten the ground palette for a few frames. Zombies and pistol need a cheap light multiplier in the blit (about 0.3-0.5 ms, estimate)

## Art pipeline
- Corn (0.39): `python3 tools/corn_gen.py assets` writes `assets/corn.zs` (12 plants) and `corn_preview.png`; `python3 tools/wall_gen.py assets` writes `assets/wall.cw` (`CW02`, 4 variants) and `wall_preview.png`. Both use `tools/corn_art.py` (Pillow only, no numpy needed for the sprites, a few seconds). Delete the two preview pictures before packing
- Pistol (0.7): `tools/pistol_render.py OUT_DIR` ray-marches an original 1911-style model (numpy + Pillow, no Blender) into `pistol_00..06.png` (384x394 RGBA). `tools/pack_pistol.py RENDER_DIR assets` writes `assets/pistol.ps` (RGB565, key 0xF81F, 2 MB). Frames: 0 idle, 1 fire, 2 recoil, 3 slide returning, 4 reload mag out, 5 reload mag in, 6 empty (slide back). The canvas covers screen x 272-656, y 150-544; `pistol()` in main.c depends on this
- Graveyard (0.17): `python3 tools/scene_gen.py graveyard assets [PREVIEW_DIR]` writes `assets/graveyard.sc` (same layout as forest.sc, seed 2028; field.sc and forest.sc are unchanged and byte-identical). `python3 tools/stone_gen.py assets` (numpy, Pillow, scipy, about 4 s) draws 16 gravestones (arched, pointed, chamfered, shouldered, broken, tall, wide, two crosses, ring cross, obelisk; 128 px per metre, canvas 1.25 x 1.625 m) into `assets/stones.zs`. `python3 tools/gate_gen.py assets` draws 10 iron railing panels (150 px per metre, canvas 1.7 x 2.4 m) and 2 stone gate pillars into `assets/gate.zs`. Previews are written next to the output (`stones_preview.png`, `gate_preview.png`; delete them before packaging)
- Scene (0.9, changed in 0.16): `python3 tools/scene_gen.py field|forest assets [PREVIEW_DIR]` (numpy, Pillow, scipy, about 6 s, fixed seed) writes `assets/field.sc`: ground rip-map 512x1024 at 64 texels per metre (8 m x 16 m tile, 5 x 8 levels; was 256x512 at 32), 64 colours; files are 2.1 MB each (were 0.6 MB); cloud density image 512x201 and sky row colours. File layout is in the script header. `main.c` constants GW GH GLU GLV TPM NG SKW SKCOL must match the script. The format holds several phases (day, dusk, ...); only phase 0 (day) exists. To change the look: edit `make_field_ground`, `make_forest_ground`, `make_sky` or `sky_colours`, re-run. `forest.sc` (0.12) has the same layout but an empty sky; the game takes only its ground, and the sky and fog from `field.sc`, so the fog colour must stay the same in both
- Crate (0.24): `python3 tools/crate_gen.py OUT_DIR` (numpy, Pillow, scipy, about 3 s) draws 3 frames of 256 x 160 px at 128 px per metre (2.0 m x 1.25 m, ground line 4 px above the bottom) and writes `assets/crate.zs` (same layout as `stones.zs`, 318 KB) and `crate_preview.png` (delete it before packaging). Frames: 0 olive supply crate, open, lid propped behind, ammo boxes inside; 1 the same with a pistol on the ammo boxes (shown while the player has no gun); 2 collapsed parachute (cords run to the crate side). The art is already lit green from the flare, no tint is applied at load. No shadow is baked in (the game draws one). The stencil text is generic \"AMMO\", no real markings. `main.c` uses frames 0-2 (`crate.n` must be 3)
- Fence (0.12, rewritten 0.35): `python3 tools/fence_gen.py OUT_DIR` (numpy, scipy, Pillow) draws 12 rundown panels (two leaning posts, sagging rails, cracks, moss, rusty nails) and writes `assets/fence.zs` (same layout as `corn.zs`) and `fence_preview.png`. Posts are 1.6 m apart
- `tools/zombie_blender.py`: original zombie model, posed and rendered per frame. Run: `blender -b -P tools/zombie_blender.py -- TYPE FRAMES OUTDIR SAMPLES` (TYPE 0 walker, 1 heavy, 2 runner; FRAMES 0-19). Blender 4.0 from apt, about 1 min per type at 20 samples. STRIDE in `walk()` in main.c must match the script
- `tools/pack_zombies.py RENDER_DIR assets`: grades, downsamples to 210x330 (150 px/m), adds 3 mip levels and eye positions, writes `assets/zombieN.zs` (layout in the script header)
- Per type 20 frames: 0-15 walk, 16-19 fall. About 3.9 MB per type (0.18)
- 0.18 model: separate skin, torso and sleeves, collar, trousers, shoes, sculpted head, hair and eyeballs; `T` table sets height and pose per type and the script scales each to it. Canvas 1.5 x 2.3 m, foot 0.23 m, sprites 225x345 (this replaces the 210x330 above). Blender takes about 2.5 min per type at 20 samples on one core
- 0.19 looks: types 0-2 are unchanged files from 0.18 (not re-rendered); types 3-7 were rendered with the same script (`blender -b -P tools/zombie_blender.py -- TYPE 0,1,...,19 OUTDIR 20`, about 2 min per type on one core, Blender 4.0.2 from apt, needs network to install) and packed with `python3 tools/pack_zombies.py RENDER_DIR assets` (writes only the types found in RENDER_DIR). New in the script: `kind`, `hair` (man, long, ponytail, bob, bald, hood), `fore` and `sleeve` (how far the sleeves reach), `skirt`, `barefoot`, `hipk` keys in the `T` table, hood shell, skirt loft, bare upper arms. Printed strides of the new types (1.724, 1.310, 0.670, 1.160, 0.606) are the ones in `ZT` in main.c; if a type is re-rendered with other stride values, copy the printed number
- Game loads `assets/` from the working directory at start; if missing, it falls back to the old box zombies

## Changes
### 0.28 (realistic graveyard and tombstones)
- Tombstones (`tools/stone_gen.py`, rewritten): 24 markers (was 16) drawn as lit height fields (bevelled slabs, a revolved urn, a modelled angel), moon from the right and above plus a thin rim light. Three stone types (pale limestone, dark slate, rough granite) and weathered wood. Each has a visible top and one dark side face (thickness), chipped edges, cracks cut into the surface, deep-cut lettering that is partly worn away (generic "R.I.P." style texts, no names), incised borders, rain streaks, a damp dark foot, black algae under the top, muted lichen and moss, and sits in a mound of earth with dead grass and leaves. Frames: 0 arch, 1 gothic, 2 chamfer, 3 shoulder, 4 broken, 5 tall arch, 6 wide round top, 7 cross, 8 ring cross, 9 obelisk, 10 angel, 11 box tomb, 12 urn on pillar, 13 toppled stone, 14 wooden cross, 15 low crooked wooden cross, 16 framed granite arch, 17 slate gothic, 18 granite shoulder, 19 cross with a broken arm, 20 child's stone, 21 sunken tilted stone, 22 pillar with ball, 23 gable top. Canvas 160 x 240 (was 160 x 208); `stones.zs` is 2.4 MB (was 1.4 MB)
- Frame choice by weight (`STW`, `stone_frame`: slabs common, crosses fairly common, statues rare) and per-kind size (`stone_scale`); angel, tomb, urn, obelisk and ring cross stay near life size
- Dressing (`tools/grave_props_gen.py`, new): `assets/crypt.zs` (2 tomb houses: a mausoleum with pediment, pilasters and barred door, a smaller one with stepped roof; cold light behind the bars), `assets/props.zs` (0 open grave with spoil heap, shovel and plank, 1 fresh mound with leaning wooden cross and dead wreath, 2 flat slab with dead flowers, 3 candle lantern, 4 and 5 broken iron railing). Item kinds 12 (tomb house, one candidate per 80 m, 9.8 to 11.8 m off the path, drawn up to 70 m, fogged less than stones as a landmark) and 13 (props: a candidate per 7 m, railing panels every 1.8 m at 17 m to each side, drawn up to 46 m). The lantern (kind 13, frame 3) flickers and lights the ground (`lantern_glow`, three `blob()` calls)
- Ground (`make_graveyard_ground` in `tools/scene_gen.py`): the blue puddles became dark wet mud (`paint_wet`, only the largest patches show a little streaked cold sky); the flat slabs that looked like blurry cracks became grave plots with a kerb, a head step and moss, plus sunken graves; leaf litter has a few warmer leaves. The moon in the wet patches is weaker (`puddle_moon`: 100 instead of 170, bluer). Only `graveyard.sc` was regenerated; field and forest are unchanged
- Atmosphere: the giant dead tree stands in front of the moon (`build_ftree`, `moon_tree`: a mask built once, drawn as a silhouette with a lit edge, moves slowly with parallax; the moon shows through the twigs). The chapel moved to the left (`sx` 70). Crows (`crows()`, shared with the field) also circle over the graveyard. Distant stones per layer 56 to 84 (`NFG`)
- Code: `SPR_FRAMES` 24, the zombie eye block is read only for 20-frame sheets (`SPR_ZOMBIE`); item array 560; the symbol `crypt` clashed with libc so the sheet is `tombh` in code (file stays `crypt.zs`)
- Tested: desktop build with -Wall (no warnings), screenshots every 20 m from 1010 to 1490 m and close shots of stones, lantern, tomb and the moon tree; desktop frame cost in the graveyard 900 frames 2.35 s (0.27) to 2.48 s (+5%). Not tested: ARM build, the v4 (FPS, start-up time with 3.8 MB more sheet data, how the stones read on the real screen), the GitHub workflow, open grave and fresh mound in play (the generators work and the items are placed, but I did not frame a shot of them)
### 0.27 (proper fog)
- One fog model (`build_fog`, `fog_zd`, `fog_q`; FOG_BASE, FOG_LOW): amount by distance, density by height (thick at the ground, thinner higher). Used by ground, corn walls (per pixel), trunks (per row, crowns and limbs too), sprites (per row) and flat shapes. Ground palettes are baked per scene (field 0.85, forest 1.0, graveyard 0.9). `fog_dm` thins it in the corn and graveyard
- Fog colour is the `field.sc` value plus 8, 10, 13 (was: separate paler mist colours over a darker fade colour)
- `horizon_fog` fades the lower sky and far scenery, with a slowly moving uneven top (replaces the fixed horizon strip)
- `puff`: fog clumps at real distances (2.5-30 m), drifting sideways, depth-sorted with zombies, trunks and stones; 6 shapes made at start. Replaces ground patches, fog banks and wisps
- Moonlight: the fog is brighter toward the moon (`fcol`, `fog_at`, `ground_glow`)
- `sprite()` now takes the distance and a fog strength; `softfog`, `soft_k` and the feet-only `spr_mist` are gone
- L1 (`FOG 0`) switches off horizon fog, clumps, moon glow and vignette; distance and height fog stays
- Tested on desktop only: screenshots of three scenes and the intro; flipped and unflipped pictures match; AddressSanitizer run over several distances with no reports. Not tested: GitHub build, Miyoo

### 0.26 (realistic helicopter wreckage)
- New original wreck model (no outside assets): rounded hull with dents, crushed nose, torn door and roof openings, cracked windscreen frames, seats and dash inside, engine and gearbox under a torn roof, mast with a hub and four rotor blades (one hanging limp to the ground, one bent, two snapped), tail boom broken in two with cables, the rear section lying on its side with a fin and bent tail rotor, one bent skid and one buried, torn spars and flaps, and a ground furrow with berms, a dirt pile at the nose, scorched earth and scattered panels and blade pieces (all in one sprite; edges fade out into the game ground)
- Sprite is now 640x240 and holds two images: lit by the fire and lit by the moon only. The game mixes them per pixel with a flicker, so the fire plays on the hull. If only the RGBA part is in the file (old format) the lit image is drawn plain; a missing file skips the intro as before
- Fire and smoke now come from the real openings: cabin, roof tear, engine, a fuel fire at the nose (three tongues) and the tail break; taller, narrower tongues with a hot core, sparks from the roof, smoke columns from the engine and the cabin
- To re-render: `blender -b -P tools/heli_blender.py -- OUT 72 2 fire` and again with `cold` (about 75 s each on one core), then `python3 tools/heli_gen.py OUT assets`. Copy any changed numbers from `OUT/emit.txt` into the `HELI_*` defines in `main.c`
- Tested: desktop build with -Wall -Wextra (no warnings in the new code), AddressSanitizer + UBSan at seven moments of the intro (0.1 to 4.2 s) with no reports, old-format and missing `heli.rgba`, screenshots at 1.2, 2.0, 3.6 s; desktop frame cost of the intro about the same as 0.25. Not tested: ARM build, the v4 (FPS in the intro, flicker by eye), GitHub workflow, A to skip
### 0.25 (wake-up intro at the crash)
- 4.3 s: eyes open with one blink, blur clears, view rises; burning wreck with nine zombies closing in (they cannot kill); from 3.5 s a turn to the right (pan across wreck, side and game views with motion blur); then speed builds over 0.7 s. Distance, spawns and the hint timer wait for the intro
- (0.26) Wreck: `tools/heli_blender.py` models and renders it in Blender (apt `blender`, Cycles on CPU, no denoiser in that build); `tools/heli_gen.py RENDER_DIR assets` packs the two renders into `assets/heli.rgba` (640x240, fire-lit RGBA + moon-only RGB). Fire and smoke are live `blob()` calls anchored to the `HELI_*` numbers in `main.c` (printed in `emit.txt` by the render script). If the file is missing the intro is skipped
- (0.25, replaced in 0.26) `tools/heli_gen.py` drew the wreck as flat polygons (460x200)
- Test hook: `INTRO=seconds ./zombierun-desktop --shot N`
- Tested: desktop build, no -Wall warnings; screenshots at 0.55, 2.8, 3.9 s and after the handover. Not tested: ARM build, the v4 (FPS during the intro, especially the turn), motion by eye, A to skip, sanitizers
### 0.24 (airdrop crate, green flare, empty-handed start)
- Request: realistic ammo pickup that looks like an airdrop crate with a green flare; no weapon at the start, the pistol comes from the first crate
- Start: `g.gun` is 0. No pistol is drawn, A and B do nothing, the ammo counter is hidden. A hint \"FOLLOW THE GREEN FLARE\" shows for the first 9 s while empty-handed (my addition; remove the `else if (!g.gun && g.time < 9)` block in `hud()` if unwanted)
- First crate (`new_box(1)`): 40 m ahead, within +-3 m of the player's line (in the corn on the path); it shows a pistol on the ammo boxes (frame 1). Taking it gives the pistol and a full magazine (8, no spare), the pistol rises from the bottom in 0.45 s (`g.draw`; no firing or reloading while it rises), a 0.3 s green flash (46/256 at the start), \"PISTOL\" under the counter for 2 s. After that every crate gives +8 spare (max 32, as before) and shows \"+8 ROUNDS\". Game over and restart: empty-handed again
- Later crates (`new_box(0)`): 60-80 m ahead (`BOX_FAR`; were 45-65), x as before (`lane_x` 20% side lane, +-4.5 m in the forest and graveyard), now picked at the box's own distance and re-rolled up to 10 times if a path trunk stands within 1 m (`trunk_at`). Pickup radius 0.8 m as before
- Crate (`ammobox()`, new block before `world()`): crate and parachute sprites (`crate.zs`, parachute on a random side), contact shadow, ground fog at the feet, fog 55% as strong as for zombies. Flare on the crate: a stick with a flickering green halo (`blob`, a soft ellipse on pixel pairs, not drawn where a nearer corn wall stands), a wide faint bloom, a white-hot core, 7 rising sparks, a green pool of light on the ground (3.4 m radius, perspective ellipse, fades out under 6 m), and a smoke column of 18 puffs rising 12 m (5.5 m under the forest canopy), widening and drifting right, fading with distance (40% at 90 m) and out under 6 m. The crate is in the sorted item list from 100 m (`BOX_VIS`), so trunks and zombies in front of it hide it correctly; the sprite itself shows from 45 m, the glow and smoke from 100 m
- HUD font: letters F, L, W, H and the plus sign added to `GLYPH`
- Test hooks: `--shot N START CAMX BOXZ BOXX` puts the crate there and moves the zombies aside; shot mode no longer sleeps between frames
- Tested: desktop build with real SDL 1.2 (dummy driver, libsdl1.2-dev), no warnings with -Wall -Wextra; ASan and UBSan, 300 frames at starts 0, 520, 1020, 1480, 50000 with camera -5, 0, +5, 700 frames with a pickup at starts 0, 700, 1100, and a 2500-frame run from 900 m, no errors; rotated build (`DEFAULT_FLIP=1`) gives the same picture as the normal one turned 180 degrees (0 differing pixels, three scenes including a pickup); screenshots of the crate at 70, 40, 18, 8 m, in the forest and in the graveyard, the pickup (flash, rising pistol, message) and the second pickup (+8 ROUNDS). Not tested: ARM build, the v4, feel in play (how long the unarmed start is, whether the first crate is easy to reach), how the green reads on the real screen
- Known: the crate is lit green in the art, so it does not match the cold moon tint of the other props exactly; the stencil letters blur at 8-15 m (mip levels); the parachute is mostly hidden by fog and by the crate's glow; the ground light stops at corn walls (hard edge in a corn lane); smoke is drawn over the forest canopy band (only its height is limited); a crate can still stand in a gravestone or a bush; no pickup sound (sound is still open); the crate does not fall or open when taken, it just disappears
### 0.23 (scenery: sky, horizon, moonlight, ground, depth)
- Request: more realistic scenery, background and sky; all five reviewed steps at once
- Sky (`sky_scene`, `build_moon`, `make_sky` in `tools/scene_gen.py`): new cloud image (a low broken layer with finer detail and clear gaps, plus a high layer of thin streaks), softer contrast, slightly deeper cloud colours. The second pixel of each pair takes the average of this and the next image column, so the 2 px blocks are gone. The moon's light is dimmed smoothly by the cloud (was a step at half density) and brightens the cloud edges that face the moon. Moon glow gets a wider halo, a faint ring (86 px) and a moonlit haze band low in the sky (none at the horizon line). 120 stars (`build_stars`) show where the cloud is thin and twinkle; they are faint (1 px, a few 2 px)
- Horizon objects (`Shp`, `sil_make`, `sil_draw`): the chapel (with spire and cross), the farmhouse (gable roof, chimney, silo with a dome, lean-to) and the ruined shed are shape lists rendered at start with 4 x 4 samples per pixel into coverage bitmaps and blended each frame: soft edges, a moonlit rim on the edges that face up and right, the foot fading into the mist. The warm window and cold window glow are kept
- Depth layers (`build_ridges`, `far_ridges`, `far_lone`): two ridges of low hills with tree tops at the horizon (parallax 0.8 and 1.6 columns per metre, fading into the fog at the base), drawn behind everything in every scene; seven lone dead trees on the field's horizon (the forest treeline's far masks), appearing one by one with the field
- Moonlight (`rim_sheet`, `mglow`): stones, gate, fence, brush and corn get a one-pixel cold rim on the edges that face up (full) and right (partial), added once at load in every mip level. Mist is brighter toward the moon's side (`mgl`, per 8 px block), most at the horizon and less for near mist
- Ground: the 8 m x 16 m tile is shifted sideways by a hash of each 16 m of path (per row, free), so the repeat is no longer a regular pattern; no seam showed in screenshots. Puddles in all three grounds (`make_puddles`, `paint_puddles`): irregular, dark, reflecting the sky, with a darker rim. The last 4 palette entries of each ground (`NPUD`) are puddle colours; `puddle_moon()` lights puddle pixels around the spot where the moon would mirror in flat water (x of the moon, as far below the horizon as it stands above), so a puddle there shows the moon. Graveyard moss is darker and less saturated, with less coverage
- Files: `field.sc`, `forest.sc` and `graveyard.sc` are regenerated (sky and grounds changed, same layout, same size); the random stream changed, so the grounds are new tiles. `tools/scene_gen.py` run as before
- Not changed: zombies, pistol, HUD, controls, spawning, corn walls, trunks, fog banks, canopy
- Tested: desktop build with real SDL 1.2 (dummy driver), no warnings with -Wall; ASan and UBSan, 4 runs of 400 frames (starts 0, 520, 1020, 1480), no errors; rotated build gives the same picture as the normal one (0 differing pixels after turning it back); screenshots in all three scenes. Not tested: ARM build, the v4, how the sky and puddle reflection look on the real screen, motion of the stars
- Known: stars are faint and 1 px; the lit cloud edge depends on the image gradient, so a few thin clouds near the moon look a little bright; the puddle reflection shows only when a puddle happens to lie under the moon's mirror spot, which is about 3.7 m ahead and 0.8 m right; ridges are mostly hidden behind the far corn in the field; zombies, corn leaves and trunks have no rim light yet (zombies left out to keep them readable)
### 0.22 (straight walking, wider scatter, wider path)
- Request, reviewed first, then "GO": zombies only move forward; more scattered zombies with the same count; more left and right freedom
- Zombies keep one x for life: weaving, steering toward the player, sideways shoving and steering round trunks removed (`jostle`, `lat`, `sway`, `aim`, `notice`, `hunter` gone). A zombie behind another on the same line slows down. Spawning avoids lines that run into a path trunk
- Speed now pulses +-30% twice per walk cycle (per step) instead of the old timed surge. Slow looks a bit faster: shirt 0.60-0.95, suit 0.45-0.65, bald 0.75-1.20, dress 0.40-0.65, jacket 0.65-1.10, older woman 0.38-0.55 m/s
- Still 14 zombies: 25% spawn within 0.6 m of the player's line (about 35% end up within 1.8 m), the rest within 9 m either side
- Player range +-10 m (`XLIM`, was 5), steering 4.5 m/s (was 3.5)
- Scenery widened to match: side trunks from 11.4 m, path trunks across +-10.2 m (`PCELL` 2), undergrowth +-15 m, fence and gate +-19 m, gravestones out to 15 m, giant trees from 11.5 m
- Tested: desktop build with a stub SDL, no -Wall -Wextra warnings; 40 simulated one-minute runs, also under ASan and UBSan: no errors, no sideways movement, no zombie in a path trunk; screenshots at -10, 0, +10 in all three scenes; desktop CPU time for 600 frames about the same as 0.21. Not tested: ARM build, the v4, feel in play
- Known: easier to dodge, as zombies never follow; in the corn a strip about 0.9 m wide inside each wall is out of their reach; the fence and gate are still pass-through; no new animation frames (needs a Blender re-render)
### 0.21 (denser forest, canopy, layered fog)
- Trunks on the path (`path_tree`, one candidate per 5 m, 65%, within +-4.2 m, only in the full forest): push the player aside with a short shake, no damage; zombies steer round them. Bullets pass through (as with corn and stones)
- Two more rows of trunks 9-18 m out each side; undergrowth (dead shrubs, ferns, fallen logs off the path) from new `tools/brush_gen.py` -> `assets/brush.zs`; pass-through
- Canopy (`build_canopy`, `draw_canopy`): needle boughs 6 m up in perspective, forest only
- Fog: banks every 8 m fixed in the world (`fog_bank`), drifting wisps near the camera (`wisps`), trunks and stones fog sooner (`soft_k`). Lighter in the corn. Zombie fog and eyes unchanged
- Tested: desktop with a stub SDL; ASan and UBSan, 30 runs (starts 0-50000, camera -5, 0, +5) and one rotated run, no errors; trunk push simulated (never inside a trunk); screenshots. Not tested: ARM build, the v4, feel in play
### 0.20 (HUD, one-hit death, no god mode)
- HUD: distance with comma, raised last digit and "m", BEST under it (top left); three-cartridge icon and total rounds (loaded + spare) top centre; "PAUSED" text while paused (START). No hearts, no aim dot, no pause icon. Pistol still has no hand
- Own thin anti-aliased stroke font built at start (`GLYPH`, `build_font`, `label` in main.c), no new asset files
- FPS, timings, VEG and FOG are hidden; R2 shows them. Y (stress) works only while they show, and hiding them switches stress off
- Collision: less than 0.40 m off (`KILL_X`) ends the run; 0.40-0.55 m (`BRUSH_X`) is a brush (shake, red border, no damage)
- Death: the killer stays close in front of the camera, short shake, picture reddens and darkens, then GAME OVER, distance, best, PRESS A
- `GOD` removed. best.txt is also written when quitting mid-run
- Tested: desktop build with real SDL 1.2, no -Wall warnings; ASan and UBSan, 18 runs of 500 frames (starts 0 to 50000, camera -5, 0, +5), no errors; screenshots of HUD and death screen. Not tested: ARM build, the v4, key presses (R2, Y, START), quit-save, brush zone and collision feel in play
- Known: a zombie hidden in corn can now kill in one touch when cutting between paths (if unfair: make zombies in corn only brush)
### 0.19 (eight zombie looks, women, size variety)
- Roster (type: look, speed m/s, share of spawns): 0 man in bloodied shirt 0.5-0.95, 18%; 1 man in dark suit and tie 0.3-0.55, 11%; 2 woman in blouse (runner) 1.6-2.4, 10%; 3 man in hoodie, hood up (runner) 1.4-2.1, 10%; 4 bald man in torn undershirt and jeans 0.7-1.2, 16%; 5 woman in torn blue dress, barefoot, drags a leg 0.3-0.6, 11%; 6 woman in brown jacket and jeans, ponytail 0.6-1.1, 14%; 7 older woman, grey bob, cardigan and long skirt 0.25-0.5, 10%. Women are 45% of spawns (was 22%), runners 20% (was 22%)
- Different skin tones, hair, clothes and wounds per look (bare arms and shoulders on the undershirt man and the dress woman, head wound on the bald man, torn hems)
- `src/main.c`: one table `ZT` (speed range, stride, steering, weave, spawn weight) replaces the type tests in `place()` and `walk()`; `SPR_TYPES` 8; each zombie has a size factor `sz` 0.94-1.06 (feet stay on the ground line, eyes and mist follow the size). Hit boxes, damage, spawn rules and GOD (still 1) unchanged
- `tools/zombie_blender.py`: types 3-7, hair styles, hood, skirt, bare feet, sleeve lengths; types 0-2 produce the same output as before (the new keys reproduce the old branches)
- `tools/pack_zombies.py`: handles types 0-7, skips types that were not rendered
- Tested: desktop build with real SDL 1.2, no warnings with -Wall -Wextra; ASan and UBSan, 400 frames at starts 0, 495, 700, 1100, 1500, 2600, 50000 with camera -5, 0, +5, no errors; in-game line-up of all eight looks (forest and close up), fall frames of the new types checked; spawn mix simulated (women 44.6%). Not tested: ARM build, the v4 (FPS, start-up time), animation judged in motion, rotated mode
- Known: the blouse woman (2) is still the least distinct (a white shirt like the shirt man); the shirt man and the blouse woman were not re-rendered, so they keep the 0.18 look and the blouse woman stays 1.87 m; skirts show a dark flat inside during the fall; the dress woman's legs look pale; hair and clothes are still smooth shapes up close; each look is still one fixed model (no per-zombie colour change); the 2 percent size spread is the only variety within a look besides mirroring
### 0.18 (realistic zombies, one build, 1.9 m)
- `tools/zombie_blender.py` model rewritten: sculpted head (eye sockets, pale eyeballs, nose, open mouth with teeth), hair (long for the woman), collars, shirt with buttons and tears, suit with lapels and red tie, blood soaked from chin down the chest, clawed hands, arms reaching forward
- Same build for all. Average walking height: shirt 1.90 m, suit 1.93 m, woman 1.87 m (was walker 1.77, heavy 1.86, runner 1.62). Runner leans much less
- `tools/pack_zombies.py`: 225x345 sprites, larger canvas so feet are not clipped
- `src/main.c`: STRIDE 1.04, 0.83, 1.76 (matches the script); same contact shadow for all types. Speeds, spawn mix, hit boxes and damage unchanged; GOD still 1
- Tested: desktop build with real SDL 1.2, no warnings with -Wall -Wextra; ASan and UBSan, 200 frames at 0, 495, 700, 1100, 50000 m, no errors; in-game screenshots. Not tested: ARM build, the v4, animation judged in motion, rotated mode
- Known: clothes and hands still look smooth and simple up close; hair is a solid shape; arms do not attack; the fall is still 4 frames
### 0.17 (graveyard)
- Request: add the graveyard; review first, then go (decisions in Confirmed decisions). Review found: `forestf()` knew only two scenes (odd and even 500 m blocks), the sky had a glow but no moon disc, mist was the same everywhere, there were no stone objects
- Scene system: `scene_weights(u, ...)` replaces `forestf()`. Scenes in `sc_order[]` (field, forest, graveyard; one that fails to load is left out, so with only some files the game still runs), 500 m each, cycle 1500 m. Weight per scene with ramps: corn `cornf` (-40..-12 entering a scene, 12..40 leaving it), forest trunks `treef` and graveyard objects `gravef` (graveyard starts at the gate: -2..12), horizon `bandf` and `bandg` (60 m ahead), ground texture -5..5 (three grounds, dithered between the two that overlap; whole-view shortcut when no boundary is in reach), mist `gmistf` (already thick at the gate: -45..-3). The fence before the forest is now found by `next_entry()` (497, 1997, ...), the farmhouse and shed cycle uses the real cycle length (1500 m)
- Ground: `graveyard.sc`: dark wet soil, bright moss patches (the only saturated colour), dim dead leaves, soft grave mounds lit from the right, flat slabs, cold puddles, short dark blades
- Entrance: 3 m before the graveyard, iron railing across -11..+11 m with a 3.2 m opening and two stone pillars (ball and cross finials) at +-2.4 m (`gate.zs`, items kind 8). Scenery only, like the fence
- Gravestones (`stones.zs`, items kind 6): 12 candidate slots per 2.4 m cell, thinned by the scene weight (74% inside), placed at random from 2.3 to 11 m either side of the path, random size 0.85-1.25x, some mirrored; they stand in ground fog (`spr_mist`), fade with the soft fog and are depth-sorted with zombies. Does not block the player, zombies or bullets (a zombie behind a stone is hidden but can be shot, like the corn). Zombies spawn anywhere across +-4.5 m here, so a few start among the stones
- Giant bare trees (items kind 7, `force_giant` in `trunk()`): 0.6-1 m radius, 15-19 m tall, 8-12 limbs 2-3x longer than a normal dead tree, standing 8-12 m out so the limbs reach over the path; about one candidate per 38 m, 85% inside the scene. Ordinary dead trees stand here too (7 per 100 candidates at full weight)
- Horizon: bare trees (not pines) replace the pine treeline; `far_graves()` draws two rows of small stones and crosses in the mist (56 per layer, 6 types) and a chapel with a tower, spire, cross and a faint cold window glow, drawn behind the trees. The chapel and stones show from about 100 m before the gate
- Mist (`ground_mist(camx, md)`): density 0-1; in the graveyard patches start at a lower noise threshold, are stronger (up to 210) and brighter, the horizon ribbon is thicker
- Moon: a pale disc (radius 17 px, with grey patches and a darker rim) at the glow's centre, in every scene; clouds dim it (so it shows through thin cloud), and the treeline and trees hide it where they cross
- Not changed: zombies, pistol, HUD, controls, spawning rules, GOD (still 1, test build). `field.sc` and `forest.sc` are the same files as in 0.16
- Tested: desktop build with a stub SDL (no SDL 1.2 headers in this session; a minimal stub with the calls the game uses), no warnings with -Wall -Wextra; ASan and UBSan over 48 runs (starts 0, 495, 960, 994, 997, 1000, 1004, 1100, 1490, 1500, 1520, 2490, 2997, 3000, 50000, 100000; camera -5, 0, +5) and one 3000-frame run from 900 m (through the gate and into the graveyard), no errors; runs without `graveyard.sc`, `stones.zs`, `gate.zs` and `forest.sc` (each missing in turn), no errors; rotated build against the normal render turned 180 degrees: identical in the scene area at three distances; screenshots every few metres from 940 to 1530 m. Desktop per-stage timer: see Performance. Not tested: ARM build (no compiler in this session), the v4, the feel in play
- Known: stones are flat sprites (no depth; they are all lit the same way); the same 16 stones repeat with random size and mirroring; the entrance has no gate leaves (only pillars and railing); there is no fence or marker where the graveyard ends and the field starts; the moon is a flat disc without a halo ring and the mist is not lit by it; the chapel and the stone rows on the horizon do not change; zombies can stand inside a stone sprite; the tall trees' limbs are thin lines like the other dead trees
### 0.16 (realistic horror scenery)
- Request: more realistic horror scenery and background, all five reviewed steps at once. Review found: flat lighting (nothing lit by the moon), corn too warm for the night, blocky cone pines, zombies floating (no shadow or ground fog), blocky near ground and a hard horizon, nothing moving or far away
- Light and colour: corn walls and stalks graded to the night palette; walls have a moonlit top (0.55 m), a dark foot (1.1 m) and a darker side facing away from the moon (`wpal[4]`). Trunks are now lit from the right (the moon is right of centre; they were lit from the left) with a thin bright rim and cool moonlight on the lit side. Smooth vignette (`vignette()`, table multiplier). Sky clouds softer and silvered (less contrast)
- Ground fog and shadows: `ground_mist()` draws patches and wisps fixed in the world (noise tile 128 x 128 m, drift 0.25-0.35 m/s) in perspective from 4 m out, plus a low ribbon over the horizon that hides the line where trees meet the ground. Zombies have a soft contact shadow (`shadow()`, depth-tested) and stand in ground fog (`spr_mist`: the lower 0.6 m of the sprite fades into mist)
- Forest: the blocky cone pines are gone. Three layers (about 65, 33 and 25 m away, 44 + 26 + 12 trees per 512 columns) of pine and dead-tree silhouettes made at start as masks (`make_tree`): tiered, drooping, ragged boughs, crooked tops, bare lower trunk with stubs, forked dead trees with branches; the near layers have a moonlit edge and every layer fades into the mist toward its foot. Trunks: three bark types (normal, pale, charred), about one in six is a dead tree with 8-12 forked limbs and no crown. A few dead trees also stand over the corn (kind 5, about 3% of cells)
- Ground: 64 texels per metre (was 32), so the near blocks are about half as wide. Both grounds redrawn: field = dark dirt with cracks, pebbles, long curved corn leaves and husks, soft damp patches; forest = dark loam with moss, dense dim needles and clumps, roots with a lit top edge, forked twigs, dead leaves, small stones and a few fine pale grass blades
- Atmosphere (`far_details()`, field scenes only): five crows circling and flapping in the sky; on the horizon, in each field stretch, a farmhouse with a silo and a flickering warm window and halo (even stretches) or a ruined shed (odd stretches), fading in from 60 to 140 m and out from 380 to 470 m after each boundary
- L1 toggles the mist, vignette and far details (`FOG 1` or `FOG 0` under VEG on screen), to measure their cost on the v4
- Not changed: zombies, pistol, HUD, controls, spawning, GOD (still 1, test build)
- Tested: desktop build with real SDL 1.2 (dummy video driver), no warnings with -Wall -Wextra; ASan and UBSan over 39 runs (starts 0 to 50000 including both sides of 500, 1000 and 1500; camera -5, 0, +5) and one 3000-frame play run, no errors; ARM syntax-only check (`-fsyntax-only` with the Makefile flags), no output; rotated build compared with the normal render turned 180 degrees (mean difference 0.15 of 255); screenshots at 100, 250, 300, 400, 420, 485, 495, 505, 520, 700, 800, 1020, 1250 m; desktop timing above. Not tested: the v4 (FPS, timing, start-up time with 4.2 MB more scene data), the feel in play, how the farmhouse looks in motion, the darker corn on the real screen
- Known: the pines are flat silhouettes (no depth between boughs); dead trees close to the camera have thin black limbs that read a little like a web; mist is not lit by the muzzle flash; the ground tile still repeats every 8 m x 16 m; mist patches are drawn over the ground only, so a zombie behind a patch is not fogged by it except at its feet; the farmhouse and crows are the same every time; no graveyard yet
### 0.15 (new zombie model and movement)
- Request: more realistic zombie model and movement; built together with 0.14
- One continuous body mesh per pose (capsules joined by voxel remesh) instead of separate ellipsoids: hunched posture, head with brow, nose, sockets, mouth and teeth, fingers, hair, torn shirt and trousers, rot, grime and blood. Colours are computed in bone space so they do not swim
- 16 walk frames (was 8) and 4 fall frames, perspective camera at the player's eye height, leg IK with fixed stride per type (0.90, 0.73 x scale, 1.50 m), so animation follows distance walked. Walker drags one leg, heavy waddles, runner is bent forward
- Variety: each zombie may be drawn mirrored (no extra memory)
- Eye positions are now stored in the `.zs` files; `find_eyes` removed. Night tint of zombies raised from 125/132/170 to 180/188/220
- Zombie assets 10.5 MB (was 6.4 MB)

### 0.14 (scramble instead of stacking)
- Causes found: three spawn lanes with 70% on the player's, everyone steering to the player's exact x within 15 m, one shared speed, no separation
- Own speed per zombie (walker 0.5-0.95, heavy 0.3-0.55, runner 1.6-2.4 m/s) with uneven pace and weaving; own aim offset and notice distance (40% head almost straight at the player); they stop steering at 2.8 m so they can be dodged; hit ones stagger
- Separation between bodies; spawns pick the emptiest of 8 spots, more often on side paths
- Type mix now 50% walker, 28% heavy, 22% runner (was equal)
- Simulated 10 minutes: zombies within 15 m overlapping another, 24% in 0.13, 2% now
- Tested (0.14 and 0.15 together): desktop build with SDL 1.2, ASan and UBSan over 15 runs (starts 0, 495, 700, 1010, 50000; camera -5, 0, +5), no errors; in-game close-up screenshot. Not tested: ARM build, the v4, load time, the feel in play, rotated mode with mirrored sprites
- Test build: still `GOD 1`
### 0.13 (trees, far-layer parallax, cannot die)
- Request: trees moved unrealistically when steering left and right; wanted more realistic big trees and trunks; player must not die in this build
- Cause of the movement: the far treeline (`far_forest`) shifted 20 and 40 px per metre of steering and the far corn band 28 px, which is how fast something 5-10 m away moves, so the horizon slid past faster than the nearby trunks and the ground. Now 6 and 12 px (treeline layers, about 65 m and 130 m away) and 10 px (corn band). Trunks were already placed in true perspective and were not changed in position
- Trunks redrawn (`trunk()` in main.c), row by row from the foot: taper (about one third thinner at the top), root flare at the base (different left and right, dies away over about half a metre), slight lean and a gentle bend, small width wobble, darker where it meets the ground. Bark wraps around the cylinder (compressed toward the edges), lit from the left, 16 light levels
- Bark texture rebuilt (`build_bark`, 64 x 128, value noise at start): meandering deep fissures, flat ridges, cross cracks, pale lichen patches, three knots. Moss (4 dark greens) on the lower 0.6 to 3.5 m of about three trees in four, only where the texture marks it
- Dead limbs: 3 to 6 per tree, 2 m up to half the tree height, two kinked segments each, tapering. Drawn only as lines with the depth test
- Crown: when the top of a tree is on screen (trees beyond about 27 m) a ragged dark conifer crown is drawn from half height to the top, so near trunks (running off the top) and far trees agree
- Big old trees: one in six has 1.9x radius, stronger flare, longer limbs, taller by 3 m, and stands 1.4 m farther out (so the flare stays clear of the +-5 m steering range)
- Player cannot die: `GOD 1`. A zombie reaching you still shakes the screen and shows the red border, but hearts stay at 3 and there is no game over. The distance keeps counting; best.txt is only written on game over, so it is not updated in this build
- Tested: desktop build with real SDL 1.2, no warnings with -Wall -Wextra; ASan and UBSan sweep of 27 runs (starts 0, 495, 520, 700, 1000, 1010, 1495, 2600, 50000; camera -5, 0, +5), no errors; screenshots at camera -5, 0, +5 (treeline holds still, trunks move by perspective); 3000-frame play run, hit shown, hearts stay 3. Desktop run of 600 frames from 560 m took 1.28 s CPU including start-up (no 0.12 figure taken the same way). Not tested: ARM build (no compiler here), the v4, frame time of the new trunks on the device
- Known: limbs are thin straight lines, no needles or leaves on them; crown is one flat dark silhouette without tiers of light; all trunks share one bark texture (different start column and row only); trunk bark is not lit by the muzzle flash; far pines at the horizon still blocky cones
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
- Stones and graveyard props: `python3 tools/stone_gen.py assets` and `python3 tools/grave_props_gen.py assets` (numpy, Pillow, scipy, DejaVu Serif font); ground: `python3 tools/scene_gen.py graveyard assets assets`
- Re-render the wreck (only if the model changes): needs `blender` 4.0, Python with numpy and Pillow; see 0.26
- Install: unzip so that `App/ZombieRun` sits on the SD card root

## Known issues
- Fog (0.27): clumps are flat shapes and are not lit by the flare or muzzle flash; graveyard stones are faint beyond about 12 m
- The far forest treeline shows flat rectangular tops, and the top edge of the intro shows vertical stripes (both also in 0.26)
- Ground is drawn in pixel pairs (half horizontal resolution); with the 0.16 texture the near blocks are about 2-3 px wide. The ground tile repeats every 8 m sideways and 16 m ahead (hidden by the mist and litter so far)
- Sky: clouds still scroll as one flat image; the moon is a small flat disc with a glow (0.17); ground and sky colours are for night only (day, dusk and evening to come)
- Muzzle flash has hard edges (sprites have no partial transparency); the mag is not visible during reload
- Zombies have no ground shadow and no attack animation; the fall is only 4 frames, then the body vanishes
- Near zombies are limited by the 225x345 sprite size (0.18)

## Open questions
- OnionOS assumed; confirm
- v4 screen: is 640x480 stretched, centred or cut off?
- Game title

## Next steps
- Run 0.42 on the v4: do the upright zombies read as walking straight and still scary, do the feet slide with the new strides, do the runners (types 2 and 3) still feel fast. Then the next item of my new list
- Run 0.40 on the v4: does the flash read on the small screen (too bright, too long, hides the target), FPS right after a shot, does the head cut sit on the head for all 8 looks, is the blood too much or too little (and the blots on the lens). Compile the ARM build first: only a stand-in SDL build was run here. Ideas: sound, a short screen shake on a headshot, blood on nearby zombies, gore for the death-close-up
- Run 0.39 on the v4: does the corn read as a field now (parallax, tassels, leaning plants), is it too dark or too busy, FPS in the corn (R2; the corn costs about +0.5 ms on the desktop). Ideas if not enough: lighter inner planes, a higher texture resolution only for the nearest plane, ears and husks as separate sprites, dead stalks on the path edge, leaf litter at the wall foot
- Run 0.38 on the v4: does the tilted reload read well on the small screen, is the magazine easy to see (if not, raise `pitch`/`roll` or `z` in `RL` in `pistol_render.py`), is 1.2 s right for the longer animation, does the gun leave the aim line too much. First build 0.38 on desktop or ARM, since it was not compiled here
- Run 0.37 on the v4: does the graveyard read as old, are both gates and the forest exit fence noticeable, FPS in the graveyard. Ideas if still not enough: worn dirt path, stones in family plots with iron kerbs, yew trees, iron arch over the gate
- Run 0.36 on the v4: does the horizon sit on the ground now (treeline, towers, bales, far stones), does the far ground still read in the field, forest and graveyard, FPS (R2; FOG 1 and 0)
- Run 0.35 on the v4: does the hop now feel like a jump (try raising `HOP_H` to 0.6-0.7 or adding a slight look-down if it feels flat), does the fence read as old rotten wood and still show in the forest fog (if too dark, raise the tint in `main.c` or the colours in `fence_gen.py`)
- Run 0.34 on the v4: do the leaning trees and the graveyard tree look natural now, are the forest trunks thick enough (or too thick, too many blocking the path), is the push-aside still fair, FPS in the forest (R2)
- Run 0.33 on the v4: does the hop feel like a jump (height, length, is the fence too low or too hard to read in the forest fog), is the exit fence too close to the graveyard railing, do the graves read in the mist, is 17-23 m the right distance for them to open, too many or too few risers (45%, max 4)
- Run 0.32 on the v4: are the bales and tractor big enough, is the scarecrow noticeable and often enough, do the falling trees read in the fog and are there too many, FPS in the forest (R2)
- Run 0.31 on the v4: FPS in the open field (R2; X to thin grass), are the towers, wires, bales and posts readable on the small screen
- Run 0.30 on the v4: is the gore readable on the small screen or too dark; should the walking zombies get the same treatment
- Run 0.29 on the v4: is the face close and scary enough, is the blood too much or too little, is 1.5 s before GAME OVER right, does the death view run smoothly
- Run 0.28 on the v4: do the new stones read on the real screen (letters, texture, brightness beyond 12 m), is the crypt visible enough as a landmark, lantern glow strength, the moon tree, FPS (R2) and start-up time. If stones are too faint at distance, raise their brightness in `stone_gen.py` (shade) or lower the fog for sprites in the graveyard
- Run 0.27 on the v4: does it look like fog on the real screen, is it too thick or thin (especially graveyard stones), do the clumps drift naturally or look like blobs, zombie readability, FPS (R2; FOG 1 and 0)
- Run 0.26 on the v4: does the wreck read as a real crashed helicopter on the real screen (hull light, flicker, flames), FPS in the intro, is the ground patch around it believable. Then the next items of my improvement list (item 1 was the wreckage)
- Run 0.25 on the v4: does the turn read as turning your head, is the length right on repeat runs, FPS in the intro; decide whether the moon should go from the game too
0000000000. Run 0.24 on the v4: FPS with the crate near (R2; FOG 1 and 0), then judge the start: is the unarmed first 8-10 s fair, is the first crate easy to reach and the flare visible enough through fog and corn, does the green read right on the real screen, are glow, smoke and ground light too strong or too weak. Ideas for later: crate opening or a drop animation, pickup sound, flare light on nearby zombies, a drop-in from the sky with a parachute
000000000. Run 0.23 on the v4: FPS in the forest and field (R2; FOG 1 and 0), then judge the sky (stars, lit cloud edges, moon halo), the smooth chapel, farmhouse and ridges, the puddles and the moon in them, and the darker moss. Tell me what to tune. If FPS is short: drop the sky edge lighting first, then the ridges
00000000. Run 0.22 on the v4: is it still hard enough with straight walkers, do the wider path and 4.5 m/s steering feel right, do trunk pushes happen too often, FPS in the forest
0000000. Measure 0.21 on the v4 in the forest (R2; FOG 1 and 0), judge the mood, trunk push feel and zombie readability. Then steps 4 and 5 of the 0.21 review (distance trees, sky, still figure; chapel, farmhouse, moss)
000000. Run 0.20 on the v4: HUD readable and not cut off at the edges, R2 shows the debug text, is one-hit death fair (especially in the corn), KILL_X / BRUSH_X width, FPS and timing lines
00000. Run 0.19 on the v4: do the eight looks read well and move right (feet sliding per type), FPS and the timing lines (stress on too), start-up time with 32 MB of zombie sheets. If start-up or S is too high: drop to 6 looks (remove types from `ZT` and `SPR_TYPES`) or cut the mip levels
0000. Run 0.18 on the v4: do the zombies look right in motion (size, walk, feet sliding), FPS and timing lines (stress on too), start-up time
000. Run 0.17 on the v4: FPS and the timing lines in the graveyard, the forest and the corn (FOG 1 and FOG 0, stress on too); start-up time (6.6 MB more to read); how the gate and the graveyard look on the real screen, and whether the stones, mist and moon need tuning (density, size, brightness, number of giant trees)
00. Run 0.16 on the v4: FPS and the timing lines with FOG 1 and FOG 0 (L1), in the corn and in the forest (stress on too); start-up time; does the new look read well on the real screen (corn darkness, mist, vignette, farmhouse)? Tell me what to tune
0. Run 0.15 on the v4: does the crowd scramble, do the zombies look and walk right, FPS and timing lines (stress on too), start-up time
1. Run 0.13 on the v4 (cannot die): check the steering feel against the treeline and the look of the new trunks, and report FPS and the timing lines in the forest (S includes trunks). Then, as before: run 0.12 checks on the v4: report FPS and the timing lines with VEG 2, 1 and 0 (stress on) in the corn and in the forest (start the run and reach 500 m, or ask for a build that starts at 480 m). Walls count in S. Say how the transition looks and feels (fence, treeline, trunks, fog, seeing zombies)
2. Tune from that feedback; contact shadows for zombies
3. Time-of-day palettes (day, dusk, evening; night done in 0.11), muzzle-flash light on the scene
4. (done in 0.17) Graveyard. Ideas for later: gate leaves, a marker where it ends, a lit mausoleum or open grave, stone variety, moonlit mist
5. Sound, rumble
6. Further zombie work from feedback (attack and better fall animation)
7. Still open from 0.2: button mapping, difficulty, scaling feedback
