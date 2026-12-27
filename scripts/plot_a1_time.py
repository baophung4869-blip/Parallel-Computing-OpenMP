import csv
import math
from pathlib import Path

import matplotlib

matplotlib.use("Agg")

import matplotlib.pyplot as plt


ROOT = Path(__file__).resolve().parents[1]

INPUT = ROOT / "results" / "a1" / "summary.csv"

OUTPUT = ROOT / "results" / "a1" / "figures"

OUTPUT.mkdir(parents=True, exist_ok=True)


SIZES = [10000, 1000000, 10000000]

THREADS = [1, 2, 4, 6, 8, 12]

METHODS = ["Static", "SIMD", "Dynamic", "Guided"]

COLORS = {
    "Sequential": "#374151",
    "Static": "#2563EB",
    "SIMD": "#059669",
    "Dynamic": "#DC2626",
    "Guided": "#9333EA",
}

MARKERS = {
    "Static": "o",
    "SIMD": "s",
    "Dynamic": "^",
    "Guided": "D",
}

SIZE_LABELS = {
    10000: r"$N=10^{4}$",
    1000000: r"$N=10^{6}$",
    10000000: r"$N=10^{7}$",
}


plt.rcParams.update({
    "font.family": "DejaVu Sans",
    "font.size": 10,
    "axes.titlesize": 14,
    "axes.labelsize": 11,
    "axes.titleweight": "bold",
    "axes.spines.top": False,
    "axes.spines.right": False,
    "axes.edgecolor": "#94A3B8",
    "axes.linewidth": 0.8,
    "xtick.color": "#334155",
    "ytick.color": "#334155",
    "figure.facecolor": "white",
    "axes.facecolor": "white",
    "pdf.fonttype": 42,
})


def load_results():
    data = {}

    with INPUT.open(
        encoding="utf-8-sig",
        newline=""
    ) as f:
        reader = csv.DictReader(f)

        for row in reader:
            key = (
                int(row["n"]),
                row["method"],
                int(row["p"])
            )

            if key in data:
                raise ValueError(f"Duplicate: {key}")

            if int(row["runs"]) < 5:
                raise ValueError(f"Insufficient runs: {key}")

            for scope in ["warm_ms", "total_ms"]:
                values = [
                    float(row[prefix + scope])
                    for prefix in ["min_", "median_", "max_"]
                ]

                if not all(
                    math.isfinite(x) and x > 0
                    for x in values
                ):
                    raise ValueError(f"Invalid timing: {key}")

                if not values[0] <= values[1] <= values[2]:
                    raise ValueError(f"Invalid statistics: {key}")

            data[key] = row

    expected = {
        (n, method, p)
        for n in SIZES
        for method in METHODS
        for p in THREADS
    }

    expected.update(
        (n, "Sequential", 1)
        for n in SIZES
    )

    if set(data) != expected:
        raise ValueError("Unexpected benchmark configurations")

    return data


def save_figure(fig, filename):
    png = OUTPUT / f"{filename}.png"
    pdf = OUTPUT / f"{filename}.pdf"

    fig.savefig(
        png,
        dpi=300,
        bbox_inches="tight",
        facecolor="white"
    )

    fig.savefig(
        pdf,
        bbox_inches="tight",
        facecolor="white"
    )

    plt.close(fig)

    for path in [png, pdf]:
        if not path.exists() or path.stat().st_size == 0:
            raise RuntimeError(f"Export failed: {path}")

        print(
            f"[CREATED] {path.name:<35}"
            f"{path.stat().st_size:>10} bytes"
        )


def plot_time(data, scope, title, filename):
    fig, axes = plt.subplots(
        1, 3,
        figsize=(15, 5.4)
    )

    for ax, n in zip(axes, SIZES):
        baseline = float(
            data[n, "Sequential", 1]["median_" + scope]
        )

        ax.axhline(
            baseline,
            color=COLORS["Sequential"],
            linestyle="--",
            linewidth=1.8,
            label="Sequential",
            zorder=2
        )

        for method in METHODS:
            rows = [
                data[n, method, p]
                for p in THREADS
            ]

            medians = [
                float(row["median_" + scope])
                for row in rows
            ]

            ax.plot(
                THREADS,
                medians,
                color=COLORS[method],
                marker=MARKERS[method],
                linewidth=2,
                markersize=6,
                markeredgecolor="white",
                markeredgewidth=0.7,
                label=method,
                zorder=3
            )

        ax.set_title(
            SIZE_LABELS[n],
            pad=13,
            color="#0F172A"
        )

        ax.set_xlabel("Number of threads")

        ax.set_ylabel("Execution time (ms)")

        ax.set_xticks(THREADS)

        ax.set_xlim(0.5, 12.5)

        if scope == "warm_ms":
            ax.set_yscale("log")
        else:
            ax.set_ylim(bottom=0)

        ax.grid(
            True,
            which="major",
            linestyle="--",
            linewidth=0.7,
            alpha=0.35
        )

        ax.set_axisbelow(True)

    handles, labels = axes[0].get_legend_handles_labels()

    fig.suptitle(
        title,
        fontsize=17,
        fontweight="bold",
        color="#0F172A",
        y=0.98
    )

    fig.legend(
        handles,
        labels,
        loc="upper center",
        bbox_to_anchor=(0.5, 0.91),
        ncol=5,
        frameon=False,
        fontsize=11
    )

    note = "Median of 5 runs per configuration"

    if scope == "warm_ms":
        note += " | 10 executions per batch | Logarithmic Y-axis"
    else:
        note += " | Initialization + first computation + I/O"

    fig.text(
        0.5,
        0.025,
        note,
        ha="center",
        fontsize=10,
        color="#475569"
    )

    fig.subplots_adjust(
        left=0.065,
        right=0.98,
        top=0.75,
        bottom=0.17,
        wspace=0.32
    )

    save_figure(fig, filename)


def main():
    print("=" * 60)
    print("A1 - EXECUTION TIME VISUALIZATION")
    print("=" * 60)

    data = load_results()

    print(f"Matplotlib     : {matplotlib.__version__}")
    print(f"Configurations : {len(data)}")
    print(f"Vector sizes   : {SIZES}")
    print(f"Threads        : {THREADS}")
    print("Validation     : PASS")

    print("\n===== GENERATING FIGURES =====")

    plot_time(
        data,
        "warm_ms",
        "Dot Product - Computation Time",
        "a1_computation_time"
    )

    plot_time(
        data,
        "total_ms",
        "Dot Product - Total Execution Time",
        "a1_total_time"
    )

    print("\n===== EXPORT SUMMARY =====")
    print("Figures        : 2")
    print("PNG files      : 2")
    print("PDF files      : 2")
    print("PNG resolution : 300 DPI")
    print("PDF format     : Vector")
    print("Status         : PASS")
    print("=" * 60)


if __name__ == "__main__":
    main()
