/* brute_cuda.cu
 * ======================================================================
 * Brute force SHA-256 tren GPU - BAN TOI UU KICH (ke thua brute_cuda2).
 *
 * Qua thuc nghiem: bản 2 da thuan COMPUTE-BOUND (ep occupancy khong lam
 * nhanh them), tuc nut co chai nam o CHINH cac phep tinh trong 64 vong
 * SHA-256. Vi vay ban 3 nham GIAM SO LENH moi vong bang cac vi tối ưu
 * (van giu charset B=62 va anh xa co so B khop het mapping.c):
 *
 *   (6) Ch/Maj viet gon hon (it phep tinh hon, va de trinh bien dich gom
 *       vao 1 lenh logic 3-ngo LOP3 cua GPU Ampere):
 *         Ch(e,f,g)  = g ^ (e & (f ^ g))          -- bo phep NOT
 *         Maj(a,b,c) = (a & b) | (c & (a | b))
 *   (7) Xoay bit bang __funnelshift_r (1 lenh SHF phan cung) thay cho
 *       ghep (x>>n)|(x<<(32-n)).
 *   (8) Con tro ket qua danh dau __restrict__ (giup trinh bien dich sinh
 *       ma tot hon, khong lo trung dia chi).
 *
 * Giu lai moi cai tien cua ban 2: (1) bot doc co found, (2) grid theo so SM,
 * (3) lich bam 16 tu cua so truot + unroll, (4) chia doan + odometer bo
 * chia/mod, (5) template theo do dai L (lich bam nam hoan toan trong thanh ghi).
 *
 * DAU VAO: brute_cuda3 <hash_hex_64> <L>   (do dai co dinh, 1..10)
 * BIEN DICH: nvcc -O2 -arch=sm_86 -o brute_cuda3 brute_cuda3.cu
 * ======================================================================
 */

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <math.h>
#include <cuda_runtime.h>

#define MAX_LEN_OPT 10
#define CHECK_MASK  2047

static const char HOST_CHARSET[] =
    "abcdefghijklmnopqrstuvwxyz"
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "0123456789";
//    "!@#$%^&*()-_=+[]{};:,.<>?/";

__constant__ char     d_charset[128];
__constant__ int      d_B;
__constant__ uint32_t d_target[8];

__constant__ uint32_t d_K[64] = {
    0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,
    0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
    0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,
    0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
    0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,
    0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
    0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,
    0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
    0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,
    0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
    0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,
    0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
    0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,
    0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
    0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,
    0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
};

/* Cai tien 7: xoay phai 32-bit bang 1 lenh funnel-shift phan cung. */
__device__ __forceinline__ uint32_t rotr(uint32_t x, int n) {
    return __funnelshift_r(x, x, n);
}

/* ---------------------------------------------------------------------
 * SHA-256 cho ung vien do dai L co dinh luc bien dich, lich bam nam trong
 * thanh ghi; them Ch/Maj gon (cai tien 6) va rotr funnel-shift (cai tien 7).
 * --------------------------------------------------------------------- */
