# Zombie Run

<img src="pkg/icon.png" width="125" alt="Zombie Run icon">

A first-person endless zombie runner for the **Miyoo Mini v4** (Onion OS), written in C with SDL 1.2.

![Open field](screenshots/field.png)

## Gameplay

Since 1.18 an old wooden fence stands before the cornfield, and zombies walk around trees and gravestones. Since 1.31 they walk only the way they face: they turn gradually, and turn side-on to walk across your path.

The open field is covered in patches of low, fine wild grass with foxtail heads, swaying in the wind. The same grass rings the crash site, around a bigger, more detailed helicopter wreck.

You wake up beside a crashed helicopter and run. Grab supply crates and see how far you get.

- You start empty-handed. The first crate holds a pistol or a lupara. Later crates hold a pistol (45%), a lupara, a sawn-off double-barrel (30%), or a Skorpion submachine gun (25%). A new pistol or lupara comes with 8 rounds, a Skorpion with 20; another crate for a single carried weapon adds the same. A Skorpion crate always gives its 20 rounds to the Skorpion alone.
- Carrying two or three, a pistol or lupara crate you already carry is shared between all. Y cycles through them. The next weapon and its ammo show under the counter for 2 s after a crate. Switching shows no text.
- The Skorpion fires automatically while A or R1 is held.
- The lupara holds 2 shells. It spreads, kills everything in its cone within 10 m and wounds out to 22 m. The right barrel fires first, then the left. Reloading takes 3 seconds.
- The ammo counter is white and flashes red at 2 rounds or fewer.
- You can reload only when the gun is empty and you have spare rounds. A gun with nothing left is thrown away and you draw the other one.
- You can run 30 m left or right of your starting line.
- There are many zombies, scattered in ones and twos. Some come for you; others go past beside you.
- A direct collision with a zombie kills you. Far-off zombies stand or shuffle about side-on. When you get within about 18 to 26 m they stop, turn their head and then their body to face you, and walk toward you. In the last 3 m they no longer steer, so you can dodge.
- The scenery changes every 500 m: open field, cornfield, forest, graveyard, then round again.
- After the first 2,000 m some zombies are faster and follow you harder when you dodge.
- **Hardcore** mode is very dark: you see only a short way, by a dim flashlight. Each mode keeps its own best distance. Fine dithering keeps its dim light, the night sky and the light on the gun from falling into bands.

The sky and clouds, corn and forest trees are drawn at 320x240 for speed; the rest is 640x480.
Forest trunks come with ridged, plated or pale smooth bark, lit by the moon from the right, with ragged outlines and moss near the foot.
Running has weight: each footfall drops and jars the view, with no two steps quite alike. Steering takes a moment to build up and to stop,
and the view rolls into the turn. The whole world turns as one rigid picture, never stretched or zoomed. The held gun trails behind, sags and settles; the lupara is heavier and slower than the pistol.
Jumping a fence has weight: you load your knees, rise and fall in an arc, look to the landing spot, then hit the ground hard, sink, lose some speed and push back up. The gun lags on the way up and drops on impact, and the device gives a short buzz (with vibration on).
A zombie that catches or brushes you, a tree trunk or a gravestone knocks you off balance: you are shoved sideways, lean and sink,
catch yourself with a step and steady again in about a second, with less steering control for the first half second. The shove can carry you into another zombie, and that ends the run.

![Knocked off balance](screenshots/stagger.png)

![Pause menu](screenshots/pause.png)

START opens the pause menu: RESUME, or EXIT TO MENU (your best distance is kept). B also resumes.
Options include LOCK 30 FPS (off by default); the game runs at the same speed, with half the frames.

A loading bar shows while the game starts; the menu appears when it is full.

## Controls

| Button | In game | In menus |
|---|---|---|
| D-pad Left / Right | Steer | Change a setting (Options) |
| D-pad Up / Down | Move selection (paused) | Move selection |
| A | Fire, skip intro, continue after game over | Confirm |
| R1 | Fire, skip intro, continue after game over | |
| B | Reload; main menu on the game over screen | Back |
| Y | Switch weapon | |
| START | Pause / resume | |
| MENU | Quit | Quit |

## Screenshots

![Fence before the cornfield](screenshots/cornfence.png)

