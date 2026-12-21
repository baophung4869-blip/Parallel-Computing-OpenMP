# Giao diện dữ liệu dùng chung
## A1
tests/a1.txt chứa bốn dòng gồm N, N phần tử của x, N phần tử của y và tích vô hướng kỳ vọng. Với số thực, nhóm ghi rõ ngưỡng sai số tuyệt đối và tương đối. Bản tuần tự và OpenMP dùng cùng đầu vào. Ghi seed khi sinh dữ liệu.

## A2
Tài liệu kiểm chứng ghi mã mẫu công khai, nguồn, kết quả mong đợi, kết quả đối chiếu và trạng thái. Ba quan sát ban đầu trong results/ được giữ nguyên. Chưa xem đó là bộ đo hoàn chỉnh.

## Tệp thời gian
Mỗi tệp dành cho một bài, một máy, một build và một phạm vi đo. Ghi điều kiện trong docs/environment.md. CSV UTF-8, có tiêu đề, dấu phẩy phân cột và dấu chấm thập phân. Xem tests/example.csv.
- size là nhãn quy mô, variant là tên phiên bản.
- threads là số luồng, cores là số lõi dùng cho cấu hình đo.
- repeat là số nguyên dương duy nhất trong cấu hình. seconds là thời gian dương hữu hạn tính theo giây.
- Khóa nhóm là (size, variant, threads, cores). Mỗi nhóm cần từ 5 lần đo. JSON trả về n, median_s, min_s và max_s.
