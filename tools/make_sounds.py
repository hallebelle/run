#!/usr/bin/env python3
"""0.62: mp3 sources -> assets/sounds/*.raw (signed 16-bit little endian, mono, 44100 Hz), the format main.c loads.
Usage: python3 tools/make_sounds.py [SRC_DIR=tools/sounds_src] [OUT_DIR=assets/sounds]   (needs ffmpeg and numpy)
Each sound is decoded, the silence at its head is cut (so a shot is heard on the frame it is fired), a quiet tail is cut and
faded out over 30 ms (no click at the end). Offsets that main.c depends on are printed; they assume the trimmed onsets below."""
import os, subprocess, sys
import numpy as np
SRC = sys.argv[1] if len(sys.argv) > 1 else "tools/sounds_src"
OUT = sys.argv[2] if len(sys.argv) > 2 else "assets/sounds"
RATE = 44100
# name: (source file, onset threshold (0-1) for the head trim, tail threshold)
SND = {
    "fire":     ("gun_fire.mp3", 0.10, 0.004),
    "reload":   ("gun_reload.mp3", 0.03, 0.004),
    "magin":    ("mag_insert.mp3", 0.03, 0.004),
    "crow":     ("mightuser-1-an_ominous-crow-call-255173.mp3", 0.02, 0.003),
    "nearmiss": ("near_miss.mp3", 0.02, 0.004),
    "thunder":  ("universfield-loud-thunder-192165.mp3", 0.02, 0.003),
    "catch":    ("zombie_catch.mp3", 0.02, 0.004),
    "groan":    ("zombie_sound.mp3", 0.02, 0.004),
    "yell":     ("man_yell_death.mp3", 0.02, 0.004),                  # 0.65: the player's death scream
    "stumble":  ("tree_and_gravestone_stumble.mp3", 0.02, 0.004),     # 0.65: hitting a trunk or a gravestone
    "corn":     ("cornfield_stalk_pass.mp3", 0.02, 0.004),            # 0.65: crossing a corn wall sideways
    "headshot": ("freesound_community-086230_headshotwav-40654.mp3", 0.05, 0.004),   # 0.68: a zombie's head blown off
    "sgfire":   ("shotgun_fire.mp3", 0.05, 0.004),                    # 0.93: the lupara
    "sgopen":   ("barrel_open.mp3", 0.05, 0.004),                     # 0.93: break open and snap shut
    "sgshell":  ("shell_load.mp3", 0.05, 0.004),                      # 0.93: shells into the chambers
    "skfire":   ("smg_single_shoot.mp3", 0.05, 0.010),                # 1.39: one Skorpion shot, played again for every round
    "skslide":  ("smg_slide.mp3", 0.03, 0.004),                      # 1.39: Skorpion slide after the magazine
}
os.makedirs(OUT, exist_ok=True)
for name, (src, th_on, th_off) in SND.items():
    raw = subprocess.run(["ffmpeg", "-v", "error", "-i", os.path.join(SRC, src), "-ac", "1", "-ar", str(RATE), "-f", "s16le", "-"],
                         check=True, capture_output=True).stdout
    a = np.frombuffer(raw, dtype="<i2").astype(np.float32) / 32768
    on = int(np.argmax(np.abs(a) > th_on))
    on = max(0, on - int(0.004 * RATE))                       # 4 ms of lead-in so the attack is not cut
    off = len(a) - int(np.argmax(np.abs(a[::-1]) > th_off))
    b = a[on:off].copy()
    n = min(len(b), int(0.030 * RATE)); b[-n:] *= np.linspace(1, 0, n, dtype=np.float32)
    if on > 0: b[:int(0.002 * RATE)] *= np.linspace(0, 1, int(0.002 * RATE), dtype=np.float32)
    (np.clip(b, -1, 1) * 32767).astype("<i2").tofile(os.path.join(OUT, name + ".raw"))
    print("%-9s cut %.3f s from the head, %.2f s long" % (name, on / RATE, len(b) / RATE))
