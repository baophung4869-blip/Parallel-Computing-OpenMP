import csv
import math
from collections import Counter

import matplotlib
matplotlib.use("Agg")

import matplotlib.pyplot as plt
from matplotlib.ticker import PercentFormatter

from plot_a1_time import (
    ROOT,
    SIZES,
    THREADS,
    METHODS,
    COLORS,
    MARKERS,
    SIZE_LABELS,
    load_results,
    save_figure,
)


SCHEDULES = ["Static", "Dynamic", "Guided"]

TABLE = ROOT / "results" / "a1" / "comparison.csv"


def get_time(data, n, method, p):
    row = data[n, method, p]

    return float(row["median_warm_ms"])


def calculate_comparison(data):
    results = []

    for n in SIZES:
        for p in THREADS:
            static = get_time(data, n, "Static", p)
            simd = get_time(data, n, "SIMD", p)
            dynamic = get_time(data, n, "Dynamic", p)
            guided = get_time(data, n, "Guided", p)

            reduction = 100.0 * (static - simd) / static

            acceleration = static / simd

            schedules = {
                "Static": static,
                "Dynamic": dynamic,
                "Guided": guided,
            }

            best = min(schedules, key=schedules.get)

            result = {
                "n": n,
                "threads": p,
                "static_ms": static,
                "simd_ms": simd,
                "dynamic_ms": dynamic,
                "guided_ms": guided,
                "simd_speedup_vs_static": acceleration,
                "simd_time_reduction_pct": reduction,
                "best_schedule": best,
                "best_schedule_ms": schedules[best],
            }

            for method in METHODS:
                row = data[n, method, p]

                low = float(row["min_warm_ms"])
                high = float(row["max_warm_ms"])
                mid = float(row["median_warm_ms"])

                prefix = method.lower()

                result[prefix + "_min_ms"] = low
                result[prefix + "_max_ms"] = high

                result[prefix + "_range_pct"] = (
                    100.0 * (high - low) / mid
                )

            results.append(result)

    return results


def validate_comparison(results):
    expected = len(SIZES) * len(THREADS)

    if len(results) != expected:
        raise ValueError("Unexpected comparison count")

    for row in results:
        static = row["static_ms"]
        simd = row["simd_ms"]

        expected_gain = 100 * (1 - simd / static)

        if not math.isclose(
            expected_gain,
            row["simd_time_reduction_pct"],
            rel_tol=1e-9,
            abs_tol=1e-9
        ):
            raise ValueError("Invalid SIMD comparison")

        minimum = min(
            row["static_ms"],
            row["dynamic_ms"],
            row["guided_ms"]
        )

        if row["best_schedule_ms"] != minimum:
            raise ValueError("Incorrect schedule selection")


def export_comparison(results):
    with TABLE.open(
        "w",
        encoding="utf-8",
        newline=""
    ) as f:
        writer = csv.DictWriter(
            f,
            fieldnames=list(results[0])
        )

        writer.writeheader()
        writer.writerows(results)

    print(f"[CREATED] {TABLE.name}")


def finish_figure(fig, title, note):
    fig.suptitle(
        title,
        fontsize=17,
        fontweight="bold",
        color="#0F172A",
        y=0.98
    )

    fig.text(
        0.5,
        0.025,
        note,
        ha="center",
        fontsize=10,
        color="#475569"
    )

    fig.subplots_adjust(
        left=0.07,
        right=0.98,
        top=0.76,
        bottom=0.17,
        wspace=0.35
    )


def plot_simd_gain(results):
    fig, axes = plt.subplots(
        1, 3,
        figsize=(15, 5.5)
    )

    values = [
        row["simd_time_reduction_pct"]
        for row in results
    ]

    lower = min(-10, min(values) - 18)
    upper = max(20, max(values) + 18)

    for ax, n in zip(axes, SIZES):
        rows = [
            row for row in results
            if row["n"] == n
        ]

        gains = [
            row["simd_time_reduction_pct"]
            for row in rows
        ]

        colors = [
            "#059669" if value >= 0 else "#DC2626"
            for value in gains
        ]

        positions = list(range(len(THREADS)))

        bars = ax.bar(
            positions,
            gains,
            color=colors,
            width=0.65,
            zorder=3
        )

        ax.axhline(
            0,
            color="#334155",
            linewidth=1.1
        )

        ax.bar_label(
            bars,
            labels=[f"{v:.1f}%" for v in gains],
            padding=4,
            fontsize=8
        )

        ax.set_xticks(positions)
        ax.set_xticklabels(THREADS)

        ax.set_ylim(lower, upper)

        ax.set_title(SIZE_LABELS[n], pad=12)
        ax.set_xlabel("Number of threads")
        ax.set_ylabel("Time reduction")

        ax.yaxis.set_major_formatter(
            PercentFormatter(xmax=100)
        )

        ax.grid(
            axis="y",
            linestyle="--",
            alpha=0.35
        )

        ax.set_axisbelow(True)

    finish_figure(
        fig,
        "SIMD Performance Relative to OpenMP Static",
        "Positive: faster | Negative: slower "
        "| Same vector size and thread count"
    )

    save_figure(fig, "a1_simd_gain")