template<int L>
__device__ void sha256_hash_candidate(const int d[L], uint32_t out[8]) {
    uint32_t w[16];
    #pragma unroll
    for (int i = 0; i < 16; i++) w[i] = 0;

    #pragma unroll
    for (int pos = 0; pos < L; pos++) {
        uint32_t ch = (uint32_t)(unsigned char)d_charset[d[pos]];
        w[pos >> 2] |= ch << (24 - 8 * (pos & 3));
    }
    w[L >> 2] |= (uint32_t)0x80 << (24 - 8 * (L & 3));
    w[15] = (uint32_t)(L * 8);

    uint32_t a=0x6a09e667, b=0xbb67ae85, c=0x3c6ef372, dd=0xa54ff53a;
    uint32_t e=0x510e527f, f=0x9b05688c, g=0x1f83d9ab, h=0x5be0cd19;

    #pragma unroll
    for (int i = 0; i < 64; i++) {
        uint32_t wi;
        if (i < 16) {
            wi = w[i];
        } else {
            uint32_t w15 = w[(i + 1)  & 15];
            uint32_t w2  = w[(i + 14) & 15];
            uint32_t s0  = rotr(w15,7) ^ rotr(w15,18) ^ (w15 >> 3);
            uint32_t s1  = rotr(w2,17) ^ rotr(w2,19) ^ (w2 >> 10);
            wi = w[i & 15] + s0 + w[(i + 9) & 15] + s1;
            w[i & 15] = wi;
        }
        uint32_t S1  = rotr(e,6) ^ rotr(e,11) ^ rotr(e,25);
        uint32_t ch  = g ^ (e & (f ^ g));            /* Ch gon (cai tien 6) */
        uint32_t t1  = h + S1 + ch + d_K[i] + wi;
        uint32_t S0  = rotr(a,2) ^ rotr(a,13) ^ rotr(a,22);
        uint32_t maj = (a & b) | (c & (a | b));      /* Maj gon (cai tien 6) */
        uint32_t t2  = S0 + maj;
        h=g; g=f; f=e; e=dd+t1; dd=c; c=b; b=a; a=t1+t2;
    }

    out[0]=0x6a09e667+a; out[1]=0xbb67ae85+b; out[2]=0x3c6ef372+c; out[3]=0xa54ff53a+dd;
    out[4]=0x510e527f+e; out[5]=0x9b05688c+f; out[6]=0x1f83d9ab+g; out[7]=0x5be0cd19+h;
}

/* KERNEL (giong ban 2) - them __restrict__ cho con tro ket qua (cai tien 8). */
template<int L>
__global__ void brute_kernel(uint64_t total_L,
                             int *__restrict__ found,
                             unsigned char *__restrict__ found_str,
                             int *__restrict__ found_len) {
    uint64_t numThreads = (uint64_t)gridDim.x * blockDim.x;
    uint64_t tid        = (uint64_t)blockIdx.x * blockDim.x + threadIdx.x;

    uint64_t slice = (total_L + numThreads - 1) / numThreads;
    uint64_t start = tid * slice;
    if (start >= total_L) return;
    uint64_t end = start + slice;
    if (end > total_L) end = total_L;

    int B = d_B;
    int d[L];
    uint64_t x = start;
    #pragma unroll
    for (int pos = 0; pos < L; pos++) { d[pos] = (int)(x % B); x /= B; }

    uint32_t hsh[8];
    uint64_t cnt = 0;

    for (uint64_t idx = start; idx < end; idx++) {
        if ((cnt++ & CHECK_MASK) == 0 && *((volatile int *)found)) return;

        sha256_hash_candidate<L>(d, hsh);

        bool match = true;
        #pragma unroll
        for (int i = 0; i < 8; i++)
            if (hsh[i] != d_target[i]) match = false;

        if (match) {
            if (atomicCAS(found, 0, 1) == 0) {
                #pragma unroll
                for (int pos = 0; pos < L; pos++)
                    found_str[pos] = (unsigned char)d_charset[d[pos]];
                *found_len = L;
            }
            return;
        }

        #pragma unroll
        for (int pos = 0; pos < L; pos++) {
            if (++d[pos] < B) break;
            d[pos] = 0;
        }
    }
}

