#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf -- "$out"' EXIT
flags=(-std=c11 -O2 -Wall -Wextra -Isrc/a2)
gcc "${flags[@]}" src/a2/sha256.c tests/a2/test_sha256.c -o "$out/fixed"
gcc "${flags[@]}" src/a2/sha256.c tests/a2/test_boundaries.c -lcrypto -o "$out/boundaries"
"$out/fixed"
"$out/boundaries"
echo "A2 portable SHA-256 tests: PASS"
