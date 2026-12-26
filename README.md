# Parallel-Computing-OpenMP

**HUST · Lập trình tính toán song song · Phùng Ngọc Bảo & Nguyễn Long Dương**

[30 mốc phát triển](docs/30-moc.md) · [Phân công](CONTRIBUTIONS.md) · [Quy trình Git](CONTRIBUTING.md) · [Tiêu chí B và B.1](docs/checklist.md)

## Bắt đầu từ đây

Kho tách công việc lập trình và thực nghiệm khỏi phần soạn báo cáo. Bản chuẩn bị gồm quy ước, kiểm tra môi trường, dữ liệu mẫu và công cụ thống kê cũ. Các file C, CUDA và bộ đo mới do từng thành viên tích hợp sau khi kiểm thử.

| Phần | Người viết chính | Nhánh | Việc đầu tiên |
|---|---|---|---|
| [A1 · Tích vô hướng](src/a1/README.md) | Phùng Ngọc Bảo | feature/a1 | Đưa gen.c và gen.h từ TTSS/bai1 vào src/a1 |
| [A2 · Kiểm chứng dữ liệu](src/a2/README.md) | Nguyễn Long Dương | feature/a2-validation | Kiểm tra các mẫu SHA-256 có đáp án |
| [Thống kê và đo](docs/module_interface.md) | Bảo và Dương | feature/experiments | Chốt lược đồ CSV và kiểm tra đủ 5 lượt |

Phần kiểm tra tính toàn vẹn tệp trên CPU/CUDA là **đề xuất riêng cần xác nhận**. Nó không phải kết quả của đề tài dò mật khẩu. Không thay đổi tên đề tài hoặc dùng số liệu của hai bài khác nhau cho nhau.

### Chuẩn bị trên WSL

Nếu chưa có bản sao, chạy hai lệnh đầu. Nếu đã clone, mở terminal ở thư mục gốc và chạy từ dòng thứ ba.

~~~bash
git clone https://github.com/baophung4869-blip/Parallel-Computing-OpenMP.git
cd Parallel-Computing-OpenMP
git status --short --branch
python3 scripts/check_ready.py
python3 -m unittest discover -s tests -v
~~~

Bảo bắt đầu ở mốc 01, Dương bắt đầu ở mốc 02. Đọc [cách đồng bộ nhánh](CONTRIBUTING.md) trước khi đưa code vào. Bản kiểm tra môi trường không sửa máy và không commit.

### Sau khi tích hợp bộ đo

~~~bash
bash run.sh test
bash run.sh quick
bash run.sh full
~~~

Chế độ test kiểm tra mã. Quick chạy thử trên bộ nhỏ. Full ghi số liệu vào một thư mục mới trong results/local/. Chỉ chọn tùy chọn GPU sau khi xác nhận phạm vi A2, phần cứng và môi trường. Xem [hướng dẫn đo](docs/module_interface.md). Script scripts/summary.py vẫn dành cho định dạng cũ trong tests/example.csv.

Không đưa file thực thi, mã định danh riêng của máy hoặc kết quả thử chưa kiểm tra lên main. Chọn dữ liệu đủ điều kiện và ghi [môi trường](docs/environment.md), [nguồn](docs/SOURCES.md), [sử dụng AI](AI_USAGE.md) và [đóng góp thực tế](CONTRIBUTIONS.md).
