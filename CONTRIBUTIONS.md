# Phân công lập trình nhóm hai người

| Người phụ trách | Nhánh | Issue | Người kiểm tra |
|---|---|---|---|
| Phùng Ngọc Bảo | feature/a1 | [#3 Tích vô hướng](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues/3) | Dương |
| Phùng Ngọc Bảo | feature/experiments | [#1 Thống kê](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues/1) | Dương |
| Nguyễn Long Dương | feature/a2-validation | [#2 Kiểm chứng A2 và biểu đồ](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues/2) | Bảo |

## Phân công lập trình
Các đường dẫn dưới đây là đầu ra dự kiến. Mỗi người tự commit mã và kiểm thử bằng tài khoản riêng.

| Người viết | Tệp | Điều kiện nghiệm thu |
|---|---|---|
| Bảo | src/a1/dot_seq.c, src/a1/dot_omp.c, src/a1/main.c | Hai bản dùng cùng đầu vào, mẫu tests/a1.txt cho kết quả 32 |
| Bảo | tests/a1/test_dot.c, scripts/build_a1.sh, scripts/run_a1.sh | Kiểm tra vector 0, số âm, độ dài không chia hết cho số luồng và sai số số thực |
| Bảo | scripts/summary.py, tests/test_summary.py | Mở rộng kiểm thử số liệu, xuất thống kê theo cấu hình |
| Dương | src/a2/verify_seq.c, src/a2/verify_omp.c | Kiểm tra tính đúng đắn SHA-256 trên bộ mẫu công khai cố định có sẵn thông điệp và kết quả chuẩn. Hai bản phải trả cùng trạng thái cho từng mẫu |
| Dương | tests/a2/test_verify.c, scripts/build_a2.sh, scripts/run_a2.sh | Có mẫu chuẩn, mẫu cố ý sai và dữ liệu lỗi. Ghi số mẫu đạt, sai, bị từ chối |
| Dương | scripts/plot.py, tests/test_plot.py | Đọc JSON thống kê, kiểm tra nhãn và đơn vị, xuất biểu đồ không tự điền số liệu thiếu |

Bảo bàn giao JSON mẫu cho Dương để kiểm tra script vẽ biểu đồ. Dương kiểm tra lại bản A1 từ clone mới. Bảo chạy lại kiểm thử A2. Phần xác minh mẫu cố định chỉ kiểm tra hàm băm, chưa đáp ứng toàn bộ bài A2.

## Kế hoạch 14 ngày

- Ngày 1–2. Bảo thống nhất mẫu CSV, chuẩn bị A1 tuần tự và test nhỏ. Dương xác nhận nguồn mẫu kiểm thử và chuẩn bị test.
- Ngày 3–6. Bảo hoàn thiện A1 OpenMP và script chạy. Dương đối chiếu kết quả kiểm thử A2 và ghi giới hạn của số liệu.
- Ngày 7–10. Bảo tổng hợp các lần đo và biểu đồ. Dương kiểm tra lại đầu ra A1 và thống kê từ CSV. Bảo rà soát bảng kiểm thử A2.
- Ngày 11–14. Bảo kiểm tra script từ bản clone sạch. Dương chạy lại bộ test và kiểm tra biểu đồ. Hai người rà soát checklist, AI_USAGE và nhật ký.

## Quy tắc phối hợp

Bảo dùng feature/a1 và feature/experiments cho hai đầu việc riêng. Dương dùng feature/a2-validation. Mỗi người review PR của người còn lại. Một số đường dẫn trên là sản phẩm dự kiến.

## Nhật ký thực tế

| Ngày | Họ tên, MSSV | PR hoặc commit | Tệp và công việc đã làm | Cách kiểm chứng |
|---|---|---|---|---|
