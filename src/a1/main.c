#include <string.h>
#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

#include "gen.h"
#include "tuantu.h"
#include "songsong.h"
#include "songsong2.h"
#include "schedules.h"

/* Cau hinh benchmark */
enum {
    RUNS = 5,
    BATCH = 10,
    METHODS = 5
};

/*
 * Lua chon phien ban thuat toan.
 * Tat ca phien ban su dung cung du lieu dau vao.
 */
static double compute(int mode,
                      size_t n,
                      const double *a,
                      const double *b,
                      int p) {

    switch (mode) {

        case SEQ:
            return dot_product_seq(n, a, b);

        case STATIC:
            return dot_product_par(n, a, b, p);

        case SIMD:
            return dot_product_par_simd(n, a, b, p);

        default:
            return other_schedule(n, a, b, p, mode);
    }
}

/* Kiem tra sai so */
static int valid(double value, long double ref) {

    long double error =
        fabsl((long double)value - ref);

    long double tolerance =
        1e-10L * (1 + fabsl(ref));

    return isfinite(value) && error <= tolerance;
}

/*
 * Do thoi gian tinh toan.
 * Thuc hien warm-up truoc khi do.
 * Kiem tra ket qua sau khi ket thuc do.
 */
static double measure(int mode,
                      size_t n,
                      const double *a,
                      const double *b,
                      int p,
                      long double ref) {

    double values[BATCH];

    /* Warm-up */
    if (!valid(compute(mode, n, a, b, p), ref)) {
        return NAN;
    }

    /* Bat dau do thoi gian */
    double start = omp_get_wtime();

    for (int i = 0; i < BATCH; ++i) {

        values[i] = compute(mode, n, a, b, p);
    }

    /* Ket thuc do thoi gian */
    double elapsed = omp_get_wtime() - start;

    /* Kiem chung ket qua */
    for (int i = 0; i < BATCH; ++i) {

        if (!valid(values[i], ref)) {
            return NAN;
        }
    }

    return elapsed / BATCH;
}

/*
 * Measure initialization, computation,
 * result output and total execution time.
 */
static int run_scopes(size_t n,
                      int p,
                      long double ref,
                      const char *names[],
                      const char *path, int full) {

    FILE *out = fopen(path, "wx");

    if (!out) {
        perror(path);
        return 2;
    }

    if (fprintf(out, "run\tmethod\tthreads\tresult\n") < 0 ||
        fflush(out)) {
        fclose(out);
        return 2;
    }

    puts("run\tmethod\tp\tinit_ms\tfirst_ms\tio_ms\ttotal_ms\twarm_ms");

    /* Full benchmark configuration */
    const int teams[] = {1, 2, 4, 6, 8, 12};

    enum {
        NT = sizeof teams / sizeof teams[0]
    };

    typedef struct {
        int mode;
        int threads;
    } Job;

    /* One sequential baseline per data size */
    Job jobs[1 + (METHODS - 1) * NT] = {
        {SEQ, 1}
    };

    int count = 1;

    /* Build execution configurations */
    for (int j = 0; j < (full ? NT : 1); ++j) {

        int t = full ? teams[j] : p;

        int actual = 0;

        #pragma omp parallel num_threads(t)
        {
            #pragma omp single
            actual = omp_get_num_threads();
        }

        if (actual != t) {

            fprintf(stderr,
                    "Requested %d threads, got %d\n",
                    t, actual);

            fclose(out);
            return 2;
        }

        for (int m = STATIC; m <= GUIDED; ++m) {

            jobs[count++] = (Job){m, t};
        }
    }

    /* Independent seed for execution order */
    unsigned state = 42;

    for (int r = 0; r < RUNS; ++r) {

        if (full) {

            fprintf(stderr,
                    "N=%zu | round %d/%d\n",
                    n, r + 1, RUNS);

            /* Shuffle execution order */
            for (int i = count - 1; i > 0; --i) {

                state = 1664525u * state + 1013904223u;

                int j = state % (i + 1);

                Job tmp = jobs[i];
                jobs[i] = jobs[j];
                jobs[j] = tmp;
            }
        }

        for (int k = 0; k < count; ++k) {

            Job job = jobs[
                full ? k : (r + k) % count
            ];

            int m = job.mode;
            int team = job.threads;

            /* PHASE 1: Initialization */
            double t0 = omp_get_wtime();

            double *a = malloc(n * sizeof *a);
            double *b = malloc(n * sizeof *b);

            if (!a || !b) {

                free(a);
                free(b);
                fclose(out);

                fprintf(stderr, "Allocation failed\n");

                return 2;
            }

            srand(42);
            generate_vectors(n, a, b);

            double t1 = omp_get_wtime();

            /* PHASE 2: Computation */
            double result = compute(m, n, a, b, team);

            double t2 = omp_get_wtime();

            /* PHASE 3: Output */
            int written = fprintf(
                out,
                "%d\t%s\t%d\t%.17g\n",
                r + 1,
                names[m],
                team,
                result
            );

            int flushed = fflush(out);

            double t3 = omp_get_wtime();

            /* Independent warmed-up measurement */
            double warm = measure(
                m, n, a, b, team, ref
            );

            free(a);
            free(b);

            /* Validate computation and timing */
            if (written < 0 ||
                flushed ||
                !valid(result, ref) ||
                !isfinite(warm) ||
                warm <= 0 ||
                t2 <= t1) {

                fprintf(stderr,
                        "FAIL: %s, run %d\n",
                        names[m], r + 1);

                fclose(out);

                return 1;
            }

            /* Convert seconds to milliseconds */
            double init_ms  = 1000.0 * (t1 - t0);
            double first_ms = 1000.0 * (t2 - t1);
            double io_ms    = 1000.0 * (t3 - t2);
            double total_ms = 1000.0 * (t3 - t0);
            double warm_ms  = 1000.0 * warm;

            printf("%d\t%s\t%d\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\n",
                   r + 1,
                   names[m],
                   team,
                   init_ms,
                   first_ms,
                   io_ms,
                   total_ms,
                   warm_ms);
        }
    }

    return fclose(out) == 0 ? 0 : 2;
}

