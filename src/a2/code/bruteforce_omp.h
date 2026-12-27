#ifndef BRUTEFORCE_OMP_H
#define BRUTEFORCE_OMP_H

/*
 * Brute force CHẠY SONG SONG bằng OpenMP (gộp chỉ số toàn cục).
 *   password    : mật khẩu gốc chưa băm; hàm tự băm để lấy hash mục tiêu.
 *   a, b        : khoảng độ dài ứng viên cần duyệt (a <= b).
 *   num_threads : số luồng mong muốn.
 *   out_found   : bộ đệm do người gọi cấp, >= b + 1 byte; nhận mật khẩu
 *                 tìm được (kèm '\0').
 * Trả về 1 nếu tìm thấy (đã ghi vào out_found), 0 nếu duyệt hết mà không khớp.
 */
int brute_force_parallel(const char *password, int a, int b,
                         int num_threads, char *out_found);

#endif /* BRUTEFORCE_OMP_H */
