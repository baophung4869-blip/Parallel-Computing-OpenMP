#include "bruteforce_omp.h"
#include "bruteforce.h"                          /* BF_MAX_LEN */
#include "sha256.h"
#include "mapping.h"
#include <stdint.h>
#include <string.h>
#include <omp.h>

int brute_force_parallel(const char *password, int a, int b,
                         int num_threads, char *out_found) {
    char target[65];
    sha256_hash(password, target);               /* hash mục tiêu */

    if (b > BF_MAX_LEN) b = BF_MAX_LEN;          /* chặn tràn bộ đệm */

    /* Tổng số trường hợp trên toàn dải gộp [a, b] */
    uint64_t N_total = total_candidates(a, b);

    int found = 0;                               /* cờ dừng sớm (chia sẻ) */

    /* Chia dải chỉ số toàn cục [0, N_total) cho num_threads luồng */
    #pragma omp parallel num_threads(num_threads) shared(found)
    {
        char candidate[BF_MAX_LEN + 1];          /* riêng mỗi luồng */
        char hash[65];

        #pragma omp for schedule(dynamic, 1024)
        for (long long idx = 0; idx < (long long)N_total; idx++) {
            if (found) continue;                 /* đã có luồng tìm thấy -> bỏ qua */

            /* Chỉ số toàn cục -> (độ dài, chuỗi) */
            global_index_to_string((uint64_t)idx, a, b, candidate);

            sha256_hash(candidate, hash);
            if (strcmp(hash, target) == 0) {     /* khớp hash mục tiêu */
                #pragma omp critical
                {
                    if (!found) {
                        strcpy(out_found, candidate);
                        found = 1;               /* báo các luồng khác dừng */
                    }
                }
            }
        }
    }

    return found;
}
