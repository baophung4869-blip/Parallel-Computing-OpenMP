# Phân công dự kiến và bằng chứng đóng góp
Cần bổ sung họ tên thành viên thứ ba và hai username GitHub. Các dòng dưới là kế hoạch, chưa phải xác nhận hoàn thành.

| Thành viên | Nhánh đề xuất | Sản phẩm chính | Kiểm tra chéo |
|---|---|---|---|
| Phùng Ngọc Bảo · baophung4869-blip | feature/experiments | Quy trình đo, môi trường, dữ liệu thô, thống kê, biểu đồ và chương 5 | Kiểm tra số liệu và đơn vị ở chương 4 |
| Nguyễn Long Dương · chờ username | feature/a2-validation | Phạm vi A2, kiểm chứng SHA-256 với mẫu công khai, tài liệu nguồn và giấy phép, chương 2 và 4 | Đối chiếu đầu ra A1 với test mẫu |
| Thành viên 3 · chờ tên và username | feature/a1 | A1 tuần tự và OpenMP, PCAM, kiểm thử, script build/chạy A1, chương 1 và 3 | Chạy lại script thống kê từ CSV |

## Mốc bàn giao đề xuất
- Ngày 1–2. Bảo thống nhất cột dữ liệu và ghi môi trường. Dương chốt bộ kiểm thử hợp lệ. TV3 bàn giao A1 tuần tự và test nhỏ.
- Ngày 3–6. Bảo kiểm tra thống kê. Dương nộp kết quả kiểm chứng và danh sách nguồn. TV3 bổ sung OpenMP, kiểm tra sai số và script chạy.
- Ngày 7–10. Bảo tổng hợp số liệu và biểu đồ. Dương rà lại tài liệu kỹ thuật. TV3 xác minh A1 trên ba kích thước. Cả nhóm kiểm tra các mục còn thiếu của đề.
- Ngày 11–14. Bảo ghép báo cáo và chương 6. Dương ghép slide, từng người viết slide phần mình. TV3 chạy lại README từ bản clone sạch. Cả ba xác nhận AI_USAGE và phần đóng góp thực tế.

## Nhật ký thực tế
Mỗi người tự thêm một dòng sau mỗi PR. Gắn liên kết đến commit của chính mình.

| Ngày | Họ tên, MSSV | PR / commit | Tệp và công việc đã làm | Cách kiểm chứng |
|---|---|---|---|---|

## Phạm vi chỉnh sửa và phối hợp

| Phụ trách | Tệp chính | Bàn giao cho |
|---|---|---|
| Bảo | scripts/summary.py, tests/test_summary.py, results/, docs/environment.md | TV3 kiểm tra thống kê từ dữ liệu nhỏ |
| Dương | src/a2/, tests/a2/, docs/SOURCES.md, slides/ | Bảo đối chiếu báo cáo và nguồn |
| TV3 | src/a1/, tests/a1.txt, tests/a1/, scripts/build_a1.sh và scripts/run_a1.sh | Dương kiểm tra đầu ra mẫu |

Bảng gồm cả đường dẫn dự kiến. Với docs/report.tex, mỗi người chỉ sửa chương phụ trách. README, tài liệu phân công, workflow và docs/module_interface.md là phần chung cần review. Bảo tổng hợp bản cuối. Cập nhật người thứ ba trước khi giao Issue.
