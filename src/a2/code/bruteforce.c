#include "bruteforce.h"
#include "sha256.h"
#include "mapping.h"
#include <stdint.h>
#include <string.h>

int brute_force_sequential(const char *password, int a, int b, char *out_found) {
    char target[65];
    sha256_hash(password, target);          /* hash mục tiêu */

    int B = charset_size();                 /* cơ số = kích thước charset */
    if (b > BF_MAX_LEN) b = BF_MAX_LEN;     /* chặn tràn bộ đệm */
    char candidate[BF_MAX_LEN + 1];         /* ứng viên hiện tại */
    char hash[65];

    /* Lặp theo từng độ dài L từ a đến b */
    for (int L = a; L <= b; L++) {
        /* Tổng số ứng viên độ dài L là B^L */
        uint64_t total = 1;
        for (int i = 0; i < L; i++) {
            total *= (uint64_t)B;
        }

        /* Duyệt tuần tự: mỗi idx -> một ứng viên qua index_to_string */
        for (uint64_t idx = 0; idx < total; idx++) {
            index_to_string(idx, L, candidate);

            sha256_hash(candidate, hash);
            if (strcmp(hash, target) == 0) {    /* khớp hash mục tiêu */
                memcpy(out_found, candidate, (size_t)L + 1);
                return 1;
            }
        }
    }

    return 0;   /* không tìm thấy trong khoảng [a, b] */
}