| | |
|:-:|:-:|
| ![Main menu](screenshots/menu.png)<br>Main menu | ![Intro](screenshots/intro.png)<br>Crash site intro |
| ![Shooting](screenshots/shoot.png)<br>Shooting | ![Reload](screenshots/reload.png)<br>Reloading |
| ![Cornfield](screenshots/corn.png)<br>Cornfield | ![Forest](screenshots/forest.png)<br>Forest |
| ![Graveyard](screenshots/grave.png)<br>Graveyard | ![Hardcore](screenshots/hardcore.png)<br>Hardcore |
| ![Game over](screenshots/death.png)<br>Game over | |

*Screenshots are from the desktop build.*

## Install on the Miyoo Mini

Zombie Run is an Onion **port** (since 1.51).

1. In Onion, enable **Ports Collection** (Apps, Package Manager, Verified).
2. Build the package (below).
3. Copy the `Roms` folder from `dist` to the root of the SD card, merging with what is there.
4. Open Games, then Ports. If Zombie Run is not listed, press SELECT and choose Refresh roms.

**Coming from 1.50 or older** (the Apps version): copy `best.txt`, `best_hard.txt`, `options.txt` and `fov.txt` (those that exist) from `App/ZombieRun` to `Roms/PORTS/Games/ZombieRun`, then delete `App/ZombieRun`.

## Build

On GitHub, every push builds the port: download the `ZombieRun-miyoo` artifact from the Actions run, unzip it and copy `Roms` to the SD card.

For the device, you need an ARM hard-float cross compiler (`arm-linux-gnueabihf-gcc`) with SDL 1.2 in its sysroot:

```sh
make package
```

To play or test on a Linux PC (needs the SDL 1.2 development package):

```sh
make desktop
./zombierun-desktop
```

On PC: arrows steer and move, Space = A, Left Ctrl = B, T = R1, Left Alt = Y, Enter = START, Esc = MENU.

## Performance switches

Set these before `./zombierun` in `launch.sh`.

| Setting | Effect |
|---|---|
| `PERFLOG=1` | Writes frame rate and timings to `log.txt` every 2 seconds |
| `SYNCFLIP=1` | Copies the picture to the screen on the main thread (try this if the screen misbehaves) |
| `NOTILT=1` | No camera tilt when steering (to compare speed) |
| `ONECORE=1` | Runs without any extra drawing or screen threads |

## Project layout

| Path | Contents |
|---|---|
| `src/main.c` | The game |
| `assets/` | Sprites, scenery and sounds (large files LZ4-compressed; run `python3 tools/pack_assets.py` after regenerating any) |
| `tools/` | Scripts that generate the assets |
| `.github/workflows/` | GitHub build |
| `pkg/` | Onion port shortcut, launcher and list picture (`icon.png`, made by `tools/icon_gen.py`) |
| `CHANGELOG.md` | Version history and notes |

## Zombie attacks
This can only happen at the edges of the run area.

Dodge close past a zombie and, about 2.5 m away, it stops, leans and turns toward you, then stretches its whole arm out from the shoulder on your side: an open hand that grabs. Give it more than about a metre, or cross to its other side.

![A zombie reaching](screenshots/reach.png)


## Graveyard
Stone and iron entrance, gravestones in rows, and coffins lying about at all angles: stone and wooden, closed, open, broken open or half sunk. They are solid, like the stones.

Some zombies are buried. Hands come out of the soil first, then it pushes its head and shoulders out, crawls on all fours, gets a knee up and stands with a bent back. Others lie flat in an open stone casket: the head and upper body rise first, then they climb over the side.

![A zombie crawling out of its grave](screenshots/crawl.png)

![A zombie sitting up in its casket](screenshots/casket.png)

![Coffins](screenshots/coffins.png)

Dead trees stand here and there in the graveyard, each with two hanged zombies, swinging on their ropes and twitching. As you get close they swing toward you with arms out; pass too close and you are knocked off balance.

![Hanging tree](screenshots/hanging.png)

Run through the open graveyard gate, or the player jumps the railing automatically.

## Settings (main menu, OPTIONS)
Up and Down pick a row, Left and Right change it, A switches or confirms, B goes back.
- Field of view: 45 to 80 (default 77)
- Camera tilt: the lean into a turn
- Camera shake: footfall bob, jump landing, stumble lean and death shake
- Sound volume: 0 to 10
- Vibration: the console buzzes when a zombie grazes you or you hit a tree or gravestone (on by default)
- FPS counter: the frame rate, top right, during play (off by default)
