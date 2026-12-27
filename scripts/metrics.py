import csv
import json
import math
import sys

from pathlib import Path
from statistics import median


METHODS = [
    "Sequential",
    "Static",
    "SIMD",
    "Dynamic",
    "Guided",
]

TIMINGS = [
    "init_ms",
    "first_ms",
    "io_ms",
    "total_ms",
    "warm_ms",
]


def load_data(root):
    config = json.loads(
        (root / "environment.json").read_text(encoding="utf-8")
    )

    if config["runs"] < 5:
        raise ValueError("At least five runs are required")

    groups = {
        (n, method, p): {}
        for n in config["sizes"]
        for method in METHODS
        for p in (
            [1] if method == "Sequential"
            else config["threads"]
        )
    }

    expected_runs = set(range(1, config["runs"] + 1))

    with (root / "raw.tsv").open(
        encoding="utf-8-sig", newline=""
    ) as f:
        reader = csv.DictReader(f, delimiter="\t")

        for row in reader:
            key = (
                int(row["n"]),
                row["method"],
                int(row["p"])
            )

            run = int(row["run"])

            if key not in groups:
                raise ValueError(f"Unexpected configuration: {key}")

            if run not in expected_runs:
                raise ValueError(f"Invalid run: {run}")

            if run in groups[key]:
                raise ValueError(f"Duplicate measurement: {key}, {run}")

            values = {
                field: float(row[field])
                for field in TIMINGS + ["result"]
            }

            if not all(map(math.isfinite, values.values())):
                raise ValueError(f"Non-finite value: {key}")

            if any(values[field] < 0 for field in TIMINGS):
                raise ValueError(f"Negative time: {key}")

            if min(values["warm_ms"], values["total_ms"]) <= 0:
                raise ValueError(f"Invalid execution time: {key}")

            measured = (
                values["init_ms"]
                + values["first_ms"]
                + values["io_ms"]
            )

            if abs(measured - values["total_ms"]) > 3e-6:
                raise ValueError(f"Timing mismatch: {key}")

            groups[key][run] = values

    for key, data in groups.items():
        if set(data) != expected_runs:
            raise ValueError(f"Missing measurements: {key}")

    return config, groups


def calculate_metrics(groups):
    summary = []

    for (n, method, p), data in groups.items():
        baseline = groups[n, "Sequential", 1]

        reference = baseline[1]["result"]
        tolerance = 1e-10 * (1 + abs(reference))

        for values in data.values():
            if abs(values["result"] - reference) > tolerance:
                raise ValueError(
                    f"Incorrect result: N={n}, {method}, p={p}"
                )

        row = {
            "n": n,
            "method": method,
            "p": p,
            "runs": len(data),
        }

        for field in TIMINGS:
            samples = [
                values[field] for values in data.values()
            ]

            row["median_" + field] = median(samples)
            row["min_" + field] = min(samples)
            row["max_" + field] = max(samples)

        seq_time = median(
            v["warm_ms"] for v in baseline.values()
        )

        seq_total = median(
            v["total_ms"] for v in baseline.values()
        )

        speedup = seq_time / row["median_warm_ms"]

        row["speedup"] = speedup
        row["efficiency_pct"] = 100 * speedup / p
        row["total_speedup"] = (
            seq_total / row["median_total_ms"]
        )

        summary.append(row)

    return summary


def save_summary(root, summary):
    output = root / "summary.tsv"

    with output.open(
        "w", encoding="utf-8", newline=""
    ) as f:
        writer = csv.DictWriter(
            f,
            fieldnames=list(summary[0]),
            delimiter="\t"
        )

        writer.writeheader()
        writer.writerows(summary)

    print(f"\nOutput: {output}")


def print_results(config, summary):
    for n in config["sizes"]:
        print("\n" + "=" * 78)
        print(f"VECTOR SIZE N = {n:,}")
        print("=" * 78)

        print(
            f"{'Method':<13}"
            f"{'P':>4}"
            f"{'Median(ms)':>14}"
            f"{'Min(ms)':>12}"
            f"{'Max(ms)':>12}"
            f"{'Speedup':>10}"
            f"{'Eff(%)':>10}"
        )

        print("-" * 78)

        current = [
            row for row in summary if row["n"] == n
        ]

        for row in current:
            print(
                f"{row['method']:<13}"
                f"{row['p']:>4}"
                f"{row['median_warm_ms']:>14.6f}"
                f"{row['min_warm_ms']:>12.6f}"
                f"{row['max_warm_ms']:>12.6f}"
                f"{row['speedup']:>10.3f}"
                f"{row['efficiency_pct']:>10.2f}"
            )

        best = min(
            current,
            key=lambda row: row["median_warm_ms"]
        )

        print("-" * 78)
        print(f"Best method     : {best['method']}")
        print(f"Threads         : {best['p']}")
        print(f"Speedup         : {best['speedup']:.4f}x")
        print(f"Efficiency      : {best['efficiency_pct']:.2f}%")
        print(f"Total speedup   : {best['total_speedup']:.4f}x")


def main():
    if len(sys.argv) != 2:
        raise SystemExit("Usage: python3 metrics.py <run_directory>")

    root = Path(sys.argv[1])

    config, groups = load_data(root)
    summary = calculate_metrics(groups)

    print("=" * 78)
    print("A1 - BENCHMARK STATISTICAL ANALYSIS")
    print("=" * 78)

    print(f"Dataset sizes   : {config['sizes']}")
    print(f"Threads         : {config['threads']}")
    print(f"Runs per config : {config['runs']}")
    print(f"Configurations  : {len(summary)}")
    print(f"Measurements    : {sum(map(len, groups.values()))}")
    print("Validation      : PASS")

    print_results(config, summary)
    save_summary(root, summary)

    print("\nALL METRICS CALCULATED SUCCESSFULLY")


if __name__ == "__main__":
    main()
