/* ============================================================================
 * brute_cuda_v3.cu  —  Brute force SHA-256 trên GPU (CUDA), VERSION 2 (tối ưu lịch băm).
 *   (Tên file giữ "v3" theo quy ước code; trên slide gọi là "Version 2".)
 *
 *   Đầu vào : (1) hash mục tiêu  — chuỗi hex 64 ký tự
 *             (2) độ dài L       — số ký tự của mật khẩu cần tìm (1..10)
 *   Đầu ra  : mật khẩu p sao cho SHA-256(p) = hash mục tiêu (nếu có).
 *
 *   Ý tưởng (CHỈ tối ưu LỊCH BĂM — phần còn lại GIỮ NGUYÊN như Version 1):
 *     - Vẫn chia khoảng liên tiếp + quay số (odometer) như Version 1.
 *     - Lịch băm: THAY mảng w[64] bằng CỬA SỔ TRƯỢT w[16] (ring buffer).
 *       w[i] chỉ phụ thuộc 4 từ gần nhất (i-2, i-7, i-15, i-16) → chỉ cần giữ
 *       16 từ quay vòng theo (i & 15).
 *     - Mảng nhỏ (16 từ = 64 byte), chỉ số tĩnh/gọn → trình biên dịch GIỮ ĐƯỢC
 *       TRONG THANH GHI, bỏ hẳn local memory → băm nhanh hơn. 64 vòng nén GIỮ NGUYÊN.
 *
 *   Tập ký tự B = 62: a–z, A–Z, 0–9.
 *
 *   Biên dịch : nvcc -O2 -arch=sm_86 -o brute_cuda_v3 brute_cuda_v3.cu
 *   Chạy      : brute_cuda_v3 <hash_hex_64> <L>
 *   Ví dụ     : brute_cuda_v3 ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad 3
 * ========================================================================== */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cuda_runtime.h>

#define B        62      /* kích thước tập ký tự */
#define MAX_LEN  10      /* độ dài tối đa (để B^L còn vừa uint64) */
#define NRUNS    6       /* chạy 6 vòng, bỏ vòng đầu, lấy TB 5 vòng sau */

/* -------- Hằng số dùng chung trên device (bộ nhớ constant) ---------------- */
__constant__ uint32_t d_K[64] = {
    0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5, 0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
    0xd807aa98,0x12835b01,0x243185be,0x550c7dc3, 0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
    0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc, 0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
    0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7, 0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
    0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13, 0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
    0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3, 0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
    0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5, 0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
    0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208, 0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
};

__constant__ char d_charset[B + 1] =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

__constant__ uint32_t d_target[8];   /* hash mục tiêu, 8 từ 32-bit (big-endian) */

#define ROTR(x, n) (((x) >> (n)) | ((x) << (32 - (n))))

/* -------- SHA-256 trên device: LỊCH BĂM dùng CỬA SỔ TRƯỢT w[16] ----------- */
/* Khác Version 1 DUY NHẤT ở chỗ này: w[16] (64 byte) thay cho w[64]. */
__device__ void sha256_device(const unsigned char *msg, int len, uint32_t out[8]) {
    uint32_t state[8] = { 0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
                          0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19 };
    unsigned char block[64];
    for (int i = 0; i < 64; i++)  block[i] = 0;
    for (int i = 0; i < len; i++) block[i] = msg[i];
    block[len] = 0x80;                                   /* bit 1 kết thúc thông điệp */
    uint64_t bitlen = (uint64_t)len * 8;                 /* độ dài tính bằng bit */
    for (int i = 0; i < 8; i++) block[63 - i] = (unsigned char)(bitlen >> (8 * i));

    uint32_t w[16];                                      /* <-- CHỈ 16 TỪ (cửa sổ trượt) */
    for (int i = 0; i < 16; i++)
        w[i] = ((uint32_t)block[i*4] << 24) | ((uint32_t)block[i*4+1] << 16) |
               ((uint32_t)block[i*4+2] << 8) |  (uint32_t)block[i*4+3];

    uint32_t a=state[0],b=state[1],c=state[2],d=state[3];
    uint32_t e=state[4],f=state[5],g=state[6],h=state[7];
    for (int i = 0; i < 64; i++) {                       /* 64 vòng nén (GIỮ NGUYÊN) */
        uint32_t wi;
        if (i < 16) {
            wi = w[i];
        } else {
            /* cập nhật tại chỗ: w[i&15] đang giữ w[i-16] */
            uint32_t w15 = w[(i + 1)  & 15];             /* w[i-15] */
            uint32_t w2  = w[(i + 14) & 15];             /* w[i-2]  */
            uint32_t s0  = ROTR(w15,7) ^ ROTR(w15,18) ^ (w15 >> 3);
            uint32_t s1  = ROTR(w2,17) ^ ROTR(w2,19) ^ (w2 >> 10);
            w[i & 15] += s0 + w[(i + 9) & 15] + s1;      /* + w[i-7] */
            wi = w[i & 15];
        }
        uint32_t S1 = ROTR(e,6) ^ ROTR(e,11) ^ ROTR(e,25);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = h + S1 + ch + d_K[i] + wi;
        uint32_t S0 = ROTR(a,2) ^ ROTR(a,13) ^ ROTR(a,22);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t t2 = S0 + maj;
        h=g; g=f; f=e; e=d+t1; d=c; c=b; b=a; a=t1+t2;
    }
    out[0]=state[0]+a; out[1]=state[1]+b; out[2]=state[2]+c; out[3]=state[3]+d;
    out[4]=state[4]+e; out[5]=state[5]+f; out[6]=state[6]+g; out[7]=state[7]+h;
}

