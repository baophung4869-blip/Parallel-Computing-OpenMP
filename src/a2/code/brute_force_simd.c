#include "brute_force_simd.h"
#include "sha256.h"
#include "sha256_avx2.h"
#include "mapping.h"
#include <stdint.h>
#include <string.h>
#include <omp.h>

#define SIMD_LANES 8

/* Chuyển 64 ký tự hex -> 8 từ 32-bit (big-endian) */
static void hex_to_words(const char *hex, uint32_t w[8]) {
    for (int i = 0; i < 8; i++) {
        uint32_t v = 0;
        for (int j = 0; j < 8; j++) {
            char ch = hex[i * 8 + j];
            int d = (ch >= '0' && ch <= '9') ? ch - '0' : (ch - 'a' + 10);
            v = (v << 4) | (uint32_t)d;
        }
        w[i] = v;
    }
}

int brute_force_simd(const char *password, int a, int b,
                     int num_threads, char *out_found) {
    char target_hex[65];
    sha256_hash(password, target_hex);          /* hash mục tiêu */
    uint32_t tw[8];
    hex_to_words(target_hex, tw);                /* digest mục tiêu dạng 8 từ */

    uint64_t N_total = total_candidates(a, b);
    long long batches = (long long)((N_total + SIMD_LANES - 1) / SIMD_LANES);

    int found = 0;

    #pragma omp parallel num_threads(num_threads) shared(found)
    {
        char buf[SIMD_LANES][64];
        const char *msgs[SIMD_LANES];
        size_t lens[SIMD_LANES];
        int valid[SIMD_LANES];
        uint32_t words[SIMD_LANES][8];

        #pragma omp for schedule(dynamic, 256)
        for (long long batch = 0; batch < batches; batch++) {
            if (found) continue;

            uint64_t base = (uint64_t)batch * SIMD_LANES;
            for (int k = 0; k < SIMD_LANES; k++) {
                uint64_t g = base + (uint64_t)k;
                msgs[k] = buf[k];
                if (g < N_total) {
                    int L = global_index_to_string(g, a, b, buf[k]);
                    lens[k] = (size_t)L;
                    valid[k] = 1;
                } else {
                    buf[k][0] = '\0';
                    lens[k] = 0;
                    valid[k] = 0;
                }
            }

            /* Băm 8 ứng viên, lấy digest dạng từ (không dựng hex) */
            sha256_avx2_8x_words(msgs, lens, words);

            for (int k = 0; k < SIMD_LANES; k++) {
                if (!valid[k]) continue;
                if (words[k][0] != tw[0]) continue;      /* lọc nhanh 1 từ */
                /* trùng từ đầu -> so khớp đầy đủ 8 từ */
                int eq = 1;
                for (int wi = 1; wi < 8; wi++)
                    if (words[k][wi] != tw[wi]) { eq = 0; break; }
                if (eq) {
                    #pragma omp critical
                    {
                        if (!found) {
                            strcpy(out_found, buf[k]);
                            found = 1;
                        }
                    }
                }
            }
        }
    }

    return found;
}
