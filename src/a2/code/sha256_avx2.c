#include "sha256_avx2.h"
#include <immintrin.h>
#include <string.h>

/* 64 hằng số vòng của SHA-256 */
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

#define ROTR(x, n) _mm256_or_si256(_mm256_srli_epi32(x, n), \
                                   _mm256_slli_epi32(x, 32 - (n)))
#define SHR(x, n)  _mm256_srli_epi32(x, n)

static inline __m256i big_Sigma0(__m256i x) {
    return _mm256_xor_si256(_mm256_xor_si256(ROTR(x, 2), ROTR(x, 13)), ROTR(x, 22));
}
static inline __m256i big_Sigma1(__m256i x) {
    return _mm256_xor_si256(_mm256_xor_si256(ROTR(x, 6), ROTR(x, 11)), ROTR(x, 25));
}
static inline __m256i small_sigma0(__m256i x) {
    return _mm256_xor_si256(_mm256_xor_si256(ROTR(x, 7), ROTR(x, 18)), SHR(x, 3));
}
static inline __m256i small_sigma1(__m256i x) {
    return _mm256_xor_si256(_mm256_xor_si256(ROTR(x, 17), ROTR(x, 19)), SHR(x, 10));
}
static inline __m256i Ch(__m256i e, __m256i f, __m256i g) {
    return _mm256_xor_si256(_mm256_and_si256(e, f), _mm256_andnot_si256(e, g));
}
static inline __m256i Maj(__m256i a, __m256i b, __m256i c) {
    return _mm256_xor_si256(
        _mm256_xor_si256(_mm256_and_si256(a, b), _mm256_and_si256(a, c)),
        _mm256_and_si256(b, c));
}

/* Lõi: băm 8 thông điệp, trả về st[word][lane] (8 từ trạng thái × 8 lane) */
static void avx2_core(const char *const msgs[8], const size_t lens[8],
                      uint32_t st[8][8]) {
    uint8_t block[8][64];
    for (int i = 0; i < 8; i++) {
        memset(block[i], 0, 64);
        size_t L = lens[i];
        if (L > 55) L = 55;
        memcpy(block[i], msgs[i], L);
        block[i][L] = 0x80;
        uint64_t bitlen = (uint64_t)lens[i] * 8;
        for (int j = 0; j < 8; j++)
            block[i][63 - j] = (uint8_t)(bitlen >> (8 * j));
    }

    __m256i w[64];
    uint32_t tmp[8];
    for (int t = 0; t < 16; t++) {
        for (int i = 0; i < 8; i++) {
            const uint8_t *p = block[i] + t * 4;
            tmp[i] = ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
                     ((uint32_t)p[2] << 8)  | (uint32_t)p[3];
        }
        w[t] = _mm256_loadu_si256((const __m256i *)tmp);
    }
    for (int t = 16; t < 64; t++) {
        __m256i s0 = small_sigma0(w[t - 15]);
        __m256i s1 = small_sigma1(w[t - 2]);
        w[t] = _mm256_add_epi32(_mm256_add_epi32(w[t - 16], s0),
                                _mm256_add_epi32(w[t - 7], s1));
    }

    __m256i sa = _mm256_set1_epi32((int)0x6a09e667);
    __m256i sb = _mm256_set1_epi32((int)0xbb67ae85);
    __m256i sc = _mm256_set1_epi32((int)0x3c6ef372);
    __m256i sd = _mm256_set1_epi32((int)0xa54ff53a);
    __m256i se = _mm256_set1_epi32((int)0x510e527f);
    __m256i sf = _mm256_set1_epi32((int)0x9b05688c);
    __m256i sg = _mm256_set1_epi32((int)0x1f83d9ab);
    __m256i sh = _mm256_set1_epi32((int)0x5be0cd19);

    __m256i a = sa, b = sb, c = sc, d = sd, e = se, f = sf, g = sg, h = sh;
    for (int t = 0; t < 64; t++) {
        __m256i T1 = _mm256_add_epi32(h, big_Sigma1(e));
        T1 = _mm256_add_epi32(T1, Ch(e, f, g));
        T1 = _mm256_add_epi32(T1, _mm256_set1_epi32((int)K[t]));
        T1 = _mm256_add_epi32(T1, w[t]);
        __m256i T2 = _mm256_add_epi32(big_Sigma0(a), Maj(a, b, c));
        h = g; g = f; f = e;
        e = _mm256_add_epi32(d, T1);
        d = c; c = b; b = a;
        a = _mm256_add_epi32(T1, T2);
    }

    sa = _mm256_add_epi32(sa, a); sb = _mm256_add_epi32(sb, b);
    sc = _mm256_add_epi32(sc, c); sd = _mm256_add_epi32(sd, d);
    se = _mm256_add_epi32(se, e); sf = _mm256_add_epi32(sf, f);
    sg = _mm256_add_epi32(sg, g); sh = _mm256_add_epi32(sh, h);

    _mm256_storeu_si256((__m256i *)st[0], sa);
    _mm256_storeu_si256((__m256i *)st[1], sb);
    _mm256_storeu_si256((__m256i *)st[2], sc);
    _mm256_storeu_si256((__m256i *)st[3], sd);
    _mm256_storeu_si256((__m256i *)st[4], se);
    _mm256_storeu_si256((__m256i *)st[5], sf);
    _mm256_storeu_si256((__m256i *)st[6], sg);
    _mm256_storeu_si256((__m256i *)st[7], sh);
}

void sha256_avx2_8x(const char *const msgs[8], const size_t lens[8],
                    char out_hex[8][65]) {
    uint32_t st[8][8];
    avx2_core(msgs, lens, st);
    static const char hd[] = "0123456789abcdef";
    for (int i = 0; i < 8; i++) {
        for (int wi = 0; wi < 8; wi++) {
            uint32_t v = st[wi][i];
            for (int b4 = 0; b4 < 4; b4++) {
                uint8_t byte = (uint8_t)(v >> (24 - 8 * b4));
                out_hex[i][wi * 8 + b4 * 2]     = hd[byte >> 4];
                out_hex[i][wi * 8 + b4 * 2 + 1] = hd[byte & 0x0f];
            }
        }
        out_hex[i][64] = '\0';
    }
}

void sha256_avx2_8x_words(const char *const msgs[8], const size_t lens[8],
                          uint32_t out[8][8]) {
    uint32_t st[8][8];                 /* st[word][lane] */
    avx2_core(msgs, lens, st);
    for (int i = 0; i < 8; i++)        /* chuyển sang out[lane][word] */
        for (int wi = 0; wi < 8; wi++)
            out[i][wi] = st[wi][i];
}