/* -------- Kernel brute force: chia khoảng liên tiếp + quay số (như V1) ----- */
__global__ void brute_kernel(int L, uint64_t total,
                             int *found, unsigned char *found_str, int *found_len) {
    uint64_t nThreads = (uint64_t)gridDim.x * blockDim.x;
    uint64_t tid      = (uint64_t)blockIdx.x * blockDim.x + threadIdx.x;
    uint64_t slice    = (total + nThreads - 1) / nThreads;   /* số ứng viên mỗi luồng */
    uint64_t start    = tid * slice;
    if (start >= total) return;
    uint64_t end      = start + slice;
    if (end > total) end = total;

    /* --- Dựng chuỗi ĐẦU đoạn: lần chia/mod DUY NHẤT của luồng này --- */
    int           dig[MAX_LEN];
    unsigned char cand[MAX_LEN];
    {
        uint64_t t = start;
        for (int pos = 0; pos < L; pos++) {
            dig[pos] = (int)(t % B);
            cand[pos] = (unsigned char)d_charset[dig[pos]];
            t /= B;
        }
    }

    for (uint64_t gidx = start; gidx < end; gidx++) {
        if (*((volatile int *)found)) return;            /* đã có luồng khác tìm thấy */

        uint32_t h[8];
        sha256_device(cand, L, h);

        bool match = true;
        for (int i = 0; i < 8; i++) if (h[i] != d_target[i]) { match = false; break; }

        if (match) {                                     /* khớp hash mục tiêu */
            if (atomicCAS(found, 0, 1) == 0) {
                for (int i = 0; i < L; i++) found_str[i] = cand[i];
                *found_len = L;
            }
            return;
        }

        /* --- QUAY SỐ sang ứng viên kế: KHÔNG chia/mod --- */
        for (int pos = 0; pos < L; pos++) {
            if (++dig[pos] < B) {
                cand[pos] = (unsigned char)d_charset[dig[pos]];
                break;
            }
            dig[pos] = 0;
            cand[pos] = (unsigned char)d_charset[0];
        }
    }
}

