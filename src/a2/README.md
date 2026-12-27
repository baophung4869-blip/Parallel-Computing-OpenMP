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
