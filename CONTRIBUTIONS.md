# Phân công nhóm hai thành viên

Đây là kế hoạch. Mỗi người ghi công việc thực tế và liên kết PR vào nhật ký bên dưới.

| Thành viên | Công việc | Tệp phụ trách | Báo cáo |
|---|---|---|---|
| Phùng Ngọc Bảo | [A1](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues/3), PCAM, kiểm thử, build và chạy A1 | src/a1/, tests/a1.txt, tests/a1/, scripts/build_a1.sh, scripts/run_a1.sh | Chương 1, 3 |
| Phùng Ngọc Bảo | [Thực nghiệm](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues/1), thống kê, biểu đồ và ghép báo cáo | results/, scripts/summary.py, tests/test_summary.py, docs/environment.md | Chương 5 |
| Nguyễn Long Dương | [Kiểm chứng A2](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues/2), nguồn, tài liệu kỹ thuật, tổng hợp kết luận và slide | src/a2/, tests/a2/, docs/SOURCES.md, slides/ | Chương 2, 4, 6 |

## Kế hoạch 14 ngày

- Ngày 1–2. Bảo thống nhất mẫu CSV, chuẩn bị A1 tuần tự và test nhỏ. Dương xác nhận nguồn mẫu kiểm thử và viết cơ sở lý thuyết.
- Ngày 3–6. Bảo hoàn thiện A1 OpenMP và script chạy. Dương đối chiếu kết quả kiểm thử A2 và ghi giới hạn của số liệu.
- Ngày 7–10. Bảo tổng hợp các lần đo và biểu đồ. Dương kiểm tra lại đầu ra A1 và thống kê từ CSV. Bảo rà soát bảng kiểm thử A2.
- Ngày 11–14. Bảo ghép báo cáo. Dương viết kết luận, ghép slide và thử README trên bản clone sạch. Hai người rà soát checklist, AI_USAGE và nhật ký.

## Quy tắc phối hợp

Bảo dùng feature/a1 và feature/experiments cho hai đầu việc riêng. Dương dùng feature/a2-validation. Mỗi người review PR của người còn lại. Với docs/report.tex, chỉ sửa chương phụ trách và trao đổi trước khi sửa phần chung. Một số đường dẫn trên là sản phẩm dự kiến.

## Nhật ký thực tế

| Ngày | Họ tên, MSSV | PR hoặc commit | Tệp và công việc đã làm | Cách kiểm chứng |
|---|---|---|---|---|
