/* ============================================================================
 * tuantu.c  —  Brute force SHA-256 TUẦN TỰ (CPU), mật khẩu độ dài L CỐ ĐỊNH.
 *
 *   Đầu vào : (1) hash mục tiêu  — chuỗi hex 64 ký tự
 *             (2) độ dài L       — số ký tự của mật khẩu cần tìm
 *   Đầu ra  : mật khẩu p sao cho SHA-256(p) = hash mục tiêu (nếu có).
 *
 *   Tập ký tự B = 62: a–z, A–Z, 0–9.  Không gian tìm kiếm = B^L.
 *   Kỹ thuật duyệt: "quay số" (odometer) — chỉ đổi ký tự thực sự thay đổi,
 *   không dựng lại cả chuỗi mỗi vòng.
 *
 *   Biên dịch : gcc -O2 tuantu.c -o tuantu
 *   Chạy      : tuantu <hash_hex_64> <L>
 *   Ví dụ     : tuantu ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad 3
 * ========================================================================== */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/* ============================ SHA-256 ===================================== */

static const uint32_t K[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
    0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

#define ROTR(x, n) (((x) >> (n)) | ((x) << (32 - (n))))

/* Xử lý một khối 64 byte, cập nhật 8 từ trạng thái băm. */
static void sha256_process(uint32_t state[8], const uint8_t *block) {
    uint32_t w[64];
    int i;

    for (i = 0; i < 16; i++)                         /* nạp 16 từ */
        w[i] = ((uint32_t)block[i*4]   << 24) | ((uint32_t)block[i*4+1] << 16) |
               ((uint32_t)block[i*4+2] << 8)  |  (uint32_t)block[i*4+3];
    for (i = 16; i < 64; i++) {                      /* mở rộng 64 từ */
        uint32_t s0 = ROTR(w[i-15],7) ^ ROTR(w[i-15],18) ^ (w[i-15] >> 3);
        uint32_t s1 = ROTR(w[i-2],17) ^ ROTR(w[i-2],19) ^ (w[i-2] >> 10);
        w[i] = w[i-16] + s0 + w[i-7] + s1;
    }

    uint32_t a=state[0], b=state[1], c=state[2], d=state[3];
    uint32_t e=state[4], f=state[5], g=state[6], h=state[7];

    for (i = 0; i < 64; i++) {                        /* 64 vòng nén */
        uint32_t S1 = ROTR(e,6) ^ ROTR(e,11) ^ ROTR(e,25);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = h + S1 + ch + K[i] + w[i];
        uint32_t S0 = ROTR(a,2) ^ ROTR(a,13) ^ ROTR(a,22);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t t2 = S0 + maj;
        h=g; g=f; f=e; e=d+t1; d=c; c=b; b=a; a=t1+t2;
    }

    state[0]+=a; state[1]+=b; state[2]+=c; state[3]+=d;
    state[4]+=e; state[5]+=f; state[6]+=g; state[7]+=h;
}

/* Băm một chuỗi C (kết thúc '\0'), xuất 64 ký tự hex thường vào out_hex. */
static void sha256_hash(const char *text, char out_hex[65]) {
    uint32_t state[8] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };

    size_t len = strlen(text);
    uint64_t bitlen = (uint64_t)len * 8;
    size_t i = 0;

    while (len - i >= 64) { sha256_process(state, (const uint8_t *)(text + i)); i += 64; }

    uint8_t block[128];
    size_t rem = len - i, pad_end;
    int j;

    memcpy(block, text + i, rem);
    block[rem] = 0x80;
    if (rem + 1 > 56) { memset(block + rem + 1, 0, 128 - (rem + 1)); pad_end = 128; }
    else              { memset(block + rem + 1, 0,  64 - (rem + 1)); pad_end = 64;  }
    for (j = 0; j < 8; j++) block[pad_end - 1 - j] = (uint8_t)(bitlen >> (8 * j));

    sha256_process(state, block);
    if (pad_end == 128) sha256_process(state, block + 64);

    static const char hexdig[] = "0123456789abcdef";
    for (j = 0; j < 8; j++)
        for (int b2 = 0; b2 < 4; b2++) {
            uint8_t byte = (uint8_t)(state[j] >> (24 - 8 * b2));
            out_hex[j*8 + b2*2]     = hexdig[byte >> 4];
            out_hex[j*8 + b2*2 + 1] = hexdig[byte & 0x0f];
        }
    out_hex[64] = '\0';
}

/* ============================ Charset ===================================== */

static const char CHARSET[] =
    "abcdefghijklmnopqrstuvwxyz"
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "0123456789";                 /* B = 62 */
#define B 62

