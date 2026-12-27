#ifndef SHA256_AVX2_H
#define SHA256_AVX2_H

#include <stddef.h>
#include <stdint.h>

/*
 * Băm 8 THÔNG ĐIỆP CÙNG LÚC bằng AVX2 (multi-buffer, 8 lane song song).
 * Mỗi thông điệp phải gọn trong 1 block (độ dài <= 55 byte). Mỗi lane tự
 * padding theo độ dài riêng, nên các lane có thể khác độ dài miễn <= 55.
 *
 *   msgs    : mảng 8 con trỏ tới 8 thông điệp.
 *   lens    : mảng 8 độ dài (byte) tương ứng, mỗi cái <= 55.
 *
 * sha256_avx2_8x       : out_hex[i] nhận hash hex 64 ký tự (kèm '\0').
 * sha256_avx2_8x_words : out[i] nhận 8 từ digest (out[i][0] = h0, ...) dạng
 *                        uint32 host — dùng để so khớp thẳng trên thanh ghi,
 *                        tránh dựng hex trừ khi thực sự tìm thấy.
 */
void sha256_avx2_8x(const char *const msgs[8], const size_t lens[8],
                    char out_hex[8][65]);
void sha256_avx2_8x_words(const char *const msgs[8], const size_t lens[8],
                          uint32_t out[8][8]);

#endif /* SHA256_AVX2_H */
