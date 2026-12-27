#ifndef BRUTE_FORCE_SHANI_H
#define BRUTE_FORCE_SHANI_H

/*
 * Brute force dùng SHA-NI: OpenMP chia dải chỉ số toàn cục cho nhiều luồng,
 * mỗi luồng băm từng ứng viên bằng phần cứng SHA Extensions (1 băm/lần).
 *   password    : mật khẩu gốc chưa băm; hàm tự băm để lấy digest mục tiêu.
 *   a, b        : khoảng độ dài ứng viên (a <= b).
 *   num_threads : số luồng OpenMP mong muốn.
 *   out_found   : bộ đệm >= b + 1 byte; nhận mật khẩu tìm được (kèm '\0').
 * Trả về 1 nếu tìm thấy (đã ghi vào out_found), 0 nếu không.
 */
int brute_force_shani(const char *password, int a, int b,
                      int num_threads, char *out_found);

#endif /* BRUTE_FORCE_SHANI_H */
