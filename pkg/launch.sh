#!/bin/sh
cd "$(dirname "$0")"
./zombierun > log.txt 2>&1
