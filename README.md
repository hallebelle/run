# Zombie Run

A first-person endless zombie runner for the **Miyoo Mini v4** (Onion OS), written in C with SDL 1.2.

![Open field](screenshots/field.png)

## Gameplay

You wake up beside a crashed helicopter and run. Dodge the zombies, grab supply crates and see how far you get.

- You start empty-handed. A crate holds either a pistol (70%) or a lupara, a sawn-off double-barrel (30%). A new weapon comes with 8 rounds; another crate for a weapon you carry adds 8.
- Carrying both, any crate gives 4 rounds to each. Y switches between them.
- The lupara holds 2 shells. It spreads, kills everything in its cone within 10 m and wounds out to 22 m. The right barrel fires first, then the left. Reloading takes 3 seconds.
- The ammo counter is white and flashes red at 2 rounds or fewer.
- You can reload only when the gun is empty and you have spare rounds. A gun with nothing left is thrown away and you draw the other one.
- A direct collision with a zombie kills you.
- The scenery changes every 500 m: open field, cornfield, forest, graveyard, then round again.
- After the first 2,000 m the zombies get more aggressive.
- **Hardcore** mode is dark: you see by flashlight. Each mode keeps its own best distance.

The sky and clouds, corn and forest trees are drawn at 320x240 for speed; the rest is 640x480.

A loading bar shows while the game starts; the menu appears when it is full.

## Controls

| Button | In game | In menus |
|---|---|---|
| D-pad Left / Right | Steer | Change field of view (Options) |
| D-pad Up / Down | | Move selection |
| A | Fire, skip intro, continue after game over | Confirm |
| R1 | Fire, skip intro, continue after game over | |
| B | Reload; main menu on the game over screen | Back |
| Y | Switch weapon | |
| START | Pause | |
| MENU | Quit | Quit |

## Screenshots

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
Dodge close past a zombie and it stops, leans and turns toward you, then reaches for you with the arm on your side: an open hand that grabs. Give it more than about a metre, or cross to its other side.

![A zombie reaching](screenshots/reach.png)
