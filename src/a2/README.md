# A2 · Kiểm chứng và tài liệu
Ghi nguồn bộ mẫu, giá trị kỳ vọng, kết quả đối chiếu và giới hạn thực nghiệm. Không đưa thông tin tài khoản thật vào Git.

## Kiểm thử SHA-256 độc lập

Hai tệp `sha256.c` và `sha256.h` lấy từ thư mục `TTSS/code/` của nhóm.
Hàm `sha256_hash` nhận chuỗi C kết thúc bằng byte NUL. Dữ liệu có byte NUL ở giữa sẽ bị cắt tại vị trí đó.

[Chương trình kiểm thử](../../tests/a2/test_sha256.c) dùng bốn cặp thông điệp và đáp án từ `TTSS/code/test_sha256_shani.c` để đối chiếu với hàm tham chiếu. Các mẫu gồm chuỗi rỗng, `abc`, `123456` và câu tiếng Anh chứa đủ 26 chữ cái.

Chạy từ thư mục gốc của kho trong Ubuntu hoặc WSL với GCC.

```bash
mkdir -p build
gcc -std=c11 -O2 -Wall -Wextra -Isrc/a2 src/a2/sha256.c tests/a2/test_sha256.c -o build/test_sha256
./build/test_sha256
```

Mỗi mẫu in `PASS` hoặc `FAIL`. Chương trình trả mã 0 khi cả bốn mẫu đều khớp. Bài kiểm thử này chỉ kiểm tra bản C tham chiếu trên các thông điệp ngắn.

## Chạy toàn bộ kiểm thử bản C

Tại thư mục gốc của repo trong Ubuntu hoặc WSL, cài GCC và thư viện phát triển OpenSSL nếu máy chưa có.

```bash
sudo apt update
sudo apt install -y build-essential libssl-dev
```

Chạy cả hai bộ kiểm thử bằng lệnh sau.

```bash
bash scripts/test_a2.sh
```

Script biên dịch vào thư mục tạm và dừng ngay khi gặp lỗi. Khi thành công, dòng cuối là `A2 portable SHA-256 tests: PASS`. Script không thay đổi dữ liệu trong `results/`.

Sau 4 mẫu cố định, [test_boundaries.c](../../tests/a2/test_boundaries.c) đối chiếu đầu ra của bản C với OpenSSL EVP trên 21.556 thông điệp. Bộ sinh dữ liệu kiểm thử dùng seed 42.

| Nhóm | Số phép đối chiếu | Dữ liệu |
|---|---:|---|
| Độ dài biên | 1.500 | 30 độ dài, mỗi độ dài 50 lần, gồm các mốc 55/56 và 63/64 byte |
| ASCII ngắn | 56 | Một mẫu cho mỗi độ dài từ 0 đến 55 byte |
| Độ dài ngẫu nhiên | 20.000 | Từ 0 đến 300 byte, không chứa NUL bên trong |

Danh sách độ dài biên và số lượt thử dựa trên `TTSS/code/test_sha256_shani.c`. Tập ký tự ASCII dựa trên `TTSS/code/test_sha256_avx2.c`. Đây là các ca kiểm thử chuyển sang bản C tham chiếu dùng OpenSSL để đối chiếu. Phạm vi kiểm tra không bao gồm SHA-NI, AVX2 hay CUDA. Số lượt kiểm thử không phải số lần đo hiệu năng.
