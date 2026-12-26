#!/usr/bin/env bash

set -euo pipefail

cd "$(dirname "$0")/.."

bash scripts/build_a1.sh

# Create a separate directory for each experiment
dir=$(mktemp -d build/scopes_XXXXXXXX)

echo "=================================================="
echo "       A1 - EXECUTION TIME BREAKDOWN"
echo "=================================================="
echo "Output: $dir"
echo "Vector size: 1000000"
echo "OpenMP threads: 4"
echo "Repeats: 5"
echo "Time unit: milliseconds"
echo "=================================================="

# Execute benchmark
./build/a1 --scopes "$dir/results.tsv" > "$dir/timings.tsv"

# Verify measurements and display results
awk -F '\t' '
BEGIN {
    split("Sequential Static SIMD Dynamic Guided", names, " ")

    for (i=1;i<=5;i++)
        p[names[i]] = (i==1 ? 1 : 4)

    printf "Run %-11s %2s %11s %11s %11s %11s %11s\n",
           "Method","p","Init_ms","First_ms","IO_ms","Total_ms","Warm_ms"
}

NR>1 {
    d=$7-($4+$5+$6)

    if (NF!=8 ||
        $1 !~ /^[1-5]$/ ||
        !($2 in p) ||
        $3!=p[$2] ||
        seen[$1,$2]++ ||
        d>0.000003 ||
        d< -0.000003)
        bad=1

    printf "%3d %-11s %2d %11.6f %11.6f %11.6f %11.6f %11.6f\n",
           $1,$2,$3,$4,$5,$6,$7,$8
}

END {
    if (bad || NR!=26) {
        print "FAIL: check timings.tsv"
        exit 1
    }

    print "=================================================="
    print "PASS: 25/25 measurements verified"
    print "=================================================="
}' "$dir/timings.tsv"

echo "Results saved successfully."
echo "Timing file: $dir/timings.tsv"
echo "Result file: $dir/results.tsv"
