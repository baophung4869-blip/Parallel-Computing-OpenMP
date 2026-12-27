import csv
import hashlib
import json
import math
import os
import platform
import subprocess as sp

from datetime import datetime
from pathlib import Path
from tempfile import mkdtemp

# Project root
os.chdir(Path(__file__).resolve().parents[1])

# Experiment configuration
sizes = [10000, 1000000, 10000000]

threads = [1, 2, 4, 6, 8, 12]

methods = [
    'Static',
    'SIMD',
    'Dynamic',
    'Guided'
]

jobs = [('Sequential', 1)] + [
    (m, p)
    for p in threads
    for m in methods
]

expected = {
    (r, m, p)
    for r in range(1, 6)
    for m, p in jobs
}

# Create a separate output directory
Path('build').mkdir(exist_ok=True)

out = Path(mkdtemp(
    prefix=datetime.now().strftime('a1_%Y%m%d_%H%M%S_'),
    dir='build'
))

print("=" * 60)
print("           A1 - FULL BENCHMARK EXPERIMENT")
print("=" * 60)
print("Vector sizes     :", sizes)
print("Thread settings  :", threads)
print("Methods          : 5")
print("Repeats          : 5")
print("Batch size       : 10")
print("Configurations   : 75")
print("Measurements     : 375")
print("Output directory :", out)
print("=" * 60, flush=True)

# Compile program
sp.run(
    ['bash', 'scripts/build_a1.sh'],
    check=True
)

# Collect environment information
def probe(*args):
    try:
        return sp.check_output(
            args,
            text=True,
            stderr=sp.DEVNULL
        ).strip()

    except (OSError, sp.CalledProcessError):
        return 'unavailable'

files = list(Path('src/a1').glob('*.[ch]')) + [
    Path('scripts/build_a1.sh'),
    Path(__file__)
]

meta = dict(
    sizes=sizes,
    threads=threads,
    seed=42,
    runs=5,
    batch=10,
    chunk=256,
    os=platform.platform(),
    python=platform.python_version(),
    cpu=probe('lscpu'),
    affinity=sorted(os.sched_getaffinity(0)),
    ram=Path('/proc/meminfo').read_text().splitlines()[0],
    compiler=probe('gcc', '--version').splitlines()[0],
    libgomp=probe('dpkg-query', '-W', 'libgomp1'),
    build=Path('scripts/build_a1.sh').read_text(),
    omp={
        k: v for k, v in os.environ.items()
        if k.startswith('OMP_')
    },
    sources={
        f.name: hashlib.sha256(f.read_bytes()).hexdigest()
        for f in files
    }
)

(out / 'environment.json').write_text(
    json.dumps(meta, indent=2)
)

# Read TSV data
def read(path):
    with path.open(newline='') as f:
        return list(csv.DictReader(f, delimiter='\t'))

all_rows = []

# Run experiment for each vector size
for n in sizes:

    print("\n" + "=" * 60)
    print(f"RUNNING N = {n:,}")
    print("=" * 60, flush=True)

    result = out / f'results_{n}.tsv'
    timing = out / f'timings_{n}.tsv'

    with timing.open('x') as f:

        sp.run(
            ['./build/a1', '--full', str(n), str(result)],
            stdout=f,
            check=True
        )

    rows = read(timing)
    values = read(result)

    # Check number of measurements
    if len(rows) != 125 or len(values) != 125:
        raise ValueError(f'Wrong row count for N={n}')

    missing = expected.copy()

    for t, v in zip(rows, values):

        key = (
            int(t['run']),
            t['method'],
            int(t['p'])
        )

        result_key = (
            int(v['run']),
            v['method'],
            int(v['threads'])
        )

        # Detect duplicate or incorrect configuration
        if key != result_key or key not in missing:
            raise ValueError(f'Invalid row {key}')

        missing.remove(key)

        # Read timing measurements
        a, b, c, d, e = [
            float(t[x + '_ms'])
            for x in [
                'init',
                'first',
                'io',
                'total',
                'warm'
            ]
        ]

        # Validate timing data
        if (
            not all(map(math.isfinite, [
                a, b, c, d, e,
                float(v['result'])
            ]))
            or min(a, b, d, e) <= 0
            or c < 0
            or abs(a + b + c - d) > 0.000003
        ):
            raise ValueError(f'Invalid duration {key}')

        all_rows.append(
            dict(n=n, **t, result=v['result'])
        )

    if missing:
        raise ValueError('Incomplete measurements')

    print("\nValidation       : PASS")
    print(f"Vector size      : {n:,}")
    print("Measurements     : 125/125")
    print(f"Overall progress : {len(all_rows)}/375")
    print(f"Progress         : {100*len(all_rows)/375:.2f}%",
          flush=True)

# Save complete raw dataset
with (out / 'raw.tsv').open('x', newline='') as f:

    writer = csv.DictWriter(
        f,
        fieldnames=all_rows[0].keys(),
        delimiter='\t'
    )

    writer.writeheader()
    writer.writerows(all_rows)

print("\n" + "=" * 60)
print("               EXPERIMENT SUMMARY")
print("=" * 60)
print("Total configurations : 75")
print("Total measurements   :", len(all_rows))
print("Expected measurements: 375")
print("Validation           : PASS")
print("Missing records      : 0")
print("Duplicate records    : 0")
print("Progress             : 100.00%")
print("=" * 60)
print("PASS: 375/375 measurements verified")
print("Raw data:", out / 'raw.tsv')
print("Environment:", out / 'environment.json')
print("=" * 60)
