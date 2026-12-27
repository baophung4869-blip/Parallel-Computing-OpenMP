#ifndef BRUTEFORCE_H
#define BRUTEFORCE_H

/* Độ dài ứng viên tối đa được hỗ trợ (dùng để cấp phát bộ đệm tĩnh). */
#define BF_MAX_LEN 32

/*
 * Brute force CHẠY TUẦN TỰ (baseline, chưa song song).
 *   password  : mật khẩu gốc chưa băm; hàm tự băm để lấy hash mục tiêu.
 *   a, b      : khoảng độ dài ứng viên cần duyệt (yêu cầu a <= b).
 *   out_found : bộ đệm do người gọi cấp, >= b + 1 byte; nhận mật khẩu
 *               tìm được (kèm '\0').
 * Trả về 1 nếu tìm thấy (đã ghi vào out_found), 0 nếu duyệt hết mà không khớp.
 */
int brute_force_sequential(const char *password, int a, int b, char *out_found);

#endif /* BRUTEFORCE_H */
