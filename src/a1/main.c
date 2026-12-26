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

int main(void) {

    const size_t n = 1000000;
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
