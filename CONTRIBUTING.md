# Quy trình Git của nhóm

Mỗi người dùng tài khoản riêng. Nhánh main giữ bản đã tích hợp. Mỗi thay đổi có một người khác kiểm tra. Xem CONTRIBUTIONS.md trước khi chọn tệp. Nếu sửa cột CSV, sửa hợp đồng dữ liệu và bài kiểm tra liên quan trong cùng PR.

## Bắt đầu
Clone kho sau khi nhận lời mời. Trong thư mục kho, kiểm tra danh tính rồi chuyển sang nhánh đã tạo trên GitHub. Ví dụ của Bảo

    git config user.name
    git config user.email
    git switch main
    git pull --ff-only
    git fetch origin
    git switch feature/experiments

Nếu nhánh đã có ở máy, dùng git switch feature/experiments. Dương dùng feature/a2-validation. Bảo dùng feature/a1 cho A1 và feature/experiments cho thống kê. Sau khi gộp PR, các việc mới nên có nhánh mới theo dạng feature/ten-viec, fix/ten-loi hoặc docs/ten-muc.

## Trước khi gửi PR
1. Chạy python3 -m unittest discover -s tests -v và kiểm thử phần mình sửa.
2. Xem git status và git diff. Dùng git add theo từng đường dẫn cụ thể rồi xem git diff --cached.
3. Commit theo từng thay đổi có nghĩa. Ghi rõ chức năng, kiểm thử hoặc tài liệu đã thay đổi. Đẩy bằng git push -u origin HEAD.
4. Mở PR về main. Dẫn Issue, ghi lệnh kiểm thử và kết quả. Yêu cầu người kiểm tra theo CONTRIBUTIONS.md.
5. Sau khi review, ưu tiên merge commit để giữ các commit riêng. Ghi lại PR trong nhật ký đóng góp. Không tạo commit giả để đủ số lượng.
