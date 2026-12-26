#include <stdio.h>
#include <stdlib.h>
#include "gen.h"

#define N 10000
#define SEED 42

int main(void) {
    static double a[N], b[N];
    static double a2[N], b2[N];

    srand(SEED);
    generate_vectors(N, a, b);

    srand(SEED);
    generate_vectors(N, a2, b2);

    printf("=================================\n");
    printf("       VECTOR GENERATOR TEST     \n");
    printf("=================================\n");

    printf("Vector size : %d\n", N);
    printf("Seed        : %d\n", SEED);
    printf("Data type   : double\n");
    printf("Range       : [0.00, 10.00]\n");

    printf("\nFirst 5 elements:\n");

    for (int i = 0; i < 5; i++) {
        printf("A[%d] = %.2f | B[%d] = %.2f\n",
               i, a[i], i, b[i]);
    }

    int range_ok = 1;
    int seed_ok = 1;

    for (int i = 0; i < N; i++) {
        if (!(a[i] >= 0.0 && a[i] <= 10.0 &&
              b[i] >= 0.0 && b[i] <= 10.0)) {
            range_ok = 0;
        }

        if (a[i] != a2[i] || b[i] != b2[i]) {
            seed_ok = 0;
        }
    }

    printf("\n========== TEST RESULTS =========\n");

    printf("Value range     : %s\n",
           range_ok ? "PASS" : "FAIL");

    printf("Reproducibility : %s\n",
           seed_ok ? "PASS" : "FAIL");

    printf("Overall result  : %s\n",
           (range_ok && seed_ok) ? "PASS" : "FAIL");

    printf("=================================\n");

    return (range_ok && seed_ok)
           ? EXIT_SUCCESS : EXIT_FAILURE;
}
