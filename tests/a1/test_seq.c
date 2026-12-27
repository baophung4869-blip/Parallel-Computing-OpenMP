#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "tuantu.h"
#include "gen.h"

#define N 10000
#define SEED 42
#define EPSILON 1e-10

static int passed = 0;
static int total = 0;

static void check_result(const char *name,
                         double actual,
                         long double expected) {
    total++;

    long double error = fabsl(actual - expected);
    long double tolerance = EPSILON * (1.0L + fabsl(expected));

    int ok = isfinite(actual) && error <= tolerance;

    printf("%-22s : %s\n", name, ok ? "PASS" : "FAIL");
    printf("  Expected : %.10Lf\n", expected);
    printf("  Actual   : %.10f\n", actual);
    printf("  Error    : %.3Le\n\n", error);

    if (ok) {
        passed++;
    }
}

int main(void) {
    printf("====================================\n");
    printf("      SEQUENTIAL DOT PRODUCT TEST   \n");
    printf("====================================\n\n");

    /* Test 1: Vector co ket qua biet truoc */
    double a1[] = {1, 2, 3};
    double b1[] = {4, 5, 6};

    check_result("Test 1 - Basic",
                 dot_product_seq(3, a1, b1), 32.0L);

    /* Test 2: Vector khong */
    double a2[] = {0, 0, 0};

    check_result("Test 2 - Zero vector",
                 dot_product_seq(3, a2, b1), 0.0L);

    /* Test 3: Phan tu am */
    double a3[] = {-1, 2, -3};

    check_result("Test 3 - Negative",
                 dot_product_seq(3, a3, b1), -12.0L);

    /* Test 4: So thuc */
    double a4[] = {0.5, 1.5, 2.5};
    double b4[] = {2.0, 4.0, 6.0};

    check_result("Test 4 - Decimal",
                 dot_product_seq(3, a4, b4), 22.0L);

    /* Test 5: Vector rong */
    check_result("Test 5 - Empty",
                 dot_product_seq(0, a1, b1), 0.0L);

    /* Test 6: Du lieu ngau nhien */
    static double a[N];
    static double b[N];

    srand(SEED);
    generate_vectors(N, a, b);

    long double reference = 0.0L;

    for (size_t i = 0; i < N; i++) {
        reference += (long double)a[i] * b[i];
    }

    check_result("Test 6 - Random",
                 dot_product_seq(N, a, b), reference);

    printf("====================================\n");
    printf("Total tests : %d\n", total);
    printf("Passed      : %d\n", passed);
    printf("Failed      : %d\n", total - passed);
    printf("Result      : %s\n",
           passed == total ? "PASS" : "FAIL");
    printf("====================================\n");

    return passed == total ? EXIT_SUCCESS : EXIT_FAILURE;
}
