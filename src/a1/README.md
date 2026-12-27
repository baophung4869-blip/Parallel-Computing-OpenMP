# A1 — Tích vô hướng hai vector bằng OpenMP

## 1. Giới thiệu

Bài toán A1 thực hiện tính tích vô hướng của hai vector
số thực bằng ngôn ngữ C và thư viện OpenMP.

Mục tiêu của bài toán là xây dựng các phiên bản tuần tự
và song song, từ đó đánh giá ảnh hưởng của kích thước
dữ liệu, số luồng, chiến lược lập lịch và kỹ thuật
vector hóa SIMD đến hiệu năng tính toán.

## 2. Phát biểu bài toán

Cho hai vector có cùng kích thước N.

$$
A = (a_0,a_1,\ldots,a_{N-1})
$$

$$
B = (b_0,b_1,\ldots,b_{N-1})
$$

Tích vô hướng được xác định bởi

$$
S = \sum_{i=0}^{N-1} a_i b_i
$$

### 2.1. Dữ liệu đầu vào

| Tham số | Giá trị |
|---|---|
| Kiểu dữ liệu | double |
| Kích thước vector | 10.000, 1.000.000, 10.000.000 |
| Miền giá trị | [0, 10] |
| Random seed | 42 |
| Số luồng | 1, 2, 4, 6, 8, 12 |
| Số lần đo mỗi cấu hình | 5 |
| Số phép tính mỗi batch | 10 |
| Chunk size | 256 |

Hai vector được sinh bằng bộ sinh số giả ngẫu nhiên
với seed cố định để có thể tái lập dữ liệu trên cùng
môi trường thực thi.

### 2.2. Dữ liệu đầu ra

- Giá trị tích vô hướng.
- Thời gian khởi tạo dữ liệu.
- Thời gian tính toán.
- Thời gian I/O.
- Tổng thời gian thực thi.
- Speedup.
- Efficiency.
- Median, Min và Max.

## 3. Các phiên bản thuật toán

| Phiên bản | Phương pháp | Mã nguồn |
|---|---|---|
| Sequential | Thuật toán tuần tự | tuantu.c |
| Static | OpenMP lập lịch tĩnh | songsong.c |
| SIMD | OpenMP kết hợp AVX2 | songsong2.c |
| Dynamic | OpenMP lập lịch động | schedules.c |
| Guided | OpenMP lập lịch giảm dần | schedules.c |

### 3.1. Phiên bản tuần tự

Duyệt lần lượt từng cặp phần tử tương ứng của hai vector,
thực hiện phép nhân và cộng dồn kết quả.

- Độ phức tạp thời gian O(N).
- Bộ nhớ phụ O(1).

### 3.2. Phiên bản song song

Phân phối các vòng lặp cho nhiều luồng OpenMP.
Mỗi luồng tính toán tổng cục bộ và sử dụng reduction
để tổng hợp kết quả cuối cùng.

### 3.3. Phiên bản SIMD

Kết hợp song song đa luồng OpenMP với kỹ thuật
vector hóa AVX2 để xử lý nhiều phần tử đồng thời.

## 4. Thiết kế thuật toán theo PCAM

### 4.1. Partitioning — Phân rã

Phân chia miền chỉ số của hai vector thành các
công việc độc lập.

Mỗi công việc thực hiện phép nhân hai phần tử tương ứng
và tích lũy kết quả.

### 4.2. Communication — Giao tiếp

Các luồng cùng truy cập hai vector đầu vào thông qua
mô hình bộ nhớ chia sẻ.

Mỗi luồng duy trì tổng cục bộ. OpenMP reduction
tổng hợp các kết quả cục bộ thành kết quả cuối cùng.

### 4.3. Agglomeration — Gom nhóm

Gom các phép tính thành từng nhóm phần tử nhằm
giảm chi phí phân phối công việc.

- Static phân chia trước các vòng lặp.
- Dynamic sử dụng chunk size 256.
- Guided sử dụng kích thước nhóm tối thiểu 256.
- SIMD tận dụng khả năng vector hóa của CPU.

### 4.4. Mapping — Ánh xạ

Các nhóm công việc được ánh xạ tới các luồng OpenMP
trên CPU theo từng chiến lược lập lịch.

Số luồng được thay đổi để khảo sát khả năng mở rộng
của thuật toán.

## 5. Cấu trúc mã nguồn

