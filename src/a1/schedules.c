#include <math.h>
#include <omp.h>
#include "schedules.h"

/*
 * Parallel dot product with scheduling strategies.
 *
 * n    : Vector length
 * a, b : Input vectors
 * p    : Number of threads
 * mode : DYNAMIC or GUIDED
 */
double other_schedule(size_t n,
                      const double *a,
                      const double *b,
                      int p,
                      int mode) {

    double sum = 0.0;

    if (p <= 0) {
        p = omp_get_max_threads();
    }

    if (mode == DYNAMIC) {

        /*
         * Dynamic Scheduling
         * Moi luong sau khi hoan thanh cong viec
         * se nhan tiep mot nhom phan tu.
         */
        #pragma omp parallel for num_threads(p) schedule(dynamic, A1_CHUNK) reduction(+:sum)
        for (size_t i = 0; i < n; ++i) {
            sum += a[i] * b[i];
        }

    } else if (mode == GUIDED) {

        /*
         * Guided Scheduling
         * Kich thuoc nhom cong viec giam dan.
         * Nhom cuoi co the nho hon A1_CHUNK.
         */
        #pragma omp parallel for num_threads(p) schedule(guided, A1_CHUNK) reduction(+:sum)
        for (size_t i = 0; i < n; ++i) {
            sum += a[i] * b[i];
        }

    } else {

        /* Chien luoc lap lich khong hop le */
        return NAN;
    }

    return sum;
}
