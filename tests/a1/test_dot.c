#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

#include "gen.h"
#include "tuantu.h"
#include "songsong.h"
#include "songsong2.h"
#include "schedules.h"

#define COUNT(x) (sizeof(x) / sizeof((x)[0]))

/*
 * Kiem tra ket qua tinh toan voi gia tri tham chieu
 * co do chinh xac cao hon.
 */
static int check(const char *name,
                 int p,
                 double value,
                 long double ref) {

    long double err = fabsl((long double)value - ref);

    long double tolerance =
        1e-10L * (1 + fabsl(ref));

    int ok = isfinite(value) && err <= tolerance;

    printf("%-12s p=%2d  abs_error=%.3Le  %s\n",
           name, p, err, ok ? "PASS" : "FAIL");

    return ok;
}

int main(void) {

    /* Ba kich thuoc du lieu chinh thuc */
    const size_t sizes[] = {
        10000,
        1000000,
        10000000
    };

    /* Cac cau hinh so luong */
    const int threads[] = {
        1, 2, 4, 6, 8, 12
    };

    size_t passed = 0;

    const size_t total =
        COUNT(sizes) * (1 + 4 * COUNT(threads));

    omp_set_dynamic(0);

    printf("====================================================\n");
    printf("          A1 - INTEGRATED CORRECTNESS TEST\n");
    printf("====================================================\n");

    printf("Available CPUs    : %d\n", omp_get_num_procs());
    printf("SIMD support      : %s\n", simd_name());
    printf("Data type         : double\n");
    printf("Reference type    : long double\n");
    printf("Random seed       : 42\n");
    printf("Vector sizes      : %zu\n", COUNT(sizes));
    printf("Thread settings   : %zu\n", COUNT(threads));
    printf("Total checks      : %zu\n", total);

    printf("====================================================\n");

    /* Kiem tra kha nang tao cac nhom luong */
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

            return 2;
        }
    }

    /* Kiem thu theo tung kich thuoc vector */
    for (size_t k = 0; k < COUNT(sizes); ++k) {

        size_t n = sizes[k];

        /* Cap phat bo nho dong */
        double *a = malloc(n * sizeof *a);
        double *b = malloc(n * sizeof *b);

        if (!a || !b) {

            free(a);
            free(b);

            fprintf(stderr,
                    "Allocation failed for N=%zu\n", n);

            return 2;
        }

        /* Sinh cung du lieu dau vao */
        srand(42);
        generate_vectors(n, a, b);

        /* Tinh gia tri tham chieu */
        long double ref = 0.0L;

        for (size_t i = 0; i < n; ++i) {
            ref += (long double)a[i] * b[i];
        }

        printf("\n====================================================\n");
        printf("VECTOR SIZE : %zu\n", n);

        printf("Memory      : %.2f MiB\n",
               2.0 * n * sizeof(double) / (1024.0 * 1024.0));

        printf("Reference   : %.10Lf\n", ref);
        printf("====================================================\n");

        /* Phien ban tuan tu */
        passed += check(
            "Sequential",
            1,
            dot_product_seq(n, a, b),
            ref
        );

        /* Cac phien ban song song */
        for (size_t j = 0; j < COUNT(threads); ++j) {

            int p = threads[j];

            printf("\n----- THREADS: %d -----\n", p);

            /* OpenMP Static */
            passed += check(
                "Static",
                p,
                dot_product_par(n, a, b, p),
                ref
            );

            /* OpenMP + SIMD */
            passed += check(
                "SIMD",
                p,
                dot_product_par_simd(n, a, b, p),
                ref
            );

            /* OpenMP Dynamic */
            passed += check(
                "Dynamic",
                p,
                other_schedule(n, a, b, p, DYNAMIC),
                ref
            );

            /* OpenMP Guided */
            passed += check(
                "Guided",
                p,
                other_schedule(n, a, b, p, GUIDED),
                ref
            );
        }

        /* Giai phong bo nho */
        free(a);
        free(b);
    }

    /* Tong hop ket qua */
    printf("\n====================================================\n");
    printf("                   TEST SUMMARY\n");
    printf("====================================================\n");

    printf("Total checks  : %zu\n", total);
    printf("Passed        : %zu\n", passed);
    printf("Failed        : %zu\n", total - passed);

    printf("Success rate  : %.2f%%\n",
           100.0 * passed / total);

    printf("Overall       : %s\n",
           passed == total ? "PASS" : "FAIL");

    printf("====================================================\n");

    return passed == total ? EXIT_SUCCESS : EXIT_FAILURE;
}
