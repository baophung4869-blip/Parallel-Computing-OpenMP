# 30 mốc phát triển A1 và A2

Đây là 30 phần việc cho cả nhóm. Tách hoặc gộp commit theo thay đổi thực sự. Mỗi người tự xác nhận nguồn, chạy kiểm thử, xem diff và commit bằng tài khoản của mình. Với mã có sẵn trong TTSS.zip, ghi rõ là tích hợp mã nhóm, không tính lại thành phát triển từ đầu.

**Bảo** làm A1 và thống kê. **Dương** làm kiểm chứng A2 và trực quan hóa. Mục có dấu † chỉ áp dụng nếu nhóm chọn bài kiểm tra toàn vẹn tệp. Không thay đề tài khi chưa thống nhất. Chỉ chạy số liệu chính thức khi hai bài đã chốt phạm vi.

## Đợt 1 · Đầu vào và kiểm tra chuẩn

| Mốc | Người | Việc làm | Điều kiện hoàn thành |
|---|---|---|---|
| 01 | Bảo | Tích hợp src/a1/gen.c, gen.h và tests/a1/test_gen.c | Biên dịch riêng được và kiểm tra cùng seed tạo cùng mẫu |
| 02 | Dương | Thêm src/a2/integrity.py | Kiểm tra thông điệp đã biết và tệp đã có qua hashlib |
| 03 | Bảo | Tích hợp src/a1/tuantu.c và tuantu.h | Mẫu tests/a1.txt có đáp án 32 |
| 04 | Dương | Viết tests/a2/test_integrity.py | Mẫu rỗng, abc và dữ liệu đổi một byte đều đúng kỳ vọng |
| 05 | Bảo | Thêm src/a1/songsong.c và songsong.h | Đối chiếu phép giảm tổng với mốc tuần tự |
| 06 | Dương | Ghi nguồn mẫu và yêu cầu thư viện | docs/SOURCES.md có nguồn, phiên bản và giấy phép nếu có |

## Đợt 2 · Các phiên bản tính toán

| Mốc | Người | Việc làm | Điều kiện hoàn thành |
|---|---|---|---|
| 07 | Bảo | Tích hợp songsong2.c và songsong2.h | Đúng với N không chia hết cho 4 |
| 08 | Dương † | Khai báo diff.h và triển khai diff_seq.c | Đếm đúng sai lệch ở đầu, cuối và khối lẻ |
| 09 | Bảo | Bổ sung schedules.c và schedules.h | Cùng phép tính cho Dynamic và Guided |
| 10 | Dương † | Triển khai diff_omp.c | So khớp từng khối với bản tuần tự |
| 11 | Bảo | Viết tests/a1/test_dot.c | Có kiểm tra vector 0, số âm, độ dài lẻ và số thực |
| 12 | Dương † | Soạn tests/a2/test_blocks.py, chạy sau mốc 16 | Phát hiện các sai lệch biết trước và khối cuối ngắn |

## Đợt 3 · Đo và xuất dữ liệu

| Mốc | Người | Việc làm | Điều kiện hoàn thành |
|---|---|---|---|
| 13 | Bảo | Tạo src/a1/main.c | Cùng seed, tách thời gian khởi tạo và tính, xuất từng lượt |
| 14 | Dương † | Tạo src/a2/main.py | Tệp nhị phân cố định, kiểm tra sai lệch trước khi nhận dòng đo |
| 15 | Bảo | Viết scripts/build_a1.sh | Chạy được bộ test C từ thư mục gốc |
| 16 | Dương † | Viết scripts/build_a2.sh cho CPU | Nạp được thư viện C và chạy kiểm thử |
| 17 | Bảo | Thu thông tin máy qua scripts/environment.py | Ghi phạm vi CPU, compiler, thư viện và dấu vết nguồn |
| 18 | Dương † | Bổ sung src/a2/diff_cuda.cu khi có GPU | Kiểm tra CPU/GPU trên cùng dữ liệu. Để mở nếu chưa có thiết bị |

## Đợt 4 · Thống kê và tích hợp

| Mốc | Người | Việc làm | Điều kiện hoàn thành |
|---|---|---|---|
| 19 | Bảo | Thêm scripts/metrics.py | Trung vị, min–max và chỉ số dùng mốc tuần tự cùng kích thước |
| 20 | Bảo | Thêm tests/test_metrics.py | Từ chối thiếu lượt, trùng lần đo, sai kết quả và thời gian không hợp lệ |
| 21 | Dương | Phát triển scripts/plot.py | Biểu đồ tách quy mô và phương án, đơn vị rõ ràng |
| 22 | Dương | Thêm tests/test_plot.py | Kiểm tra đầu ra biểu đồ và số liệu hiển thị |
| 23 | Bảo | Ghép scripts/run.py và run.sh | Mỗi lần chạy tạo thư mục riêng, lỗi không ghi nhận thành công |
| 24 | Dương | Kiểm tra lại chế độ quick từ clone sạch | Ghi lỗi hoặc hướng dẫn đã xác minh trên máy thứ hai |

## Đợt 5 · Kết quả có thể tái lập

| Mốc | Người | Việc làm | Điều kiện hoàn thành |
|---|---|---|---|
| 25 | Bảo | Chạy A1 đủ ba quy mô trên máy nhóm | Mỗi cấu hình có tối thiểu 5 lượt đúng |
| 26 | Dương | Ghi kết quả kiểm chứng A2 trong phạm vi đã duyệt | Nêu thiết bị, dữ liệu, tiêu chí kiểm tra và phần chưa đo |
| 27 | Bảo | Kiểm tra ảnh hưởng số lõi được cấp | Ghi rõ cấu hình CPU, luồng và giới hạn WSL |
| 28 | Dương | Đối chiếu CSV, JSON và đồ thị | Xác nhận ít nhất một dòng tính tay ở mỗi quy mô |
| 29 | Hai người | Hoàn thiện hướng dẫn và nhật ký | README, CONTRIBUTIONS, AI_USAGE có nguồn, lệnh và PR thật |
| 30 | Hai người | Kiểm tra bản tích hợp cuối | Clone sạch, chạy test, xác minh kết quả, ghi lại commit dùng đo |

## Hai việc đầu tiên làm song song

Từ gốc kho, sau khi đã đưa đúng tệp vào nhánh của mình:

~~~bash
# Bảo · mốc 01
mkdir -p build
gcc -std=c11 -Wall -Wextra -Isrc/a1 src/a1/gen.c tests/a1/test_gen.c -o build/test_gen && ./build/test_gen
# Dương · mốc 02 và 04
python3 -m unittest discover -s tests/a2 -p 'test_integrity.py' -v
~~~

Xác nhận số test thực sự chạy và kết quả trước khi đánh dấu hoàn thành.
