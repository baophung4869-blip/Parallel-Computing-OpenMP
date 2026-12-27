#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gen.h"
#include "tuantu.h"
#include "songsong.h"
#include "songsong2.h"

#define COUNT(a) (sizeof(a) / sizeof((a)[0]))
#define N 10003

/* Kiem tra sai so cho phep */
static int close_to(double x, long double ref) {
    return isfinite(x) &&
           fabsl(x - ref) <= 1e-10L * (1 + fabsl(ref));
}

int main(void) {

    const size_t sizes[] = {
        0, 1, 3, 4, 5, 6,
        7, 31, 32, 33, 10000, 10003
    };

    const int threads[] = {1, 2, 4, 8};

    _Alignas(32) static double x[N+1], y[N+1];

    static double a0[N], b0[N];

    /* Kiem tra dia chi khong can chinh 32 byte */
    double *a = x + 1;
    double *b = y + 1;

    size_t passed = 0;
    size_t total = COUNT(sizes) * COUNT(threads);

    omp_set_dynamic(0);

    srand(42);
    generate_vectors(N, a, b);

    /* Du lieu co ket qua biet truoc */
    a[0] = 1;
    a[1] = 2;
    a[2] = 3;

    b[0] = 4;
    b[1] = 5;
    b[2] = 6;

    /* Bo sung phan tu am */
    for (size_t i = 3; i < N; i += 3) {
        a[i] = -a[i];
    }

    memcpy(a0, a, sizeof a0);
    memcpy(b0, b, sizeof b0);

    printf("============================================\n");
    printf("          OPENMP + SIMD TEST\n");
    printf("============================================\n");

    printf("SIMD path      : %s\n", simd_name());
    printf("Available CPUs : %d\n", omp_get_num_procs());
    printf("Configurations : %zu\n", total);
    printf("Seed           : 42\n");

    printf("============================================\n\n");

    for (size_t j = 0; j < COUNT(threads); ++j) {

        int p = threads[j];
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
            return 1;
        }

        printf("===== THREADS: %d =====\n", p);

        for (size_t k = 0; k < COUNT(sizes); ++k) {

            size_t n = sizes[k];

            long double ref = 0;

            for (size_t i = 0; i < n; ++i) {
                ref += (long double)a0[i] * b0[i];
            }

            double seq = dot_product_seq(n, a, b);

            double par = dot_product_par(n, a, b, p);

            double simd = dot_product_par_simd(n, a, b, p);

            int ok = (n != 3 || ref == 32.0L)
                     && close_to(seq, ref)
                     && close_to(par, ref)
                     && close_to(simd, ref);

            printf("N=%5zu p=%d SIMD error=%.3Le %s\n",
                   n, p, fabsl(simd - ref),
                   ok ? "PASS" : "FAIL");

            passed += ok;
        }

        printf("\n");
    }

    /* Kiem tra du lieu dau vao khong bi thay doi */
    int same = !memcmp(a, a0, sizeof a0)
            && !memcmp(b, b0, sizeof b0);

    printf("============================================\n");
    printf("              TEST SUMMARY\n");
    printf("============================================\n");

    printf("Total checks     : %zu\n", total);
    printf("Passed           : %zu\n", passed);
    printf("Failed           : %zu\n", total - passed);

    printf("Inputs unchanged : %s\n",
           same ? "PASS" : "FAIL");

    printf("Overall result   : %s\n",
           (same && passed == total) ? "PASS" : "FAIL");

    printf("============================================\n");

    return (same && passed == total) ? 0 : 1;
}
