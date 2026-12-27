import math

import matplotlib

matplotlib.use("Agg")

import matplotlib.pyplot as plt
from matplotlib.ticker import PercentFormatter

from plot_a1_time import (
    SIZES,
    THREADS,
    METHODS,
    COLORS,
    MARKERS,
    SIZE_LABELS,
    load_results,
    save_figure,
)


def validate_metrics(data):
    checked = 0

    for n in SIZES:
        baseline = float(
            data[n, "Sequential", 1]["median_warm_ms"]
        )

        for method in METHODS:
            for p in THREADS:
                row = data[n, method, p]

                runtime = float(row["median_warm_ms"])
                speedup = float(row["speedup"])
                efficiency = float(row["efficiency_pct"])

                expected_speedup = baseline / runtime
                expected_efficiency = 100 * expected_speedup / p

                if not all(
                    math.isfinite(x) and x > 0
                    for x in [speedup, efficiency]
                ):
                    raise ValueError(
                        f"Invalid metrics: {n}, {method}, {p}"
                    )

                if not math.isclose(
                    speedup,
                    expected_speedup,
                    rel_tol=1e-9
                ):
                    raise ValueError(
                        f"Speedup mismatch: {n}, {method}, {p}"
                    )

                if not math.isclose(
                    efficiency,
                    expected_efficiency,
                    rel_tol=1e-9
                ):
                    raise ValueError(
                        f"Efficiency mismatch: {n}, {method}, {p}"
                    )

                checked += 1

    return checked


def get_values(data, n, method, metric):
    return [
        float(data[n, method, p][metric])
        for p in THREADS
    ]


def configure_axis(ax, n):
    ax.set_title(
        SIZE_LABELS[n],
        pad=13,
        color="#0F172A"
    )

    ax.set_xlabel("Number of threads")

    ax.set_xticks(THREADS)

    ax.set_xlim(0.5, 12.5)

    ax.grid(
        True,
        which="major",
        linestyle="--",
        linewidth=0.7,
        alpha=0.35
    )

    ax.set_axisbelow(True)


def plot_methods(ax, data, n, metric):
    for method in METHODS:
        values = get_values(
            data, n, method, metric
        )

        ax.plot(
            THREADS,
            values,
            color=COLORS[method],
            marker=MARKERS[method],
            linewidth=2.1,
            markersize=6.5,
            markeredgecolor="white",
            markeredgewidth=0.7,
            label=method,
            zorder=3
        )


def configure_figure(fig, axes, title, note):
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
        wspace=0.33
    )


def plot_speedup(data):
    fig, axes = plt.subplots(
        1, 3,
        figsize=(15, 5.4)
    )

    maximum = max(
        float(row["speedup"])
        for row in data.values()
    )

    upper = max(12.5, maximum * 1.12)

    for ax, n in zip(axes, SIZES):
        configure_axis(ax, n)

        ax.plot(
            THREADS,
            THREADS,
            linestyle="--",
            linewidth=1.6,
            color="#64748B",
            label="Ideal speedup",
            zorder=1
        )

        ax.axhline(
            1.0,
            color="#94A3B8",
            linestyle=":",
            linewidth=1.2,
            zorder=1
        )

        plot_methods(
            ax,
            data,
            n,
            "speedup"
        )

        ax.set_ylabel("Speedup")

        ax.set_ylim(0, upper)

    configure_figure(
        fig,
        axes,
        "Dot Product - Parallel Speedup",
        "Speedup = Tseq / Tp | Median computation time "
        "| 5 runs per configuration"
    )

    save_figure(fig, "a1_speedup")


def plot_efficiency(data):
    fig, axes = plt.subplots(
        1, 3,
        figsize=(15, 5.4)
    )

    maximum = max(
        float(row["efficiency_pct"])
        for row in data.values()
    )

    upper = max(110, maximum * 1.12)

    for ax, n in zip(axes, SIZES):
        configure_axis(ax, n)

        ax.axhline(
            100,
            color="#64748B",
            linestyle="--",
            linewidth=1.6,
            label="Ideal efficiency",
            zorder=1
        )

        plot_methods(
            ax,
            data,
            n,
            "efficiency_pct"
        )

        ax.set_ylabel("Parallel efficiency")

        ax.set_ylim(0, upper)

        ax.yaxis.set_major_formatter(
            PercentFormatter(xmax=100, decimals=0)
        )

    configure_figure(
        fig,
        axes,
        "Dot Product - Parallel Efficiency",
        "Efficiency = Speedup / Threads x 100% "
        "| Sequential baseline | 5 runs per configuration"
    )

    save_figure(fig, "a1_efficiency")


def print_summary(data):
    for n in SIZES:
        print("\n" + "=" * 68)
        print(f"VECTOR SIZE N = {n:,}")
        print("=" * 68)

        print(
            f"{'Method':<15}"
            f"{'Best P':>10}"
            f"{'Speedup':>15}"
            f"{'Efficiency':>18}"
        )

        print("-" * 68)

        for method in METHODS:
            rows = [
                data[n, method, p]
                for p in THREADS
            ]

            best = max(
                rows,
                key=lambda row: float(row["speedup"])
            )

            speedup = float(best["speedup"])
            efficiency = float(best["efficiency_pct"])

            print(
                f"{method:<15}"
                f"{int(best['p']):>10}"
                f"{speedup:>14.4f}x"
                f"{efficiency:>17.2f}%"
            )


def main():
    print("=" * 68)
    print("A1 - SPEEDUP AND EFFICIENCY ANALYSIS")
    print("=" * 68)

    data = load_results()

    checked = validate_metrics(data)

    print(f"Total configurations    : {len(data)}")
    print(f"Parallel configurations : {checked}")
    print(f"Vector sizes            : {SIZES}")
    print(f"Thread counts           : {THREADS}")
    print("Speedup validation      : PASS")
    print("Efficiency validation   : PASS")

    print_summary(data)

    print("\n===== GENERATING FIGURES =====")

    plot_speedup(data)
    plot_efficiency(data)

    print("\n===== EXPORT SUMMARY =====")
    print("Figures        : 2")
    print("PNG files      : 2")
    print("PDF files      : 2")
    print("PNG resolution : 300 DPI")
    print("PDF format     : Vector")
    print("Status         : PASS")

    print("=" * 68)


if __name__ == "__main__":
    main()
