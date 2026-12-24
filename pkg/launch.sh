#!/bin/sh
cd "$(dirname "$0")"
./zombierun > log.txt 2>&1
# vibration motor off, in case the game did not stop it
echo 1 > /sys/class/gpio/gpio48/value 2>/dev/null
