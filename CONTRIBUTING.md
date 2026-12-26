# Quy trình Git cho Bảo và Dương

Dùng tài khoản riêng, cùng kiểm tra nhánh đích trước khi đẩy. Không dùng chung thư mục làm việc. Từ thư mục gốc:

~~~bash
git status --short --branch
git config user.name
git config user.email
git fetch origin
~~~

Sau khi PR chuẩn bị đã được gộp vào main, chọn **một** nhánh. Bảo dùng feature/a1, Dương dùng feature/a2-validation. Với nhánh sạch chưa có commit riêng, ví dụ:

~~~bash
git switch feature/a1
git merge --ff-only origin/main
python3 scripts/check_ready.py
~~~

Nếu Git từ chối fast-forward, dừng và xem git log --oneline --graph --all. Không reset, không ép đẩy. Nếu chưa gộp PR chuẩn bị, có thể đọc các mốc trên nhánh chore/ttss-start và làm việc trên nhánh của mình. Khi tích hợp, lấy main đã được review.

## Mỗi lần hoàn thành một thay đổi

Chỉ đưa vào staging các tệp đã đọc và kiểm tra. Ví dụ khi Bảo đã tích hợp mã sinh vector:

~~~bash
mkdir -p build
gcc -std=c11 -Wall -Wextra -Isrc/a1 src/a1/gen.c tests/a1/test_gen.c -o build/test_gen && ./build/test_gen
git add -- src/a1/gen.c src/a1/gen.h tests/a1/test_gen.c
git diff --cached
git commit -m "feat(a1): integrate the team's vector generator"
git push -u origin HEAD
~~~

Gửi PR về main, ghi lệnh test, kết quả và Issue. Người còn lại review. Khi nhiều phần việc chung một Issue, dùng Refs #n cho đến PR cuối. Không ghi thời gian đo hay trạng thái PASS khi chưa chạy.

Nhánh feature/experiments dùng để tích hợp phần thống kê sau khi giao diện được chốt. Chỉ một người đẩy cùng lúc. Nếu đã có thay đổi riêng thì đồng bộ qua PR thay vì ghi đè. Kết quả thử để cục bộ. Chọn lọc dữ liệu chính thức trước khi đưa vào results/verified/.
