#!/bin/sh
# Build with gcc on Linux, macOS or WSL: sh race/build.sh
set -e
cd "$(dirname "$0")"
mkdir -p bin
gcc -O3 -march=native -o bin/race4 race4.c -lm
