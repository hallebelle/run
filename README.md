[README.md](https://github.com/user-attachments/files/36695820/README.md)
# Zombie Run

A first-person endless zombie runner for the **Miyoo Mini v4** (Onion OS), written in C with SDL 1.2.

![Open field](screenshots/field.png)

## Gameplay

You wake up beside a crashed helicopter and run. Dodge the zombies, grab supply crates and see how far you get.

- You start empty-handed. The first crate gives you a pistol and 8 rounds; later crates add 8 spare rounds.
- You can reload only when the magazine is empty and you have spare rounds.
- A direct collision with a zombie kills you.
- The scenery changes every 500 m: open field, cornfield, forest, graveyard, then round again.
- After the first 2,000 m the zombies get more aggressive.
- **Hardcore** mode is dark: you see by flashlight. Each mode keeps its own best distance.

## Controls

| Button | In game | In menus |
|---|---|---|
| D-pad Left / Right | Steer | Change field of view (Options) |
| D-pad Up / Down | | Move selection |
| A | Fire, skip intro, continue after game over | Confirm |
| R1 | Fire, skip intro, continue after game over | |
| B | Reload; main menu on the game over screen | Back |
| X | Change corn and vegetation density | |
| L1 | Atmosphere effects on / off | |
| R2 | Debug overlay (FPS and timings) | |
| Y | Stress test (debug overlay on) | |
| START | Pause | |
| SELECT | Rotate the screen 180° | |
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

On PC: arrows steer and move, Space = A, Left Ctrl = B, T = R1, Left Shift = X, Left Alt = Y, E = L1, Backspace = R2, Enter = START, Right Ctrl = SELECT, Esc = MENU.

## Project layout

| Path | Contents |
|---|---|
| `src/main.c` | The game |
| `assets/` | Sprites, scenery and sounds |
| `tools/` | Scripts that generate the assets |
| `pkg/` | Onion app config and launcher |
| `CHANGELOG.md` | Version history and notes |