/* =================== Brute force tuần tự (quay số) ======================== */
/*
 * Tìm mật khẩu độ dài L sao cho SHA-256(mật khẩu) == target.
 *   target    : hash mục tiêu (hex 64 ký tự, chữ thường).
 *   L         : độ dài mật khẩu.
 *   out_found : bộ đệm >= L+1 byte, nhận mật khẩu tìm được.
 *   tried     : (xuất) số ứng viên đã thử.
 * Trả về 1 nếu tìm thấy, 0 nếu duyệt hết B^L mà không khớp.
 */
static int brute_force_sequential(const char *target, int L,
                                  char *out_found, uint64_t *tried) {
    int   *d    = (int *)malloc(sizeof(int) * (size_t)L);  /* chữ số hiện tại */
    char  *cand = (char *)malloc((size_t)L + 1);           /* chuỗi hiện tại  */
    char   hash[65];
    if (!d || !cand) { free(d); free(cand); return -1; }

    for (int i = 0; i < L; i++) { d[i] = 0; cand[i] = CHARSET[0]; }  /* "aaaa…" */
    cand[L] = '\0';

    uint64_t total = 1;
    for (int i = 0; i < L; i++) total *= (uint64_t)B;               /* B^L */

    for (uint64_t idx = 0; idx < total; idx++) {
        sha256_hash(cand, hash);                 /* băm chuỗi hiện tại */
        if (memcmp(hash, target, 64) == 0) {     /* so với hash mục tiêu */
            memcpy(out_found, cand, (size_t)L + 1);
            *tried = idx + 1;
            free(d); free(cand);
            return 1;
        }
        /* Quay số: +1 ở vị trí 0; tràn B thì về 0 và nhớ sang vị trí kế.
         * Phần lớn bước chỉ đổi 1 ký tự -> không dựng lại cả chuỗi. */
        for (int pos = 0; pos < L; pos++) {
            if (++d[pos] < B) { cand[pos] = CHARSET[d[pos]]; break; }
            d[pos] = 0; cand[pos] = CHARSET[0];
        }
    }
    *tried = total;
    free(d); free(cand);
    return 0;
}

/* ================================ main ==================================== */

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr,
            "Cach dung: %s <hash_hex_64> <L>\n"
            "  <hash_hex_64> : hash muc tieu, 64 ky tu hex\n"
            "  <L>           : do dai mat khau can tim\n", argv[0]);
        return 1;
    }

    /* Chuẩn hoá hash mục tiêu về chữ thường + kiểm tra hợp lệ. */
    char target[65];
    if (strlen(argv[1]) != 64) {
        fprintf(stderr, "Loi: hash muc tieu phai dai dung 64 ky tu hex.\n");
        return 1;
    }
    for (int i = 0; i < 64; i++) {
        char c = argv[1][i];
        if (!isxdigit((unsigned char)c)) {
            fprintf(stderr, "Loi: hash muc tieu chua ky tu khong phai hex.\n");
            return 1;
        }
        target[i] = (char)tolower((unsigned char)c);
    }
    target[64] = '\0';

    int L = atoi(argv[2]);
    if (L < 1 || L > 20) {
        fprintf(stderr, "Loi: do dai L phai trong khoang 1..20.\n");
        return 1;
    }

    /* Thông tin không gian tìm kiếm. */
    uint64_t total = 1;
    for (int i = 0; i < L; i++) total *= (uint64_t)B;
    printf("Hash muc tieu : %s\n", target);
    printf("Do dai L      : %d  (B = %d)\n", L, B);
    printf("So ung vien   : B^L = %llu\n", (unsigned long long)total);
    printf("Dang do (tuan tu, quay so)...\n");

    char found[21];
    uint64_t tried = 0;
    clock_t t0 = clock();
    int ok = brute_force_sequential(target, L, found, &tried);
    double ms = (double)(clock() - t0) * 1000.0 / CLOCKS_PER_SEC;

    if (ok == 1) {
        printf("\n>>> TIM THAY: \"%s\"\n", found);
    } else if (ok == 0) {
        printf("\n>>> Khong tim thay mat khau do dai %d khop hash nay.\n", L);
    } else {
        fprintf(stderr, "Loi: khong cap phat duoc bo nho.\n");
        return 1;
    }
    printf("Da thu        : %llu ung vien\n", (unsigned long long)tried);
    printf("Thoi gian     : %.3f ms\n", ms);
    if (ms > 0) printf("Toc do        : %.2f trieu ung vien/giay\n",
                       (double)tried / ms / 1000.0);
    return (ok == 1) ? 0 : 2;
}
