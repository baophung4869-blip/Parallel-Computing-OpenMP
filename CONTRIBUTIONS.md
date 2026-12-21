# Phân công lập trình nhóm hai người

| Người phụ trách | Nhánh | Issue | Người kiểm tra |
|---|---|---|---|
| Phùng Ngọc Bảo | feature/a1 | [#3 Tích vô hướng](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues/3) | Dương |
| Phùng Ngọc Bảo | feature/experiments | [#1 Thống kê](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues/1) | Dương |
| Nguyễn Long Dương | feature/a2-validation | [#2 Kiểm chứng A2 và biểu đồ](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues/2) | Bảo |

## Phân công theo file

Mỗi tệp có một người viết chính. Người còn lại review PR và chạy lại test. Trạng thái dưới đây ghi nhận lúc chia việc, cập nhật sau mỗi PR. Các đường dẫn tính từ thư mục gốc.

### A1 · Tích vô hướng — Issue #3

| File | Người phụ trách | Nhiệm vụ | Kiểm tra | Trạng thái |
|---|---|---|---|---|
| `src/a1/main.c` | Bảo | Đọc tham số, chọn phiên bản và xuất thời gian. | Kiểm tra tham số sai và số luồng thực tế. | Cần tạo |
| `src/a1/vector.h` | Bảo | Khai báo giao diện khởi tạo vector. | Dùng cùng khai báo trong chương trình và test. | Cần tạo |
| `src/a1/vector.c` | Bảo | Sinh hai vector theo N và seed. | Cùng seed và N cho cùng dữ liệu. | Cần tạo |
| `src/a1/dot_product.h` | Bảo | Khai báo hai hàm tính tích vô hướng. | Hai bản nhận cùng kiểu vector và độ dài. | Cần tạo |
| `src/a1/dot_seq.c` | Bảo | Tính tổng tuần tự làm mốc. | Mẫu nhỏ cho kết quả 32. | Cần tạo |
| `src/a1/dot_omp.c` | Bảo | Tính tổng bằng OpenMP reduction. | So với bản tuần tự theo ngưỡng sai số. | Cần tạo |
| `tests/a1.txt` | Bảo | Duy trì mẫu nhỏ có đáp án. | Kiểm tra đúng số phần tử. | Đã có |
| `tests/a1/test_dot.c` | Bảo | Kiểm thử cả hai bản. | Bao gồm vector 0, số âm và N không chia hết cho số luồng. | Cần tạo |
| `scripts/build_a1.sh` | Bảo | Biên dịch A1 và bộ test. | Chạy được từ bản clone sạch. | Cần tạo |
| `scripts/run_a1.sh` | Bảo | Chạy các cấu hình A1 và lưu CSV. | Ba quy mô trở lên, mỗi cấu hình ít nhất 5 lần. | Cần tạo |

### A2 · Kiểm chứng SHA-256 trên mẫu có đáp án — Issue #2

| File | Người phụ trách | Nhiệm vụ | Kiểm tra | Trạng thái |
|---|---|---|---|---|
| `src/a2/main.c` | Dương | Đọc bộ mẫu công khai và in kết quả kiểm chứng. | Phân biệt mẫu sai đáp án với dữ liệu lỗi. | Cần tạo |
| `src/a2/sha256.h` | Dương | Khai báo giao diện tính mã băm cho thông điệp đã biết. | Ghi rõ độ dài theo byte và kiểu đầu ra. | Cần tạo |
| `src/a2/sha256.c` | Dương | Gọi thư viện SHA-256 chuẩn cho mẫu đã biết. | Đối chiếu với đáp án công khai. | Cần tạo |
| `src/a2/verify.h` | Dương | Khai báo kiểu kết quả và giao diện kiểm thử. | Thống nhất trạng thái đạt, sai và lỗi dữ liệu. | Cần tạo |
| `src/a2/verify_seq.c` | Dương | Kiểm tra lần lượt các cặp thông điệp và đáp án có sẵn. | Trả đúng trạng thái từng mẫu. | Cần tạo |
| `src/a2/verify_omp.c` | Dương | Kiểm chứng cùng bộ mẫu cố định bằng OpenMP. | Kết quả theo mã mẫu trùng bản tuần tự. | Cần tạo |
| `tests/a2/cases.csv` | Dương | Lưu mẫu kiểm chứng công khai có nguồn. | Mã mẫu duy nhất và ghi rõ cách mã hóa. | Cần tạo |
| `tests/a2/test_verify.c` | Dương | Kiểm tra mẫu đúng, đáp án cố ý sai và dữ liệu lỗi. | So sánh trạng thái từng mẫu giữa hai bản. | Cần tạo |
| `scripts/build_a2.sh` | Dương | Biên dịch bộ kiểm chứng. | Ghi rõ phiên bản thư viện cần dùng. | Cần tạo |
| `scripts/run_a2.sh` | Dương | Chạy bộ kiểm chứng cố định. | Trả mã lỗi khi kết quả khác kỳ vọng. | Cần tạo |
| `docs/SOURCES.md` | Dương | Ghi nguồn bộ mẫu và thư viện. | Bổ sung phiên bản và giấy phép. | Đã có |

### Thống kê — Issue #1

| File | Người phụ trách | Nhiệm vụ | Kiểm tra | Trạng thái |
|---|---|---|---|---|
| `scripts/summary.py` | Bảo | Kiểm tra CSV, tính median và min–max, xuất JSON. | Từ chối cấu hình thiếu lần chạy hoặc trùng lần đo. | Đã có |
| `tests/test_summary.py` | Bảo | Kiểm thử thống kê. | Bổ sung trường hợp nhiều cấu hình độc lập. | Đã có |
| `tests/example.csv` | Bảo | Duy trì dữ liệu kiểm thử giả lập. | Không dùng làm kết quả đo thật. | Đã có |
| `docs/environment.md` | Bảo | Ghi môi trường theo đợt chạy. | Phân biệt số lõi và số luồng. | Đã có |

### Biểu đồ — Issue #2

| File | Người phụ trách | Nhiệm vụ | Kiểm tra | Trạng thái |
|---|---|---|---|---|
| `scripts/plot.py` | Dương | Đọc JSON từ Bảo và vẽ biểu đồ. | Đúng đơn vị, nhãn và số liệu. | Cần tạo |
| `tests/test_plot.py` | Dương | Kiểm tra đầu vào và dữ liệu biểu đồ. | Không tự điền giá trị còn thiếu. | Cần tạo |

## Trách nhiệm tích hợp

1. Bảo chốt định dạng CSV và JSON trong [giao diện dùng chung](docs/module_interface.md). Dương kiểm tra khả năng đọc JSON trước khi viết biểu đồ.
2. Bảo bàn giao kết quả A1 cùng dữ liệu mẫu và lệnh kiểm thử. Dương chạy lại từ bản clone sạch. Bảo sửa lỗi tính toán và xuất dữ liệu A1.
3. Dương bàn giao bộ kiểm chứng A2 kèm nguồn và kết quả mong đợi. Bảo chạy lại và đối chiếu theo mã mẫu. Dương sửa lỗi kiểm chứng. Phạm vi này chỉ kiểm tra hàm băm trên thông điệp đã biết.
4. Nếu biểu đồ sai, Bảo đối chiếu CSV với JSON, Dương đối chiếu JSON với biểu đồ. Thay đổi tên cột cần cả hai thống nhất trước khi gộp PR.
5. Bảo điều phối README, workflow CI và checklist. Dương kiểm tra hướng dẫn tái lập. Mỗi người tự ghi phần đóng góp và việc sử dụng AI của mình.

## Kế hoạch 14 ngày

- Ngày 1–2. Bảo thống nhất mẫu CSV, chuẩn bị A1 tuần tự và test nhỏ. Dương xác nhận nguồn mẫu kiểm thử và chuẩn bị test.
- Ngày 3–6. Bảo hoàn thiện A1 OpenMP và script chạy. Dương đối chiếu kết quả kiểm thử A2 và ghi giới hạn của số liệu.
- Ngày 7–10. Bảo tổng hợp các lần đo. Dương tạo biểu đồ. Dương kiểm tra lại đầu ra A1 và thống kê từ CSV. Bảo rà soát bảng kiểm thử A2.
- Ngày 11–14. Bảo kiểm tra script từ bản clone sạch. Dương chạy lại bộ test và kiểm tra biểu đồ. Hai người rà soát checklist, AI_USAGE và nhật ký.

## Quy tắc phối hợp

Bảo dùng feature/a1 và feature/experiments cho hai đầu việc riêng. Dương dùng feature/a2-validation. Mỗi người review PR của người còn lại. Một số đường dẫn trên là sản phẩm dự kiến.

## Nhật ký thực tế

| Ngày | Họ tên, MSSV | PR hoặc commit | Tệp và công việc đã làm | Cách kiểm chứng |
|---|---|---|---|---|
