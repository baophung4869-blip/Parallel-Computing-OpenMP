#ifndef BRUTE_FORCE_SIMD_H
#define BRUTE_FORCE_SIMD_H

/*
 * Brute force ĐA TẦNG: OpenMP (nhiều luồng) + AVX2 (8 ứng viên/lần trong
 * mỗi luồng). Dùng cách gộp chỉ số toàn cục như bản OpenMP.
 *   password    : mật khẩu gốc chưa băm; hàm tự băm để lấy hash mục tiêu.
 *   a, b        : khoảng độ dài ứng viên (a <= b, và b <= 55 do ràng buộc
 *                 1 block của bản SIMD).
 *   num_threads : số luồng OpenMP mong muốn.
 *   out_found   : bộ đệm >= b + 1 byte; nhận mật khẩu tìm được (kèm '\0').
 * Trả về 1 nếu tìm thấy (đã ghi vào out_found), 0 nếu không.
 */
int brute_force_simd(const char *password, int a, int b,
                     int num_threads, char *out_found);

#endif /* BRUTE_FORCE_SIMD_H */
