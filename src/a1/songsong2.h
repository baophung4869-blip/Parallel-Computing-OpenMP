#ifndef SONGSONG2_H
#define SONGSONG2_H

#include <stddef.h>

/*
 * Tich vo huong song song ket hop SIMD.
 * Su dung AVX2 neu CPU ho tro AVX2 va FMA.
 */
double dot_product_par_simd(size_t n, const double *a, const double *b, int p);

/* Tra ve ten phuong an SIMD dang su dung */
const char *simd_name(void);

#endif
