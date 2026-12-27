#include "bruteforce.h"
#include "bruteforce_omp.h"
#include "brute_force_simd.h"
#include "brute_force_shani.h"
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(int argc, char *argv[]) {
    /* Đầu vào: password a b num_threads. Thiếu thì dùng mặc định. */
    const char *password = (argc > 1) ? argv[1] : "fffff";
    int a           = (argc > 2) ? atoi(argv[2]) : 1;
    int b           = (argc > 3) ? atoi(argv[3]) : 3;
    int num_threads = (argc > 4) ? atoi(argv[4]) : 4;

    char f_seq[64], f_par[64], f_simd[64], f_shani[64];

    /* --- Tuần tự (baseline) --- 
    double t0 = omp_get_wtime();
    int ok_seq = brute_force_sequential(password, a, b, f_seq);
    double time_seq = omp_get_wtime() - t0;
*/
    /* --- OpenMP --- */
//    double t0 = omp_get_wtime();
//    int ok_par = brute_force_parallel(password, a, b, num_threads, f_par);
//    double time_par = omp_get_wtime() - t0;

    /* --- AVX2 8-way + OpenMP --- */
    double t0 = omp_get_wtime();
    int ok_simd = brute_force_simd(password, a, b, num_threads, f_simd);
    double time_simd = omp_get_wtime() - t0;

    /* --- SHA-NI + OpenMP --- */
    t0 = omp_get_wtime();
    int ok_shani = brute_force_shani(password, a, b, num_threads, f_shani);
    double time_shani = omp_get_wtime() - t0;

    printf("Khoang do dai: [%d, %d], so luong: %d\n", a, b, num_threads);
//    printf("Tuan tu        : %s | %.4f giay\n", ok_seq   ? f_seq   : "(khong thay)", time_seq);
//    printf("OpenMP         : %s | %.4f giay\n", ok_par   ? f_par   : "(khong thay)", time_par);
    printf("AVX2 + OpenMP  : %s | %.4f giay\n", ok_simd  ? f_simd  : "(khong thay)", time_simd);
    printf("SHA-NI + OpenMP: %s | %.4f giay\n", ok_shani ? f_shani : "(khong thay)", time_shani);
/*
    if (time_par   > 0.0) printf("Speedup OpenMP         : %.2fx\n", time_seq / time_par);
    if (time_simd  > 0.0) printf("Speedup AVX2+OpenMP    : %.2fx\n", time_seq / time_simd);
    if (time_shani > 0.0) printf("Speedup SHA-NI+OpenMP  : %.2fx\n", time_seq / time_shani);
*/
    return 0;
}