```text
src/a1/
├── gen.c
├── gen.h
├── tuantu.c
├── tuantu.h
├── songsong.c
├── songsong.h
├── songsong2.c
├── songsong2.h
├── schedules.c
├── schedules.h
├── main.c
└── README.md

tests/a1/
├── test_gen.c
├── test_seq.c
├── test_static.c
├── test_simd.c
├── test_schedules.c
└── test_dot.c

scripts/
├── build_a1.sh
├── test_a1.sh
├── run_scopes.sh
├── run_a1.py
├── metrics.py
├── export_a1.py
├── plot_a1_time.py
├── plot_a1_scaling.py
└── plot_a1_comparison.py
```

### 5.1. Chức năng các module

| File | Chức năng |
|---|---|
| gen.c | Sinh dữ liệu đầu vào |
| tuantu.c | Tính tích vô hướng tuần tự |
| songsong.c | OpenMP Static |
| songsong2.c | OpenMP kết hợp SIMD |
| schedules.c | Dynamic và Guided |
| main.c | Điều phối và đo thời gian |

### 5.2. Chức năng các script

| Script | Chức năng |
|---|---|
| build_a1.sh | Biên dịch chương trình |
| test_a1.sh | Kiểm thử tích hợp |
| run_scopes.sh | Khảo sát các thành phần thời gian |
| run_a1.py | Tự động chạy thực nghiệm |
| metrics.py | Tính các chỉ số thống kê |
| export_a1.py | Xuất CSV và JSON |
| plot_a1_time.py | Vẽ biểu đồ thời gian |
| plot_a1_scaling.py | Vẽ Speedup và Efficiency |
| plot_a1_comparison.py | Phân tích SIMD và lập lịch |

## 6. Môi trường thực nghiệm

| Thành phần | Thông tin |
|---|---|
| CPU | Intel Core i5-12450HX |
| CPU logic khả dụng | 12 |
| Kiến trúc | x86_64 |
| RAM trong WSL | Khoảng 7,6 GiB |
| Hệ điều hành | Ubuntu 26.04.1 LTS trên WSL2 |
| Compiler | GCC 15.2.0 |
| Ngôn ngữ | C11 |
| Công nghệ song song | OpenMP |
| Vector hóa | AVX2 |
| Python | 3.14.4 |
| Trực quan hóa | Matplotlib |
| Cờ biên dịch | -std=c11 -O2 -Wall -Wextra -fopenmp |
| Thư viện toán học | libm |

Thông tin môi trường chi tiết của lần thực nghiệm
được lưu trong `results/a1/environment.json`.

## 7. Cài đặt môi trường

Các lệnh dưới đây được thực hiện trong terminal Ubuntu
hoặc WSL2 tại thư mục gốc của repository.

### 7.1. Cài đặt thư viện

```bash
sudo apt update

sudo apt install -y \
    build-essential \
    python3 \
    python3-matplotlib
```

### 7.2. Kiểm tra môi trường

```bash
gcc --version

python3 --version

python3 -c "import matplotlib; print(matplotlib.__version__)"

lscpu

free -h
```

Kiểm tra khả năng hỗ trợ AVX2.

```bash
grep -m1 -o 'avx2' /proc/cpuinfo
```

## 8. Biên dịch chương trình

Từ thư mục gốc repository, thực hiện

```bash
bash scripts/build_a1.sh
```

File thực thi mặc định được tạo tại

```text
build/a1
```

## 9. Kiểm thử tính đúng đắn

Chạy bộ kiểm thử tích hợp.

```bash
bash scripts/test_a1.sh
```

Các file kiểm thử được sử dụng để đối chiếu kết quả
giữa các phiên bản thuật toán.

| File | Nội dung kiểm thử |
|---|---|
| test_gen.c | Miền giá trị và khả năng tái lập |
| test_seq.c | Thuật toán tuần tự |
| test_static.c | OpenMP Static |
| test_simd.c | OpenMP và SIMD |
| test_schedules.c | Dynamic và Guided |
| test_dot.c | Kiểm thử tích hợp |

Các trường hợp kiểm thử bao gồm

- Vector có kết quả biết trước.
- Vector rỗng.
- Vector chứa phần tử bằng 0.
- Vector chứa số âm.
- Vector chứa số thực.
- Vector ngẫu nhiên.
- Kích thước không chia hết cho số luồng.

Sai số dấu phẩy động có thể xuất hiện do thứ tự
thực hiện phép cộng khác nhau giữa các phiên bản.

Điều kiện kiểm tra kết quả tham chiếu

$$
|S_{actual}-S_{ref}|
\leq 10^{-10}(1+|S_{ref}|)
$$

File dữ liệu mẫu `tests/a1.txt` chứa kích thước N,
hai vector đầu vào và kết quả kỳ vọng.

