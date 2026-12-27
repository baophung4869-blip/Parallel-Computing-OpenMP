#ifndef SHA256_H
#define SHA256_H

/*
 * Băm một chuỗi C (kết thúc bằng '\0') bằng SHA-256.
 *   text    : chuỗi đầu vào.
 *   out_hex : bộ đệm do người gọi cấp, >= 65 byte; nhận chuỗi hex
 *             64 ký tự (kèm '\0' kết thúc).
 */
void sha256_hash(const char *text, char out_hex[65]);

#endif /* SHA256_H */
