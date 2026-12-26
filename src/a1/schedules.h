#ifndef A1_SCHEDULES_H
#define A1_SCHEDULES_H

#include <stddef.h>

/* Kich thuoc chunk cho Dynamic va Guided */
#define A1_CHUNK 256

/* Cac phuong an thuc thi cua bai toan A1 */
enum {
    SEQ,
    STATIC,
    SIMD,
    DYNAMIC,
    GUIDED
};

/*
 * Tinh tich vo huong voi chien luoc lap lich
 * DYNAMIC hoac GUIDED.
 */
double other_schedule(size_t n,
                      const double *a,
                      const double *b,
                      int p,
                      int mode);

#endif
