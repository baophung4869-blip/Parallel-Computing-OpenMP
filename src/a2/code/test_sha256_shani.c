/*
 * test_sha256_shani.c  -- Kiem chung doc lap ban SHA-256 SHA-NI (supervisor).
 *
 * 1. Kiem vai gia tri chuan SHA-256 ("", "abc", "123456", pangram).
 * 2. So khop sha256_shani voi sha256_hash tren nhieu input ngau nhien,
 *    do dai tron lan 0..300 (gom nhieu block), >= 20000 phep thu,
 *    kem cac ca bien: 0,55,56,63,64,65,119,120.
 * 3. In tong so phep thu, so sai; thoat != 0 neu co sai lech.
 */
#include "sha256.h"
#include "sha256_shani.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long g_trials = 0;
static unsigned long g_fail = 0;

/* PRNG xorshift64 deterministic de tai lap */
static uint64_t rng_state = 0x123456789abcdef0ULL;
static uint64_t xrand(void) {
    uint64_t x = rng_state;
    x ^= x << 13; x ^= x >> 7; x ^= x << 17;
    rng_state = x;
    return x;
}

/* So khop tren mot buffer do dai len. Chuoi C can '\0'; cac ham dung
 * strlen nen buffer phai khong chua byte 0 o giua (ta chi dung byte 1..255). */
static void check_buf(const char *buf, size_t len, const char *label) {
    char ref[65], got[65];
    sha256_hash(buf, ref);
    sha256_shani(buf, got);
    g_trials++;
    if (strcmp(ref, got) != 0) {
        g_fail++;
        if (g_fail <= 10) {
            printf("  SAI [%s] len=%zu\n    ref  =%s\n    shani=%s\n    in='",
                   label ? label : "?", len, ref, got);
            for (size_t i = 0; i < len && i < 80; i++) {
                unsigned char c = (unsigned char)buf[i];
                if (c >= 32 && c < 127) putchar(c); else printf("\\x%02x", c);
            }
            printf("'\n");
        }
    }
}

static void check_cstr(const char *s, const char *label) {
    check_buf(s, strlen(s), label);
}

/* Kiem vector chuan: so hex shani voi hang so chuan da biet */
static int check_vector(const char *in, const char *expect, const char *label) {
    char got[65];
    sha256_shani(in, got);
    int ok = (strcmp(got, expect) == 0);
    printf("  [%s] \"%s\"\n    shani =%s\n    chuan =%s  -> %s\n",
           label, in, got, expect, ok ? "KHOP" : "KHONG KHOP");
    if (!ok) g_fail++;
    return ok;
}

int main(void) {
    printf("=== Vector chuan SHA-256 ===\n");
    check_vector("",
        "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855", "rong");
    check_vector("abc",
        "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad", "abc");
    check_vector("123456",
        "8d969eef6ecad3c29a3a629280e686cf0c3f5d5a86aff3ca12020c923adc6c92", "123456");
    check_vector("The quick brown fox jumps over the lazy dog",
        "d7a8fbb307d7809469ca9abcb0082e4f8d5651e46d3cdb762d02d0bf37c9e592", "pangram");

    /* Cac vector chuan nay cung bao phu ca bien 1 block vs khong-du-cho-padding. */

    printf("\n=== So khop shani vs tham chieu tren ca bien do dai ===\n");
    /* Ca bien quan trong quanh ranh gioi block (55/56, 63/64/65, 119/120). */
    size_t edge[] = {0,1,2,3,54,55,56,57,62,63,64,65,66,
                     118,119,120,121,127,128,129,
                     182,183,184,191,192,193,255,256,257,300};
    char buf[512];
    for (size_t e = 0; e < sizeof(edge)/sizeof(edge[0]); e++) {
        size_t L = edge[e];
        /* Thu nhieu noi dung ngau nhien cho moi do dai bien */
        for (int rep = 0; rep < 50; rep++) {
            for (size_t i = 0; i < L; i++)
                buf[i] = (char)(1 + (xrand() % 255)); /* byte 1..255, tranh '\0' */
            buf[L] = '\0';
            check_buf(buf, L, "edge");
        }
    }

    printf("\n=== So khop shani vs tham chieu tren input ngau nhien 0..300 ===\n");
    for (int t = 0; t < 20000; t++) {
        size_t L = (size_t)(xrand() % 301); /* 0..300 */
        for (size_t i = 0; i < L; i++)
            buf[i] = (char)(1 + (xrand() % 255));
        buf[L] = '\0';
        check_buf(buf, L, "rand");
    }

    /* Vai chuoi ASCII de doc duoc */
    check_cstr("password", "ascii");
    check_cstr("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa", "55a");   /* 55 */
    check_cstr("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa", "56a");  /* 56 */

    printf("\n=== KET QUA ===\n");
    printf("Tong phep thu : %lu\n", g_trials);
    printf("So sai        : %lu\n", g_fail);
    if (g_fail == 0) {
        printf("KET LUAN      : DAT (shani khop hoan toan ban tham chieu)\n");
        return 0;
    } else {
        printf("KET LUAN      : KHONG DAT (co sai lech)\n");
        return 1;
    }
}