## 10. Chạy thực nghiệm

### 10.1. Khảo sát phạm vi thời gian

```bash
bash scripts/run_scopes.sh
```

### 10.2. Chạy toàn bộ benchmark

```bash
python3 -u scripts/run_a1.py
```

Chương trình tạo một thư mục thực nghiệm riêng.

```text
build/a1_<timestamp>_<id>/
├── raw.tsv
└── environment.json
```

### 10.3. Quy mô thực nghiệm

| Thành phần | Số lượng |
|---|---:|
| Kích thước vector | 3 |
| Phiên bản tuần tự | 1 |
| Phiên bản song song | 4 |
| Cấu hình số luồng | 6 |
| Tổng cấu hình | 75 |
| Số lần đo mỗi cấu hình | 5 |
| Tổng lượt đo | 375 |

Tổng số cấu hình

$$
3 \times (1+4\times6)=75
$$

Tổng số lượt đo

$$
75\times5=375
$$

## 11. Phương pháp đo thời gian

| Trường dữ liệu | Ý nghĩa |
|---|---|
| init_ms | Cấp phát và khởi tạo dữ liệu |
| first_ms | Thời gian tính toán lần đầu |
| io_ms | Ghi kết quả và flush |
| total_ms | Tổng thời gian từ khởi tạo đến hoàn thành I/O |
| warm_ms | Thời gian trung bình mỗi phép tính sau warm-up |

Đơn vị thời gian là millisecond (ms).

Tổng thời gian thực thi

$$
T_{total}=T_{init}+T_{first}+T_{IO}
$$

Thời gian warm-up và các lượt đo theo batch
được đánh giá riêng.

Mỗi cấu hình có năm lượt đo. Trung vị được sử dụng
làm giá trị đại diện kết hợp với Min–Max để đánh giá
độ phân tán.

## 12. Chỉ số đánh giá hiệu năng

### 12.1. Speedup

$$
S_p=\frac{T_{seq}}{T_p}
$$

Trong đó

- Tseq là trung vị thời gian tính toán tuần tự.
- Tp là trung vị thời gian tính toán với p luồng.

### 12.2. Efficiency

$$
E_p=\frac{S_p}{p}\times100\%
$$

Efficiency phản ánh mức tăng tốc tương đối theo số luồng.

Với phiên bản SIMD, chỉ số này bao gồm cả ảnh hưởng
của vector hóa khi sử dụng phiên bản tuần tự làm mốc
so sánh.

### 12.3. Mức cải thiện thời gian nhờ SIMD

$$
G=\frac{T_{Static}-T_{SIMD}}{T_{Static}}\times100\%
$$

Hai phiên bản được so sánh tại cùng kích thước
vector và cùng số luồng.

- Giá trị dương thể hiện thời gian giảm.
- Giá trị âm thể hiện thời gian tăng.

### 12.4. Total Speedup

$$
S_{total}=\frac{T_{total,seq}}{T_{total,p}}
$$

Chỉ số này đánh giá mức tăng tốc khi tính cả
thời gian khởi tạo dữ liệu và I/O.

### 12.5. Độ phân tán

Độ phân tán được biểu diễn bằng khoảng giá trị
thời gian nhỏ nhất và lớn nhất trong năm lượt đo.

$$
Range=T_{max}-T_{min}
$$

## 13. Tổng hợp và xuất kết quả

Sau khi benchmark hoàn thành, sử dụng đường dẫn
thư mục thực nghiệm được chương trình thông báo.

Có thể chọn thư mục thực nghiệm mới nhất bằng lệnh

```bash
RUN_DIR=$(ls -td build/a1_*/ | head -n 1)

echo "$RUN_DIR"

test -f "$RUN_DIR/raw.tsv" &&
test -f "$RUN_DIR/environment.json" &&
python3 scripts/metrics.py "$RUN_DIR"
```

Kết quả thống kê được lưu trong summary.tsv.

Xuất dữ liệu vào thư mục mới để bảo toàn
kết quả thực nghiệm đã lưu.

```bash
EXPORT_DIR=$(mktemp -d build/a1-export.XXXXXX)

python3 -B scripts/export_a1.py \
    "$RUN_DIR" "$EXPORT_DIR"

echo "$EXPORT_DIR"
```

Script xuất dữ liệu sẽ dừng nếu các file đích
đã tồn tại.

## 14. Tái tạo biểu đồ

Sử dụng dữ liệu thực nghiệm có sẵn trong repository.

```bash
python3 -B scripts/plot_a1_time.py

python3 -B scripts/plot_a1_scaling.py

python3 -B scripts/plot_a1_comparison.py
```

