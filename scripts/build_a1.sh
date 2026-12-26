#!/usr/bin/env bash

set -euo pipefail

cd "$(dirname "$0")/.."

dest="${1:-build}"

mkdir -p "$dest"

echo "=========================================="
echo "          BUILD A1 BENCHMARK"
echo "=========================================="

gcc -std=c11 -O2 -Wall -Wextra -fopenmp -Isrc/a1 \
    src/a1/main.c \
    src/a1/gen.c \
    src/a1/tuantu.c \
    src/a1/songsong.c \
    src/a1/songsong2.c \
    src/a1/schedules.c \
    -lm -o "$dest/a1"

echo "Build successful."
echo "Executable: $dest/a1"
