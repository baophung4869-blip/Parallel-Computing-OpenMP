# Quy ước dữ liệu và đo thời gian

## A1
Hai vector double cùng N, seed 42. Dùng cùng thư viện C, compiler và cờ tối ưu cho mỗi đợt đo. Mẫu tests/a1.txt có bốn dòng gồm N, hai vector và kết quả 32. Phân biệt bản tuần tự và OpenMP một luồng. So với tham chiếu long double, ngưỡng tuyệt đối đề xuất là 1e-10 × (1 + |giá trị tham chiếu|).

## A2
Dữ liệu kiểm chứng có đáp án chuẩn. Phương án kiểm tra toàn vẹn tệp chỉ dùng khi nhóm xác nhận. SHA-256 toàn tệp do thư viện chuẩn CPU tính. Tác vụ trên GPU nếu có là đối chiếu hai ảnh dữ liệu cùng độ dài và trả số byte khác nhau trong từng khối. Ghi riêng phạm vi truyền dữ liệu và thực thi. Không quy đổi số luồng CUDA thành số lõi CPU.

## Số liệu chung
- Chế độ quick để kiểm tra luồng xử lý. Chế độ full cần ba quy mô, ít nhất năm lượt mỗi cấu hình. Ghi rõ giới hạn tài nguyên.
- Mỗi đợt dùng thư mục mới. Mỗi bài có raw.csv riêng với kích thước, phiên bản, số luồng CPU (trống với CUDA), chỉ số lượt, thời gian tính và thời gian tổng bằng giây, trạng thái kiểm tra.
- Tổng hợp ra summary.csv và summary.json. Trung vị, min và max theo mili giây. Speedup bằng trung vị tuần tự chia trung vị của bản cần đo trên cùng bài, cùng quy mô và cùng phạm vi. Efficiency theo phần trăm bằng 100 × speedup / số luồng CPU. Ghi riêng tỷ số so với 1 luồng cùng phiên bản khi có SIMD.
- Phạm vi tính riêng loại trừ I/O, khởi tạo và kiểm chứng. Thời gian tổng đo trực tiếp, không cộng các trung vị. Chỉ dùng cùng đơn vị công việc khi so thông lượng.
- Định dạng cũ của scripts/summary.py chỉ áp dụng tests/example.csv, cột size,variant,threads,cores,repeat,seconds. Đầu ra JSON tính theo giây. Không đưa bảng gốc mới vào script cũ.