/* ---------------------------- Tiện ích host ------------------------------- */
#define CUDA_CHECK(call) do {                                               \
    cudaError_t _e = (call);                                                \
    if (_e != cudaSuccess) {                                                \
        fprintf(stderr, "Loi CUDA %s:%d: %s\n", __FILE__, __LINE__,         \
                cudaGetErrorString(_e));                                    \
        exit(1);                                                            \
    }                                                                       \
} while (0)

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr,
            "Cach dung: %s <hash_hex_64> <L>\n"
            "  <hash_hex_64> : hash muc tieu, 64 ky tu hex\n"
            "  <L>           : do dai mat khau (1..%d)\n", argv[0], MAX_LEN);
        return 1;
    }

    if (strlen(argv[1]) != 64) {
        fprintf(stderr, "Loi: hash muc tieu phai dai dung 64 ky tu hex.\n");
        return 1;
    }
    uint32_t target[8];
    for (int j = 0; j < 8; j++) {
        char word[9];
        memcpy(word, argv[1] + j * 8, 8);
        word[8] = '\0';
        char *endp = NULL;
        target[j] = (uint32_t)strtoul(word, &endp, 16);
        if (endp != word + 8) {
            fprintf(stderr, "Loi: hash muc tieu khong phai hex hop le.\n");
            return 1;
        }
    }

    int L = atoi(argv[2]);
    if (L < 1 || L > MAX_LEN) {
        fprintf(stderr, "Loi: do dai L phai trong khoang 1..%d.\n", MAX_LEN);
        return 1;
    }

    uint64_t total = 1;
    for (int i = 0; i < L; i++) total *= (uint64_t)B;    /* B^L */

    int dev = 0; cudaDeviceProp prop;
    CUDA_CHECK(cudaGetDevice(&dev));
    CUDA_CHECK(cudaGetDeviceProperties(&prop, dev));
    int threads = 256;
    int blocks  = prop.multiProcessorCount * 32;

    printf("GPU           : %s (%d SM)\n", prop.name, prop.multiProcessorCount);
    printf("Hash muc tieu : %s\n", argv[1]);
    printf("Do dai L      : %d  (B = %d)\n", L, B);
    printf("So ung vien   : B^L = %llu\n", (unsigned long long)total);
    printf("Cau hinh      : %d khoi x %d luong\n", blocks, threads);
    printf("Dang do (VERSION 2, toi uu lich bam w[16]) — chay %d vong (bo vong dau)...\n", NRUNS);

    CUDA_CHECK(cudaMemcpyToSymbol(d_target, target, sizeof(target)));
    int           *d_found;
    unsigned char *d_found_str;
    int           *d_found_len;
    CUDA_CHECK(cudaMalloc(&d_found,     sizeof(int)));
    CUDA_CHECK(cudaMalloc(&d_found_str, MAX_LEN));
    CUDA_CHECK(cudaMalloc(&d_found_len, sizeof(int)));

    cudaEvent_t t0, t1;
    CUDA_CHECK(cudaEventCreate(&t0));
    CUDA_CHECK(cudaEventCreate(&t1));

    double times[NRUNS];
    for (int run = 0; run < NRUNS; run++) {
        CUDA_CHECK(cudaMemset(d_found,     0, sizeof(int)));
        CUDA_CHECK(cudaMemset(d_found_len, 0, sizeof(int)));

        CUDA_CHECK(cudaEventRecord(t0));
        brute_kernel<<<blocks, threads>>>(L, total, d_found, d_found_str, d_found_len);
        CUDA_CHECK(cudaEventRecord(t1));
        CUDA_CHECK(cudaEventSynchronize(t1));
        CUDA_CHECK(cudaGetLastError());

        float ms_run = 0.0f;
        CUDA_CHECK(cudaEventElapsedTime(&ms_run, t0, t1));
        times[run] = ms_run;
        printf("  Lan %d: %.3f ms\n", run + 1, ms_run);
    }

    double sum = 0.0, sum_wo_first = 0.0;
    for (int i = 0; i < NRUNS; i++) sum += times[i];
    for (int i = 1; i < NRUNS; i++) sum_wo_first += times[i];
    double avg          = sum / NRUNS;
    double avg_wo_first = (NRUNS > 1) ? sum_wo_first / (NRUNS - 1) : avg;

    int           found = 0, found_len = 0;
    unsigned char found_str[MAX_LEN + 1] = {0};
    CUDA_CHECK(cudaMemcpy(&found,     d_found,     sizeof(int), cudaMemcpyDeviceToHost));
    CUDA_CHECK(cudaMemcpy(&found_len, d_found_len, sizeof(int), cudaMemcpyDeviceToHost));
    CUDA_CHECK(cudaMemcpy(found_str,  d_found_str, MAX_LEN,     cudaMemcpyDeviceToHost));

    if (found) { found_str[found_len] = '\0'; printf("\n>>> TIM THAY: \"%s\"\n", found_str); }
    else       { printf("\n>>> Khong tim thay mat khau do dai %d khop hash nay.\n", L); }

    printf("Da chay %d vong, bo vong dau, lay trung binh %d vong sau:\n", NRUNS, NRUNS - 1);
    printf("Thoi gian TB (%d vong sau) : %.3f ms\n", NRUNS - 1, avg_wo_first);
    if (avg_wo_first > 0) printf("Toc do (theo TB)          : %.2f ti ung vien/giay\n",
                        (double)total / (avg_wo_first / 1000.0) / 1e9);

    cudaFree(d_found); cudaFree(d_found_str); cudaFree(d_found_len);
    cudaEventDestroy(t0); cudaEventDestroy(t1);
    return found ? 0 : 2;
}
