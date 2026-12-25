# Use CROSS_COMPILE if set; otherwise look for the ARM compiler on PATH, then in /opt.
ifeq ($(strip $(CROSS_COMPILE)),)
FOUND := $(shell command -v arm-linux-gnueabihf-gcc || find /opt -name 'arm-*linux-gnueabihf-gcc' 2>/dev/null | head -n 1)
CROSS_COMPILE := $(patsubst %gcc,%,$(FOUND))
endif
CC := $(CROSS_COMPILE)gcc
SYSROOT = $(shell $(CC) -print-sysroot)
CFLAGS = -std=gnu99 -O3 -Wall -marm -mcpu=cortex-a7 -mfpu=neon-vfpv4 -mfloat-abi=hard -DDEFAULT_FLIP=1 -DASYNC_FLIP=1 -I$(SYSROOT)/usr/include/SDL
LDLIBS = -lSDL -lm -lpthread

zombierun: src/main.c
	@test -n "$(CROSS_COMPILE)" || { echo "ARM compiler not found"; exit 1; }
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

desktop: src/main.c
	gcc -std=gnu99 -O2 -Wall $< -o zombierun-desktop $$(sdl-config --cflags --libs) -lm -lpthread

PORTS = dist/Roms/PORTS
package: zombierun
	rm -rf dist
	mkdir -p $(PORTS)/Games/ZombieRun $(PORTS)/Imgs $(PORTS)/Shortcuts/Action
	cp zombierun pkg/launch.sh $(PORTS)/Games/ZombieRun/
	cp -r assets $(PORTS)/Games/ZombieRun/
	cp pkg/icon.png "$(PORTS)/Imgs/Zombie Run.png"
	cp "pkg/Zombie Run.port" $(PORTS)/Shortcuts/Action/
	chmod +x $(PORTS)/Games/ZombieRun/launch.sh $(PORTS)/Games/ZombieRun/zombierun "$(PORTS)/Shortcuts/Action/Zombie Run.port"

clean:
	rm -rf zombierun zombierun-desktop dist
.PHONY: desktop package clean