def plot_schedules(data):
    fig, axes = plt.subplots(
        1, 3,
        figsize=(15, 5.5)
    )

    for ax, n in zip(axes, SIZES):
        for method in SCHEDULES:
            times = [
                get_time(data, n, method, p)
                for p in THREADS
            ]

            ax.plot(
                THREADS,
                times,
                color=COLORS[method],
                marker=MARKERS[method],
                linewidth=2.2,
                markersize=7,
                markeredgecolor="white",
                label=method
            )

        ax.set_title(SIZE_LABELS[n], pad=12)

        ax.set_xlabel("Number of threads")
        ax.set_ylabel("Computation time (ms)")

        ax.set_xticks(THREADS)
        ax.set_xlim(0.5, 12.5)

        ax.set_yscale("log")

        ax.grid(
            True,
            linestyle="--",
            alpha=0.35
        )

    handles, labels = axes[0].get_legend_handles_labels()

    fig.legend(
        handles,
        labels,
        loc="upper center",
        bbox_to_anchor=(0.5, 0.91),
        ncol=3,
        frameon=False,
        fontsize=11
    )

    finish_figure(
        fig,
        "OpenMP Scheduling Strategy Comparison",
        "Median computation time | 5 runs per configuration "
        "| Logarithmic Y-axis"
    )

    save_figure(fig, "a1_scheduling")


def plot_dispersion(data):
    fig, axes = plt.subplots(
        1, 3,
        figsize=(16, 5.8)
    )

    offsets = [-0.27, -0.09, 0.09, 0.27]

    for ax, n in zip(axes, SIZES):
        for method, offset in zip(METHODS, offsets):
            positions = []
            medians = []
            errors_low = []
            errors_high = []

            for index, p in enumerate(THREADS):
                row = data[n, method, p]

                low = float(row["min_warm_ms"])
                mid = float(row["median_warm_ms"])
                high = float(row["max_warm_ms"])

                positions.append(index + offset)

                medians.append(mid)

                errors_low.append(mid - low)
                errors_high.append(high - mid)

            ax.errorbar(
                positions,
                medians,
                yerr=[errors_low, errors_high],
                fmt=MARKERS[method],
                color=COLORS[method],
                capsize=3,
                markersize=5,
                elinewidth=1.4,
                capthick=1.2,
                label=method
            )

        ax.set_title(SIZE_LABELS[n], pad=12)

        ax.set_xticks(range(len(THREADS)))
        ax.set_xticklabels(THREADS)

        ax.set_xlabel("Number of threads")
        ax.set_ylabel("Computation time (ms)")

        ax.set_yscale("log")

        ax.grid(
            True,
            linestyle="--",
            alpha=0.3
        )

        ax.set_axisbelow(True)

    handles, labels = axes[0].get_legend_handles_labels()

    fig.legend(
        handles,
        labels,
        loc="upper center",
        bbox_to_anchor=(0.5, 0.91),
        ncol=4,
        frameon=False,
        fontsize=11
    )

    finish_figure(
        fig,
        "Execution Time Variability",
        "Markers: median | Error bars: minimum to maximum "
        "| 5 runs | Logarithmic Y-axis"
    )

    save_figure(fig, "a1_dispersion")


def print_analysis(results):
    for n in SIZES:
        current = [
            row for row in results
            if row["n"] == n
        ]

        print("\n" + "=" * 72)
        print(f"VECTOR SIZE N = {n:,}")
        print("=" * 72)

        print(
            f"{'P':>4}"
            f"{'Static(ms)':>15}"
            f"{'SIMD(ms)':>15}"
            f"{'Gain(%)':>14}"
            f"{'Best schedule':>20}"
        )

        print("-" * 72)

        for row in current:
            print(
                f"{row['threads']:>4}"
                f"{row['static_ms']:>15.6f}"
                f"{row['simd_ms']:>15.6f}"
                f"{row['simd_time_reduction_pct']:>14.2f}"
                f"{row['best_schedule']:>20}"
            )

        wins = Counter(
            row["best_schedule"]
            for row in current
        )

        faster = sum(
            row["simd_time_reduction_pct"] > 0
            for row in current
        )

        print("\nSchedule wins:")

        for method in SCHEDULES:
            print(f"  {method:<12}: {wins[method]}/6")

        print(f"SIMD faster  : {faster}/6")


def main():
    print("=" * 72)
    print("A1 - ADVANCED PERFORMANCE ANALYSIS")
    print("=" * 72)

    data = load_results()

    results = calculate_comparison(data)

    validate_comparison(results)

    print(f"Input configurations : {len(data)}")
    print(f"Comparison groups    : {len(results)}")
    print("Validation           : PASS")

    print_analysis(results)

    print("\n===== EXPORT RESULTS =====")

    export_comparison(results)

    plot_simd_gain(results)
    plot_schedules(data)
    plot_dispersion(data)

    print("\n===== EXPORT SUMMARY =====")
    print("Comparison rows : 18")
    print("CSV files       : 1")
    print("PNG files       : 3")
    print("PDF files       : 3")
    print("Resolution      : 300 DPI")
    print("Status          : PASS")
    print("=" * 72)


if __name__ == "__main__":
    main()
