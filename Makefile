CC := $(CROSS_COMPILE)gcc
CFLAGS := -std=gnu99 -O3 -Wall -marm -mcpu=cortex-a7 -mfpu=neon-vfpv4 -mfloat-abi=hard -I$(PREFIX)/include -I$(PREFIX)/include/SDL
LDLIBS := -L$(PREFIX)/lib -lSDL -lm -lpthread

zombierun: src/main.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

desktop: src/main.c
	gcc -std=gnu99 -O2 -Wall $< -o zombierun-desktop $$(sdl-config --cflags --libs) -lm

package: zombierun
	mkdir -p dist/App/ZombieRun
	cp zombierun pkg/config.json pkg/launch.sh dist/App/ZombieRun/
	chmod +x dist/App/ZombieRun/launch.sh

clean:
	rm -rf zombierun zombierun-desktop dist
.PHONY: desktop package clean
