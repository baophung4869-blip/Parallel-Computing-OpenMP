#include <stdlib.h>
#include "gen.h"

/* Sinh so ngau nhien trong khoang [0.00, 10.00] */
static double random_value(void) {
    return (rand() % 1001) / 100.0;
}

/* Khoi tao hai vector dau vao */
void generate_vectors(size_t n, double *a, double *b) {
    for (size_t i = 0; i < n; i++) {
        a[i] = random_value();
        b[i] = random_value();
    }
}
