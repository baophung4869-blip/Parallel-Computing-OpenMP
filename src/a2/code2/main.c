#include "bruteforce.h"
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(int argc, char *argv[]) {
    /* Đầu vào: password a b num_threads. Thiếu thì dùng mặc định. */
    const char *password = (argc > 1) ? argv[1] : "aaa";
    int a           = (argc > 2) ? atoi(argv[2]) : 1;
    int b           = (argc > 3) ? atoi(argv[3]) : 3;

    char f_seq[64];

    // --- Tuần tự (baseline) --- 
    double t0 = omp_get_wtime();
    int ok_seq = brute_force_sequential(password, a, b, f_seq);
    double time_seq = omp_get_wtime() - t0;


    printf("Khoang do dai: [%d, %d], so luong: %d\n", a, b);
    printf("Tuan tu        : %s | %.4f giay\n", ok_seq   ? f_seq   : "(khong thay)", time_seq);

    return 0;
}
