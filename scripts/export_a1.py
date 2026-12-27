import csv
import json
import math
import sys
import shutil

from pathlib import Path

from metrics import load_data, calculate_metrics


def read_tsv(path):
    with path.open(
        encoding="utf-8-sig",
        newline=""
    ) as f:
        return list(csv.DictReader(f, delimiter="\t"))


def write_csv(path, rows):
    if not rows:
        raise ValueError("Empty dataset")

    with path.open(
        "w",
        encoding="utf-8",
        newline=""
    ) as f:
        writer = csv.DictWriter(
            f,
            fieldnames=list(rows[0])
        )

        writer.writeheader()
        writer.writerows(rows)


def write_json(path, data):
    with path.open("w", encoding="utf-8") as f:
        json.dump(
            data,
            f,
            indent=4,
            ensure_ascii=False,
            allow_nan=False
        )
        f.write("\n")


def validate_csv(path, expected):
    with path.open(
        encoding="utf-8",
        newline=""
    ) as f:
        actual = list(csv.DictReader(f))

    normalized = [
        {k: str(v) for k, v in row.items()}
        for row in expected
    ]

    if actual != normalized:
        raise ValueError(f"CSV mismatch: {path}")

    print(f"[PASS] {path.name} - {len(actual)} rows")


def validate_json(path, expected):
    data = json.loads(
        path.read_text(encoding="utf-8")
    )

    if data != expected:
        raise ValueError(f"JSON mismatch: {path}")

    print(f"[PASS] {path.name}")


def select_best(summary, sizes):
    best = []

    for n in sizes:
        candidates = [
            row for row in summary
            if row["n"] == n
        ]

        fastest = min(
            candidates,
            key=lambda row: row["median_warm_ms"]
        )

        best.append(fastest)

    return best


def validate_metrics(summary):
    for row in summary:
        speedup = row["speedup"]
        efficiency = row["efficiency_pct"]

        expected = 100.0 * speedup / row["p"]

        if not math.isclose(
            efficiency,
            expected,
            rel_tol=1e-12
        ):
            raise ValueError("Invalid efficiency")

        if row["method"] == "Sequential":
            if not math.isclose(speedup, 1.0):
                raise ValueError("Invalid baseline")

        for field in [
            "init_ms",
            "first_ms",
            "io_ms",
            "total_ms",
            "warm_ms"
        ]:
            low = row["min_" + field]
            mid = row["median_" + field]
            high = row["max_" + field]

            if not low <= mid <= high:
                raise ValueError("Invalid statistics")


def main():
    if len(sys.argv) != 3:
        raise SystemExit(
            "Usage: export_a1.py <input> <output>"
        )

    source = Path(sys.argv[1])
    output = Path(sys.argv[2])

    config, groups = load_data(source)

    raw = read_tsv(source / "raw.tsv")
    summary = calculate_metrics(groups)

    validate_metrics(summary)

    best = select_best(
        summary,
        config["sizes"]
    )

    expected_rows = len(summary) * config["runs"]

    if len(raw) != expected_rows:
        raise ValueError("Unexpected measurement count")

    print("=" * 60)
    print("A1 - EXPERIMENT RESULT EXPORT")
    print("=" * 60)

    print(f"Measurements   : {len(raw)}")
    print(f"Configurations : {len(summary)}")
    print(f"Dataset sizes  : {config['sizes']}")
    print(f"Threads        : {config['threads']}")
    print(f"Repetitions    : {config['runs']}")
    print(f"Batch size     : {config['batch']}")
    print(f"Random seed    : {config['seed']}")

    report = {
        "experiment": "A1 - Vector Dot Product",
        "time_unit": "milliseconds",
        "statistics": ["median", "min", "max"],
        "speedup_basis": "median_warm_ms",
        "efficiency_unit": "percent",
        "sizes": config["sizes"],
        "threads": config["threads"],
        "seed": config["seed"],
        "runs": config["runs"],
        "batch": config["batch"],
        "chunk": config["chunk"],
        "measurement_count": len(raw),
        "configuration_count": len(summary),
        "best_by_compute_time": best,
        "results": summary
    }

    output.mkdir(parents=True, exist_ok=True)

    targets = [
        "raw.csv",
        "summary.csv",
        "summary.json",
        "environment.json"
    ]

    for name in targets:
        if (output / name).exists():
            raise FileExistsError(
                f"Output already exists: {name}"
            )

    write_csv(output / "raw.csv", raw)
    write_csv(output / "summary.csv", summary)
    write_json(output / "summary.json", report)

    shutil.copyfile(
        source / "environment.json",
        output / "environment.json"
    )

    print("\n===== EXPORT VALIDATION =====")

    validate_csv(output / "raw.csv", raw)

    validate_csv(
        output / "summary.csv",
        summary
    )

    validate_json(
        output / "summary.json",
        report
    )

    validate_json(
        output / "environment.json",
        config
    )

    print("\n===== BEST CONFIGURATIONS =====")

    for row in best:
        print(
            f"N={row['n']:>9} | "
            f"{row['method']:<10} | "
            f"P={row['p']:>2} | "
            f"S={row['speedup']:.4f}x | "
            f"E={row['efficiency_pct']:.2f}%"
        )

    print("\n===== GENERATED FILES =====")

    for name in targets:
        file = output / name

        print(
            f"{file.name:<22}"
            f"{file.stat().st_size:>10} bytes"
        )

    print("\nALL EXPORT TESTS PASSED")


if __name__ == "__main__":
    main()
