# Phân công theo tệp

Đây là kế hoạch. Chỉ ghi nhận đóng góp sau khi có thay đổi được kiểm tra và PR hoặc commit tương ứng. [Lộ trình xen kẽ hai bài](docs/30-moc.md) ghi việc cụ thể và tiêu chí hoàn thành từng mốc.

| Phụ trách | Tệp hoặc nhóm tệp | Đầu ra có thể kiểm tra |
|---|---|---|
| Bảo · [#3](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues/3) | src/a1/gen.c, gen.h, tests/a1/test_gen.c | Hai vector double, seed 42 do bộ đo đặt |
| Bảo | src/a1/tuantu.c, tuantu.h | Tích vô hướng tuần tự, kiểm tra mẫu bằng 32 |
| Bảo | src/a1/songsong.c, songsong.h | OpenMP Static và phép giảm tổng |
| Bảo | src/a1/songsong2.c, songsong2.h | SIMD, kiểm tra phần dư và ghi nhận đường chạy |
| Bảo | src/a1/schedules.c, schedules.h | Hai lịch Dynamic và Guided |
| Bảo | src/a1/main.c, scripts/build_a1.sh, tests/a1/test_dot.c | Chạy được từ bản clone sạch, kiểm tra sai số và xuất CSV |
| Dương · [#2](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues/2) | src/a2/integrity.py, tests/a2/test_integrity.py | Xác minh mẫu SHA-256 cố định bằng thư viện chuẩn |
| Dương · đề xuất | src/a2/diff.h, diff_seq.c, diff_omp.c | Kiểm đếm byte sai khác theo khối của hai tệp đã có |
| Dương · đề xuất | src/a2/diff_cuda.cu, scripts/build_a2.sh | So sánh dữ liệu trên GPU tùy chọn, phân biệt thời gian kernel và truyền dữ liệu |
| Dương · đề xuất | src/a2/main.py, tests/a2/test_blocks.py | Dữ liệu có lỗi biết trước, kiểm tra từng khối và xuất CSV |
| Bảo · [#1](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues/1) | scripts/environment.py, scripts/metrics.py, tests/test_metrics.py | Kiểm tra đủ cấu hình, median, min–max, speedup, efficiency |
| Dương | scripts/plot.py, tests/test_plot.py | Đồ thị và bảng HTML khớp CSV |
| Bảo và Dương | run.sh, scripts/run.py, results/ | Bảo ghép bộ đo, Dương chạy lại trên bản clone sạch |

## Bàn giao và kiểm tra chéo

- Bảo gửi Dương dữ liệu mẫu và kết quả A1 đã kiểm tra. Dương chạy lại test và đối chiếu bảng.
- Dương gửi Bảo mẫu kiểm chứng kèm đáp án. Bảo kiểm tra trường hợp hợp lệ và sai lệch.
- Chỉ thay đổi giao diện chung khi cả hai đã thống nhất. Không thay số liệu chạy trên máy khác vào dữ liệu máy nhóm.
- Trước khi gộp, từng người ghi nguồn mã nhóm, phần tự sửa, hỗ trợ AI và lệnh kiểm thử thật.

## Nhật ký thực tế

| Ngày | Người thực hiện | PR hoặc commit | Phần thay đổi | Bằng chứng kiểm thử |
|---|---|---|---|---|
