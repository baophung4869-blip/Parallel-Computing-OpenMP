#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>
#include "gen.h"
#include "tuantu.h"
#include "songsong.h"

int main(void) {
    static double a[10003], b[10003];

    const size_t sizes[] = {0, 1, 3, 7, 10000, 10003};
    const int threads[] = {1, 2, 4, 8};

    int passed = 0, total = 0;

    omp_set_dynamic(0);

    srand(42);
    generate_vectors(10003, a, b);

    a[0] = 1; a[1] = 2; a[2] = 3;
    b[0] = 4; b[1] = 5; b[2] = 6;

    printf("========================================\n");
    printf("       OPENMP STATIC TEST\n");
    printf("========================================\n");
    printf("Available CPUs : %d\n", omp_get_num_procs());
    printf("Scheduling     : Static\n");
    printf("Reduction      : Addition\n");
    printf("========================================\n\n");

    for (size_t k = 0; k < sizeof sizes / sizeof sizes[0]; ++k) {
        size_t n = sizes[k];

        double seq = dot_product_seq(n, a, b);

        if (n == 3 && seq != 32.0) {
            return 1;
        }

        for (size_t j = 0; j < sizeof threads / sizeof threads[0]; ++j) {
            int p = threads[j];

            double par = dot_product_par(n, a, b, p);

            double err = fabs(par - seq);

            int ok = isfinite(par) &&
                     err <= 1e-10 * (1 + fabs(seq));

            printf("N=%5zu  p=%d  error=%.3e  %s\n",
                   n, p, err, ok ? "PASS" : "FAIL");

            passed += ok;
            ++total;
        }
    }

    printf("\n========================================\n");
    printf("Passed %d/%d checks\n", passed, total);
    printf("========================================\n");

    return passed == total ? 0 : 1;
}
