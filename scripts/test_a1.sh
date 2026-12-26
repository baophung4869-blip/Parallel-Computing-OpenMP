#!/usr/bin/env bash

set -euo pipefail

cd "$(dirname "$0")/.."

mkdir -p build

echo "=========================================="
echo "         BUILDING A1 TEST SUITE"
echo "=========================================="

gcc -std=c11 -O2 -Wall -Wextra -fopenmp -Isrc/a1 \
    src/a1/gen.c \
    src/a1/tuantu.c \
    src/a1/songsong.c \
    src/a1/songsong2.c \
    src/a1/schedules.c \
    tests/a1/test_dot.c \
    -lm -o build/test_dot

echo "Build successful."
echo "Running integrated correctness tests..."

./build/test_dot 2>&1 | tee build/test_dot.log
