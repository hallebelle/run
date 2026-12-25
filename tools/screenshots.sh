#!/bin/sh
# Remake the README screenshots. Run from the project root; needs SDL 1.2 and Python with Pillow.
set -e
make desktop
mkdir -p screenshots
export SDL_VIDEODRIVER=dummy
snap() {
    name=$1; shift
    env "$@" >/dev/null 2>&1
    python3 -c "from PIL import Image; Image.open('shot.bmp').save('screenshots/$name.png', optimize=True)"
    rm -f shot.bmp
}
B=./zombierun-desktop
snap menu     MENU=0 $B --shot 5 0 0
snap settings MENU=8 $B --shot 5 0 0
snap intro    INTRO=1.6 $B --shot 5 0 0
snap field    GUN=1 $B --shot 150 130 0
snap reach    ZAT=4.5 ZX=-0.7 $B --shot 76 130 0
snap shoot    GUN=1 ZAT=5 $B --shot 24 100 0
snap cornfence GUN=1 $B --shot 20 505 0
snap corn     GUN=1 $B --shot 150 700 0
snap forest   GUN=1 $B --shot 150 1150 0
snap grave    GUN=1 LIGHT=0.03 $B --shot 150 1620 0
snap casket   CASKET=1 RISE=0.9 RZ=5 $B --shot 6 1620 0
snap crawl    RISE=1.8 RZ=5 $B --shot 6 1620 0
snap coffins  GUN=1 $B --shot 8 1660 -6
snap hardcore HARD=1 GUN=1 $B --shot 150 1150 0
snap reload   GUN=3 $B --shot 100 130 0
snap skorpion GUN=1 SK=1 $B --shot 15 130 0
snap lupara   GUN=1 SG=1 $B --shot 15 130 0
snap stagger  GUN=1 STAG=100,1,1.0 $B --shot 113 130 0
snap pause    PAUSE=0 GUN=1 $B --shot 150 130 0
snap death    DIE=0 $B --shot 330 100 0
snap hanging  GUN=1 $B --shot 20 1667 8.14
rm -f zombierun-desktop
