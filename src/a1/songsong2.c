#include <omp.h>
#include "songsong2.h"

/* Vector SIMD 256 bit gom 4 so double */
typedef double vec4d __attribute__((vector_size(32), aligned(8), may_alias));

/* Kiem tra kha nang ho tro AVX2 va FMA */
static int has_avx2_fma(void) {
    return __builtin_cpu_supports("avx2") && __builtin_cpu_supports("fma");
}

const char *simd_name(void) {
    return has_avx2_fma() ? "AVX2 (4 doubles)" : "OpenMP SIMD";
}

/* Tinh tich vo huong tren mot doan vector */
__attribute__((target("avx2,fma"), noinline))
static double dot_avx2(size_t n, const double *a, const double *b) {
    vec4d acc = {0, 0, 0, 0};
    size_t i = 0;

    /* Xu ly 4 cap phan tu moi vong */
    for (; i + 4 <= n; i += 4) {
        vec4d x = *(const vec4d *)(a + i);
        vec4d y = *(const vec4d *)(b + i);
        acc += x * y;
    }

    /* Cong don cac thanh phan SIMD */
    double sum = acc[0] + acc[1] + acc[2] + acc[3];

    /* Xu ly toi da 3 phan tu du */
    for (; i < n; ++i) {
        sum += a[i] * b[i];
    }

    return sum;
}

/*
 * Ket hop OpenMP va SIMD.
 * OpenMP phan chia du lieu giua cac luong.
 * SIMD xu ly dong thoi nhieu phan tu.
 */
double dot_product_par_simd(size_t n, const double *a, const double *b, int p) {
    if (n == 0) return 0.0;

    if (p <= 0) p = omp_get_max_threads();

    double sum = 0.0;

    if (has_avx2_fma()) {

        #pragma omp parallel num_threads(p) reduction(+:sum)
        {
            size_t t = (size_t)omp_get_thread_num();
            size_t team = (size_t)omp_get_num_threads();

            /* Phan chia can bang du lieu */
            size_t q = n / team;
            size_t r = n % team;

            size_t start = t * q + (t < r ? t : r);
            size_t len = q + (t < r);

            /* Tinh tong cuc bo bang SIMD */
            sum += dot_avx2(len, a + start, b + start);
        }

    } else {

        /* Phuong an du phong OpenMP SIMD */
        #pragma omp parallel for simd num_threads(p) schedule(static) reduction(+:sum)
        for (size_t i = 0; i < n; ++i) {
            sum += a[i] * b[i];
        }
    }

    return sum;
}
