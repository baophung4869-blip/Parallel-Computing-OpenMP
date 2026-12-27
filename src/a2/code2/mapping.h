#ifndef MAPPING_H
#define MAPPING_H

#include <stdint.h>

/* Charset dùng chung: chữ thường + chữ hoa + chữ số + ký tự đặc biệt */
extern const char CHARSET[];

/* Trả về B = kích thước charset (cơ số của phép ánh xạ) */
int charset_size(void);

/*
 * Ánh xạ chỉ số (cục bộ) -> chuỗi: biểu diễn idx theo cơ số B trên CHARSET.
 *   idx    : chỉ số ứng viên (0 .. B^length - 1).
 *   length : độ dài chuỗi cần sinh.
 *   out    : bộ đệm do người gọi cấp, >= length + 1 byte; nhận chuỗi (kèm '\0').
 */
void index_to_string(uint64_t idx, int length, char *out);

/*
 * Tổng số ứng viên trên dải gộp mọi độ dài: N = B^a + B^(a+1) + ... + B^b.
 */
uint64_t total_candidates(int a, int b);

/*
 * Ánh xạ CHỈ SỐ TOÀN CỤC -> (độ dài, chuỗi) trên dải gộp [a, b].
 * Toàn bộ không gian các độ dài a..b được đánh chỉ số liên tục thành một dải:
 * các chuỗi độ dài a trước (0 .. B^a-1), rồi độ dài a+1, ... tới độ dài b.
 *   gidx : chỉ số toàn cục trong [0, total_candidates(a, b)).
 *   a, b : khoảng độ dài.
 *   out  : bộ đệm >= b + 1 byte; nhận chuỗi kết quả (kèm '\0').
 * Trả về độ dài L của chuỗi sinh ra, hoặc -1 nếu gidx ngoài dải.
 */
int global_index_to_string(uint64_t gidx, int a, int b, char *out);

#endif /* MAPPING_H */
