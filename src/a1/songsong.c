#include <omp.h>
#include "songsong.h"

/*
 * Parallel dot product using OpenMP.
 * Scheduling: Static
 * Reduction: Addition
 */
double dot_product_par(size_t n, const double *a, const double *b, int p) {
    if (p <= 0) p = omp_get_max_threads();

    double sum = 0.0;

    #pragma omp parallel for num_threads(p) schedule(static) reduction(+:sum)
    for (size_t i = 0; i < n; ++i) {
        sum += a[i] * b[i];
    }

    return sum;
}