int main(int argc, char **argv) {

    size_t n = 1000000;

    int full = argc == 4 && strcmp(argv[1], "--full") == 0;

    if (full) {
        if (!strcmp(argv[2], "10000"))
            n = 10000;
        else if (!strcmp(argv[2], "10000000"))
            n = 10000000;
        else if (strcmp(argv[2], "1000000"))
            return 2;
    }
    const int p = 4;

    const char *names[] = {
        "Sequential",
        "Static",
        "SIMD",
        "Dynamic",
        "Guided"
    };

    omp_set_dynamic(0);

    /* Kiem tra so luong OpenMP */
    int actual = 0;

    #pragma omp parallel num_threads(p)
    {
        #pragma omp single
        actual = omp_get_num_threads();
    }

    if (actual != p) {

        fprintf(stderr,
                "Requested %d threads, got %d\n",
                p, actual);

        return 2;
    }

    /* Cap phat bo nho */
    double *a = malloc(n * sizeof *a);
    double *b = malloc(n * sizeof *b);

    if (!a || !b) {

        free(a);
        free(b);

        fprintf(stderr, "Allocation failed\n");

        return 2;
    }

    /* Khoi tao du lieu */
    srand(42);
    generate_vectors(n, a, b);

    /* Tinh gia tri tham chieu */
    long double ref = 0;

    for (size_t i = 0; i < n; ++i) {

        ref += (long double)a[i] * b[i];
    }

    /* Detailed timing mode */
    if (argc != 1) {

        free(a);
        free(b);

        if (full)
            return run_scopes(n, p, ref, names, argv[3], 1);

        if (argc == 3 &&
            strcmp(argv[1], "--scopes") == 0) {

            return run_scopes(
                n, p, ref, names, argv[2], 0
            );
        }

        fprintf(stderr,
                "Usage: a1 [--scopes FILE | --full N FILE]\n");

        return 2;
    }

    printf("===============================================================\n");
    printf("             A1 - DOT PRODUCT BENCHMARK\n");
    printf("===============================================================\n");

    printf("Vector size       : %zu\n", n);
    printf("Data type         : double\n");
    printf("Available CPUs    : %d\n", omp_get_num_procs());
    printf("Sequential threads: 1\n");
    printf("OpenMP threads    : %d\n", actual);
    printf("SIMD support      : %s\n", simd_name());
    printf("Random seed       : 42\n");
    printf("Repeats           : %d\n", RUNS);
    printf("Batch size        : %d\n", BATCH);
    printf("Dynamic chunk     : %d\n", A1_CHUNK);
    printf("Guided min chunk  : %d\n", A1_CHUNK);
    printf("Reference result  : %.10Lf\n", ref);

    printf("===============================================================\n");
    printf("               COMPUTATION TIME (ms)\n");
    printf("===============================================================\n");

    printf("Run  Sequential      Static        SIMD     Dynamic      Guided\n");

    /* Bat dau benchmark */
    for (int r = 0; r < RUNS; ++r) {

        double ms[METHODS];

        for (int k = 0; k < METHODS; ++k) {

            /* Luan phien thu tu thuc thi */
            int mode = (r + k) % METHODS;

            double t = measure(
                mode, n, a, b, p, ref
            );

            if (!isfinite(t) || t <= 0) {

                fprintf(stderr,
                        "Invalid result or time: %s, run %d\n",
                        names[mode], r + 1);

                free(a);
                free(b);

                return 1;
            }

            /* Chuyen tu giay sang mili giay */
            ms[mode] = 1000.0 * t;
        }

        printf("%3d", r + 1);

        for (int m = 0; m < METHODS; ++m) {

            printf("%12.6f", ms[m]);
        }

        putchar('\n');
    }

    /* Giai phong bo nho */
    free(a);
    free(b);

    printf("===============================================================\n");

    printf("Total measurements : %d\n", RUNS * METHODS);
    printf("Result validation  : PASS\n");
    printf("Benchmark status   : COMPLETED\n");

    printf("===============================================================\n");

    return 0;
}
