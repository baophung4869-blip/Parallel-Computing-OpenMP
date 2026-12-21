# Đối chiếu yêu cầu B và B.1
Đánh dấu riêng từng bài sau khi có minh chứng. Cấu trúc thư mục không thay thế sản phẩm.

| Tiêu chí | A1 | A2 |
|---|---|---|
| PCAM đủ bốn bước | Bản nháp | Chưa xác nhận |
| Phiên bản tuần tự và song song | Chưa tích hợp | Chưa tích hợp |
| Kiểm thử và dữ liệu mẫu nhỏ, cách tạo dữ liệu lớn | Mẫu nhỏ | Chưa xác nhận |
| Script build và chạy | Chưa có | Chưa có |
| Thời gian tổng và phạm vi đo riêng | Chưa có | Quan sát ban đầu |
| Tối thiểu 3 quy mô, có một quy mô lớn | Chưa đo | Chưa xác nhận |
| Ít nhất 5 lần mỗi cấu hình, median và min–max | Chưa đủ | Chưa đủ |
| Speedup, efficiency, so sánh cài đặt, thread và core | Chưa đủ | Chưa đủ |

- [ ] Ghi mã commit, CPU/GPU, RAM, lõi vật lý, luồng logic, số lõi thực dùng, hệ điều hành, compiler, cờ tối ưu, phiên bản thư viện và chính sách gắn luồng. Không suy số lõi vật lý từ số luồng WSL.
- [ ] Phân biệt tổng thời gian, khởi tạo, tính toán, I/O. Dùng cùng phạm vi và đầu vào khi so sánh. Ghi rõ yếu tố nào được giữ cố định.
- [ ] Đối chiếu kết quả trước khi tính speedup bằng median tuần tự chia median song song. Hiệu suất phần trăm bằng 100 lần speedup chia số luồng.
- [ ] CSV/JSON, script biểu đồ, báo cáo PDF/Word và slide đối chiếu cùng một đợt đo.
- [ ] Kiểm tra ngày tạo repo, commit từng người, README, nguồn và giấy phép, AI_USAGE, CONTRIBUTIONS.
