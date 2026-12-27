#include "brute_force_shani.h"
#include "sha256_shani.h"
#include "mapping.h"
#include <stdint.h>
#include <string.h>
#include <omp.h>

int brute_force_shani(const char *password, int a, int b,
                      int num_threads, char *out_found) {
    uint8_t target[32];
    sha256_shani_digest(password, strlen(password), target);   /* digest mục tiêu */

    uint64_t N_total = total_candidates(a, b);
    int found = 0;

    #pragma omp parallel num_threads(num_threads) shared(found)
    {
        char candidate[64];                 /* riêng mỗi luồng */
        uint8_t dig[32];

        #pragma omp for schedule(dynamic, 1024)
        for (long long idx = 0; idx < (long long)N_total; idx++) {
            if (found) continue;

            int L = global_index_to_string((uint64_t)idx, a, b, candidate);
            sha256_shani_digest(candidate, (size_t)L, dig);

            if (memcmp(dig, target, 32) == 0) {
                #pragma omp critical
                {
                    if (!found) {
                        strcpy(out_found, candidate);
                        found = 1;
                    }
                }
            }
        }
    }

    return found;
}