Các script sử dụng `results/a1/summary.csv`
làm dữ liệu đầu vào.

Khi trực quan hóa một lần thực nghiệm mới,
cần sao lưu bộ dữ liệu cũ và cập nhật các file
trong `results/a1/` trước khi chạy các script trên.

## 15. Dữ liệu thực nghiệm

```text
results/a1/
├── raw.csv
├── summary.csv
├── summary.json
├── comparison.csv
├── environment.json
└── figures/
```

| File | Nội dung |
|---|---|
| raw.csv | 375 lượt đo gốc |
| summary.csv | Thống kê 75 cấu hình |
| summary.json | Kết quả thống kê dạng JSON |
| comparison.csv | 18 nhóm so sánh |
| environment.json | Thông tin môi trường |
| figures/ | Biểu đồ PNG và PDF |

## 16. Danh sách biểu đồ

| Tên biểu đồ | Nội dung |
|---|---|
| a1_computation_time | Thời gian tính toán |
| a1_total_time | Tổng thời gian thực thi |
| a1_speedup | Mức tăng tốc |
| a1_efficiency | Hiệu suất song song |
| a1_simd_gain | Mức cải thiện nhờ SIMD |
| a1_scheduling | So sánh chiến lược lập lịch |
| a1_dispersion | Độ phân tán Min–Max |

Mỗi biểu đồ được xuất dưới hai định dạng.

- PNG độ phân giải 300 DPI.
- PDF vector phục vụ báo cáo LaTeX.

### Thời gian thực thi

![Computation time](../../results/a1/figures/a1_computation_time.png)

### Tổng thời gian thực thi

![Total time](../../results/a1/figures/a1_total_time.png)

### Speedup

![Speedup](../../results/a1/figures/a1_speedup.png)

### Efficiency

![Efficiency](../../results/a1/figures/a1_efficiency.png)

### Mức cải thiện nhờ SIMD

![SIMD](../../results/a1/figures/a1_simd_gain.png)

### So sánh chiến lược lập lịch

![Scheduling](../../results/a1/figures/a1_scheduling.png)

### Độ phân tán thời gian

![Dispersion](../../results/a1/figures/a1_dispersion.png)

## 17. Kết quả thực nghiệm tiêu biểu

Cấu hình có trung vị thời gian tính toán thấp nhất
trên mỗi kích thước vector.

| N | Phương pháp | Luồng | Thời gian (ms) | Speedup | Efficiency |
|---:|---|---:|---:|---:|---:|
| 10.000 | SIMD | 4 | 0,001368 | 3,4759x | 86,90% |
| 1.000.000 | Guided | 12 | 0,137229 | 4,7780x | 39,82% |
| 10.000.000 | Guided | 8 | 3,252796 | 2,2338x | 27,92% |

### 17.1. So sánh SIMD

Trong 18 nhóm so sánh cùng kích thước vector và
cùng số luồng, SIMD có trung vị thời gian thấp hơn
Static ở 16 nhóm.

### 17.2. So sánh chiến lược lập lịch

| Chiến lược | Số nhóm có thời gian thấp nhất |
|---|---:|
| Static | 7/18 |
| Dynamic | 2/18 |
| Guided | 9/18 |

### 17.3. Nhận xét

- Static chiếm ưu thế với kích thước vector nhỏ.
- Guided đạt kết quả tốt trong nhiều cấu hình dữ liệu lớn.
- SIMD cải thiện thời gian trong phần lớn cấu hình khảo sát.
- Tăng số luồng không đảm bảo thời gian thực thi luôn giảm.
- Chi phí khởi tạo dữ liệu có thể làm giảm mức tăng tốc
  của toàn chương trình.

Các nhận xét trên được rút ra từ môi trường thực nghiệm
của nhóm và có thể thay đổi trên hệ thống khác.

Một số cấu hình có khoảng Min–Max lớn, đặc biệt
với vector nhỏ và số luồng cao. Cần xem xét độ phân tán
trước khi kết luận về hiệu năng.

## 18. Tài liệu tham khảo

1. [OpenMP Specifications](https://www.openmp.org/specifications/)
2. [GCC OpenMP Runtime Library](https://gcc.gnu.org/onlinedocs/libgomp/)
3. [Intel Intrinsics Guide](https://www.intel.com/content/www/us/en/docs/intrinsics-guide/index.html)
4. [Matplotlib Documentation](https://matplotlib.org/stable/)
5. [Ian Foster — Designing and Building Parallel Programs](https://www.mcs.anl.gov/~itf/dbpp/)
