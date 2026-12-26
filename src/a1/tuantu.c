#include "tuantu.h"

/*
 * Tich vo huong hai vector
 * Time complexity  : O(n)
 * Extra space      : O(1)
 */
double dot_product_seq(size_t n,
                       const double *a,
                       const double *b) {
    double sum = 0.0;

    for (size_t i = 0; i < n; i++) {
        sum += a[i] * b[i];
    }

    return sum;
}
