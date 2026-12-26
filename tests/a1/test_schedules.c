#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

#include "gen.h"
#include "songsong.h"
#include "schedules.h"

#define COUNT(x) (sizeof(x) / sizeof((x)[0]))
#define MAX_N 10003

int main(void) {

    const size_t sizes[] = {
        0, 1, 3, 7,
        255, 256, 257,
        2047, 2048, 2049,
        10000, 10003
    };

    const int threads[] = {1, 2, 4, 8};

    const char *names[] = {
        "Static",
        "Dynamic",
        "Guided"
    };

    size_t passed[3] = {0};

    static double a[MAX_N];
    static double b[MAX_N];

    omp_set_dynamic(0);

    srand(42);
    generate_vectors(MAX_N, a, b);

    /* Du lieu co ket qua biet truoc */
    a[0] = 1;
    a[1] = 2;
    a[2] = 3;

    b[0] = 4;
    b[1] = 5;
    b[2] = 6;

    printf("================================================\n");
    printf("        OPENMP SCHEDULING CORRECTNESS TEST\n");
    printf("================================================\n");

    printf("Available CPUs    : %d\n", omp_get_num_procs());
    printf("Static chunk      : Default\n");
    printf("Dynamic chunk     : %d\n", A1_CHUNK);
    printf("Guided min chunk  : %d\n", A1_CHUNK);
    printf("Vector sizes      : %zu\n", COUNT(sizes));
    printf("Thread settings   : %zu\n", COUNT(threads));
    printf("Seed              : 42\n");

    printf("================================================\n\n");

    for (size_t j = 0; j < COUNT(threads); ++j) {

        int p = threads[j];
        int actual = 0;

        /* Kiem tra kha nang tao dung so luong */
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

        printf("========== THREADS: %d ==========\n", p);

        for (size_t k = 0; k < COUNT(sizes); ++k) {

            size_t n = sizes[k];

            /* Tinh gia tri tham chieu */
            long double ref = 0.0L;

            for (size_t i = 0; i < n; ++i) {
                ref += (long double)a[i] * b[i];
            }

            if (n == 3 && ref != 32.0L) {
                return 1;
            }

            double result[3];

            /* Static Scheduling */
            result[0] = dot_product_par(n, a, b, p);

            /* Dynamic Scheduling */
            result[1] = other_schedule(
                n, a, b, p, DYNAMIC
            );

            /* Guided Scheduling */
            result[2] = other_schedule(
                n, a, b, p, GUIDED
            );

            printf("N=%5zu | ", n);

            for (size_t m = 0; m < COUNT(names); ++m) {

                long double err =
                    fabsl(result[m] - ref);

                long double tolerance =
                    1e-10L * (1 + fabsl(ref));

                int valid = isfinite(result[m])
                            && err <= tolerance;

                if (valid) {
                    ++passed[m];
                }

                printf("%s: %s | ",
                       names[m],
                       valid ? "PASS" : "FAIL");

                if (!valid) {
                    fprintf(stderr,
                            "\nFAIL %s N=%zu p=%d error=%.3Le\n",
                            names[m], n, p, err);
                }
            }

            printf("\n");
        }

        printf("\n");
    }

    /* Tong hop ket qua */
    size_t per_method = COUNT(sizes) * COUNT(threads);

    size_t total = per_method * COUNT(names);

    size_t ok = 0;

    printf("================================================\n");
    printf("                 TEST SUMMARY\n");
    printf("================================================\n");

    for (size_t m = 0; m < COUNT(names); ++m) {

        printf("%-12s : %zu/%zu\n",
               names[m], passed[m], per_method);

        ok += passed[m];
    }

    printf("------------------------------------------------\n");
    printf("Total checks : %zu\n", total);
    printf("Passed       : %zu\n", ok);
    printf("Failed       : %zu\n", total - ok);

    printf("Overall      : %s\n",
           ok == total ? "PASS" : "FAIL");

    printf("================================================\n");

    return ok == total ? EXIT_SUCCESS : EXIT_FAILURE;
}