static int parse_hash_hex(const char *hex, uint32_t out[8]) {
    if ((int)strlen(hex) != 64) return 0;
    for (int j = 0; j < 8; j++) {
        unsigned int v;
        if (sscanf(hex + j*8, "%8x", &v) != 1) return 0;
        out[j] = v;
    }
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Cach dung: %s <hash_hex_64> <L>\n", argv[0]);
        return 1;
    }
    const char *hash_hex = argv[1];
    int a = atoi(argv[2]);   /* L co dinh: chi mot do dai */
    int b = a;
    if (a < 1 || a > MAX_LEN_OPT) {
        fprintf(stderr, "Yeu cau 1 <= L <= %d (ban toi uu).\n", MAX_LEN_OPT);
        return 1;
    }

    uint32_t target[8];
    if (!parse_hash_hex(hash_hex, target)) {
        fprintf(stderr, "Hash khong hop le: can dung 64 ky tu hex.\n");
        return 1;
    }

    int B = (int)strlen(HOST_CHARSET);

    uint64_t total = 0;
    for (int L = a; L <= b; L++) {
        uint64_t count = 1;
        for (int i = 0; i < L; i++) count *= (uint64_t)B;
        total += count;
    }
    printf("Charset B = %d | do dai L = %d | tong ung vien = %llu\n",
           B, a, (unsigned long long)total);

    cudaDeviceProp prop;
    cudaGetDeviceProperties(&prop, 0);
    int threads = 256;
    int blocks  = prop.multiProcessorCount * 32;
    printf("GPU %s: %d SM -> %d khoi x %d luong\n",
           prop.name, prop.multiProcessorCount, blocks, threads);

    int           *d_found;
    unsigned char *d_found_str;
    int           *d_found_len;
    cudaMalloc(&d_found,     sizeof(int));
    cudaMalloc(&d_found_str, MAX_LEN_OPT + 1);
    cudaMalloc(&d_found_len, sizeof(int));

    cudaEvent_t s_h2d, e_h2d, s_ker, e_ker, s_d2h, e_d2h;
    cudaEventCreate(&s_h2d); cudaEventCreate(&e_h2d);
    cudaEventCreate(&s_ker); cudaEventCreate(&e_ker);
    cudaEventCreate(&s_d2h); cudaEventCreate(&e_d2h);
    float t_h2d = 0, t_d2h = 0;

    cudaEventRecord(s_h2d);
    cudaMemcpyToSymbol(d_charset, HOST_CHARSET, strlen(HOST_CHARSET) + 1);
    cudaMemcpyToSymbol(d_B,      &B,     sizeof(int));
    cudaMemcpyToSymbol(d_target, target, sizeof(target));
    cudaMemset(d_found,     0, sizeof(int));
    cudaMemset(d_found_len, 0, sizeof(int));
    cudaEventRecord(e_h2d);
    cudaEventSynchronize(e_h2d);
    cudaEventElapsedTime(&t_h2d, s_h2d, e_h2d);

    /* ---- Do kernel: 1 lan khoi dong (bo) + 5 lan do; tinh median & do phan tan ---- */
    #define NWARM 1
    #define NRUN  5
    #define LAUNCH_L(LV) brute_kernel<LV><<<blocks, threads>>>(total, d_found, d_found_str, d_found_len)
    #define RUN_KERNEL() do { switch (a) {                                   \
        case 1:  LAUNCH_L(1);  break;  case 2:  LAUNCH_L(2);  break;         \
        case 3:  LAUNCH_L(3);  break;  case 4:  LAUNCH_L(4);  break;         \
        case 5:  LAUNCH_L(5);  break;  case 6:  LAUNCH_L(6);  break;         \
        case 7:  LAUNCH_L(7);  break;  case 8:  LAUNCH_L(8);  break;         \
        case 9:  LAUNCH_L(9);  break;  case 10: LAUNCH_L(10); break;         \
        default: break; } } while (0)

    float ker_runs[NRUN];
    for (int r = 0; r < NWARM + NRUN; r++) {
        /* reset co found moi lan, neu khong lan sau se thay found=1 va thoat ngay */
        cudaMemset(d_found,     0, sizeof(int));
        cudaMemset(d_found_len, 0, sizeof(int));
        cudaDeviceSynchronize();

        cudaEventRecord(s_ker);
        RUN_KERNEL();
        cudaEventRecord(e_ker);
        cudaEventSynchronize(e_ker);

        cudaError_t err = cudaGetLastError();
        if (err != cudaSuccess) {
            fprintf(stderr, "Loi kernel: %s\n", cudaGetErrorString(err));
            return 1;
        }
        float t = 0;
        cudaEventElapsedTime(&t, s_ker, e_ker);
        if (r >= NWARM) ker_runs[r - NWARM] = t;
    }
    #undef RUN_KERNEL
    #undef LAUNCH_L

    /* ket qua tim thay (lay tu lan chay cuoi cung) */
    int found = 0, found_len = 0;
    unsigned char found_str[MAX_LEN_OPT + 1];
    cudaEventRecord(s_d2h);
    cudaMemcpy(&found,     d_found,     sizeof(int),     cudaMemcpyDeviceToHost);
    cudaMemcpy(&found_len, d_found_len, sizeof(int),     cudaMemcpyDeviceToHost);
    cudaMemcpy(found_str,  d_found_str, MAX_LEN_OPT + 1, cudaMemcpyDeviceToHost);
    cudaEventRecord(e_d2h);
    cudaEventSynchronize(e_d2h);
    cudaEventElapsedTime(&t_d2h, s_d2h, e_d2h);

    if (found) {
        found_str[found_len] = '\0';
        printf("TIM THAY mat khau: %s\n", (char *)found_str);
    } else {
        printf("KHONG tim thay trong khoang do dai [%d, %d].\n", a, b);
    }

    /* ---- Thong ke thoi gian kernel tren NRUN lan do ---- */
    float srt[NRUN];
    for (int i = 0; i < NRUN; i++) srt[i] = ker_runs[i];
    for (int i = 0; i < NRUN; i++)                 /* sap xep tang dan (n nho, bubble) */
        for (int j = i + 1; j < NRUN; j++)
            if (srt[j] < srt[i]) { float tmp = srt[i]; srt[i] = srt[j]; srt[j] = tmp; }

    double sum = 0;
    for (int i = 0; i < NRUN; i++) sum += srt[i];
    double mean   = sum / NRUN;
    double median = srt[NRUN / 2];                 /* NRUN=5 -> phan tu giua */
    double vmin   = srt[0];
    double vmax   = srt[NRUN - 1];
    double range  = vmax - vmin;
    /* IQR (phuong phap loai tru trung vi): Q1 = median nua duoi, Q3 = median nua tren */
    double q1  = (srt[0] + srt[1]) / 2.0;
    double q3  = (srt[3] + srt[4]) / 2.0;
    double iqr = q3 - q1;
    /* do lech chuan mau (chia cho n-1) */
    double ss = 0;
    for (int i = 0; i < NRUN; i++) ss += (srt[i] - mean) * (srt[i] - mean);
    double sd = sqrt(ss / (NRUN - 1));
    double thr_med = (double)total / (median / 1000.0) / 1e9;   /* ti ung vien/giay theo median */

    printf("\n--- Thoi gian H2D / D2H (ms, do 1 lan) ---\n");
    printf("(1) Chep len GPU (H2D) : %.3f ms\n", t_h2d);
    printf("(3) Chep ve CPU (D2H)  : %.3f ms\n", t_d2h);

    printf("\n--- Thoi gian kernel: %d lan do (da bo %d lan khoi dong) ---\n", NRUN, NWARM);
    printf("Cac lan (ms)       :");
    for (int i = 0; i < NRUN; i++) printf(" %.3f", ker_runs[i]);
    printf("\n");
    printf("Median             : %.3f ms   (%.3f ti ung vien/giay)\n", median, thr_med);
    printf("Trung binh         : %.3f ms\n", mean);
    printf("Min / Max (range)  : %.3f / %.3f ms   (range %.3f ms)\n", vmin, vmax, range);
    printf("IQR (Q3 - Q1)      : %.3f ms   (Q1=%.3f, Q3=%.3f)\n", iqr, q1, q3);
    printf("Do lech chuan (sd) : %.3f ms   (%.2f%% so voi median)\n",
           sd, (median > 0 ? sd / median * 100.0 : 0.0));

    #undef NWARM
    #undef NRUN

    cudaFree(d_found); cudaFree(d_found_str); cudaFree(d_found_len);
    cudaEventDestroy(s_h2d); cudaEventDestroy(e_h2d);
    cudaEventDestroy(s_ker); cudaEventDestroy(e_ker);
    cudaEventDestroy(s_d2h); cudaEventDestroy(e_d2h);
    return 0;
}
