# Parallel-Computing-OpenMP
Parallel Computing Project – Vector Dot Product and SHA-256 Performance Analysis using OpenMP

**Nhóm 3 thành viên · HUST · C và OpenMP**

Đọc [phân công](CONTRIBUTIONS.md), [quy trình Git](CONTRIBUTING.md) và [giao diện dữ liệu](docs/module_interface.md) trước khi bắt đầu.

| Thư mục | Nội dung | Trạng thái |
|---|---|---|
| src/a1 | Tích vô hướng hai vector | Có dữ liệu nhỏ, chờ mã |
| src/a2 | Kiểm chứng SHA-256 trên dữ liệu giả lập | Có ghi chú phạm vi |
| tests và scripts | Mẫu, kiểm thử thống kê và công cụ tổng hợp | Có thể chạy |
| results | Nhật ký ban đầu | Chưa đủ số lần |
| docs và slides | Báo cáo, phiếu môi trường và kế hoạch trình bày | Bản nháp |
| .github | Issue, pull request, GitHub Actions | CI kiểm tra tài liệu và thống kê |

## Bắt đầu làm việc

1. Nhận lời mời vào kho và clone bằng tài khoản GitHub cá nhân.
2. Chọn việc trong [Issues](https://github.com/baophung4869-blip/Parallel-Computing-OpenMP/issues) rồi chuyển sang nhánh phụ trách.
3. Chạy kiểm thử trước khi mở Pull Request về main.

    git clone https://github.com/baophung4869-blip/Parallel-Computing-OpenMP.git
    cd Parallel-Computing-OpenMP
    python3 -m unittest discover -s tests -v

| Thành viên | Nhánh | Bàn giao |
|---|---|---|
| Phùng Ngọc Bảo | feature/experiments | Thống kê, biểu đồ, tổng hợp kết quả |
| Nguyễn Long Dương | feature/a2-validation | Kiểm chứng A2, tài liệu và slide |
| Thành viên 3 | feature/a1 | Tích vô hướng, kiểm thử và script chạy |

Xem [checklist B và B.1](docs/checklist.md), [phiếu môi trường](docs/environment.md), [nguồn và giấy phép](docs/SOURCES.md) và [khai báo AI](AI_USAGE.md).

## Chạy thử phần thống kê
Dùng Python 3.9 trở lên, không cần thư viện ngoài.

    python3 scripts/summary.py tests/example.csv

Dữ liệu ví dụ chỉ dùng kiểm tra. Mỗi tệp đầu vào thuộc một máy, một bản build và một phạm vi đo. Dùng cùng đơn vị giây. Thay example.csv bằng dữ liệu thật đúng cấu trúc, lưu đầu ra JSON theo từng đợt. Biên dịch docs/report.tex bằng XeLaTeX hai lần. Bản báo cáo là bản nháp, thay phần gợi ý và xác nhận thông tin trước khi nộp.

Chưa có mã nguồn hoàn chỉnh hai bài, script build/chạy, biểu đồ hay slide cuối kỳ. Bổ sung lệnh tái lập sau khi kiểm thử trên máy sạch.
