#ifndef SHA256_SHANI_H
#define SHA256_SHANI_H

#include <stddef.h>
#include <stdint.h>

/*
 * SHA-256 tăng tốc bằng phần cứng SHA-NI (Intel SHA Extensions).
 * Băm MỘT thông điệp mỗi lần (khác AVX2 multi-buffer). Xử lý được độ dài
 * bất kỳ (tự padding, nhiều block).
 *
 *   sha256_shani_digest : ghi 32 byte digest thô vào out.
 *   sha256_shani        : ghi chuỗi hex 64 ký tự (kèm '\0') vào out_hex.
 */
void sha256_shani_digest(const char *text, size_t len, uint8_t out[32]);
void sha256_shani(const char *text, char out_hex[65]);

#endif /* SHA256_SHANI_H */
