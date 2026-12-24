# Zombie Run

A first-person endless zombie runner for the **Miyoo Mini v4** (Onion OS), written in C with SDL 1.2.

![Open field](screenshots/field.png)

## Gameplay

Since 1.18 an old wooden fence stands before the cornfield, and zombies walk around trees and gravestones.

The open field is covered in patches of low, fine wild grass with foxtail heads, swaying in the wind. The same grass rings the crash site, around a bigger, more detailed helicopter wreck.

You wake up beside a crashed helicopter and run. Grab supply crates and see how far you get.

- You start empty-handed. A crate holds either a pistol (70%) or a lupara, a sawn-off double-barrel (30%). A new weapon comes with 8 rounds; another crate for a weapon you carry adds 8.
- Carrying both, any crate gives 4 rounds to each. Y switches between them. The other weapon and its ammo show under the counter for 2 s after a crate or a switch.
- The lupara holds 2 shells. It spreads, kills everything in its cone within 10 m and wounds out to 22 m. The right barrel fires first, then the left. Reloading takes 3 seconds.
- The ammo counter is white and flashes red at 2 rounds or fewer.
- You can reload only when the gun is empty and you have spare rounds. A gun with nothing left is thrown away and you draw the other one.
- You can run 20 m left or right of your starting line.
- A direct collision with a zombie kills you. Far-off zombies stand or shuffle about side-on. When you get within about 18 to 26 m they stop, turn their head and then their body to face you, and walk toward you. In the last 3 m they no longer steer, so you can dodge.
- The scenery changes every 500 m: open field, cornfield, forest, graveyard, then round again.
- After the first 2,000 m some zombies are faster and follow you harder when you dodge.
- **Hardcore** mode is dark: you see by flashlight. Each mode keeps its own best distance.

The sky and clouds, corn and forest trees are drawn at 320x240 for speed; the rest is 640x480.
Running has weight: each footfall drops and jars the view, with no two steps quite alike. Steering takes a moment to build up and to stop,
and the horizon tilts into the turn. Tilt and shake move the picture without ever zooming or stretching it. The held gun trails behind, sags and settles; the lupara is heavier and slower than the pistol.
The fence jump crouches, lands hard and shakes the camera.
A zombie that catches or brushes you, a tree trunk or a gravestone knocks you off balance: you are shoved sideways, lean and sink,
catch yourself with a step and steady again in about a second, with less steering control for the first half second. The shove can carry you into another zombie, and that ends the run.

![Knocked off balance](screenshots/stagger.png)

A loading bar shows while the game starts; the menu appears when it is full.

## Controls

| Button | In game | In menus |
|---|---|---|
| D-pad Left / Right | Steer | Change a setting (Options) |
| D-pad Up / Down | | Move selection |
| A | Fire, skip intro, continue after game over | Confirm |
| R1 | Fire, skip intro, continue after game over | |
| B | Reload; main menu on the game over screen | Back |
| Y | Switch weapon | |
| START | Pause | |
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

1. Build the package (below).
2. Copy `dist/App/ZombieRun` into the `App` folder on the SD card.
3. Start **Zombie Run** from the Apps menu in Onion.

## Build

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
| `pkg/` | Onion app config and launcher |
| `CHANGELOG.md` | Version history and notes |

## Zombie attacks
This can only happen at the edges of the run area.

Dodge close past a zombie and, about 2.5 m away, it stops, leans and turns toward you, then stretches its whole arm out from the shoulder on your side: an open hand that grabs. Give it more than about a metre, or cross to its other side.

![A zombie reaching](screenshots/reach.png)


## Graveyard (1.16)
Stone and iron entrance, gravestones in rows, and open stone caskets whose occupants climb out as you get close.

![casket](screenshots/casket.png)

Run through the open graveyard gate, or the player jumps the railing automatically.

## Settings (main menu, OPTIONS)
Up and Down pick a row, Left and Right change it, A switches or confirms, B goes back.
- Field of view: 45 to 80 (default 77)
- Camera tilt: the lean into a turn
- Camera shake: footfall bob, jump landing, stumble lean and death shake
- Sound volume: 0 to 10
- Vibration: the console buzzes when a zombie grazes you or you hit a tree or gravestone (on by default)
- FPS counter: the frame rate, top right, during play (off by default)
