/*
 * test_sha256_avx2.c - Kiem chung doc lap ban AVX2 8-way SHA-256.
 * So khop sha256_avx2_8x voi ban tham chieu sha256_hash.
 * Agent giam sat viet, chi doc cac file nguon khac, khong sua.
 */
#include "sha256.h"
#include "sha256_avx2.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Charset de sinh input ngau nhien, bao gom byte "kho" */
static const char POOL[] =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"
    "!@#$%^&*()_+-=[]{};:',.<>/?`~ \t\\\"|";

static int POOL_LEN;

/* So sanh 2 chuoi hex 64 ky tu */
static int hex_eq(const char *x, const char *y) {
    return memcmp(x, y, 64) == 0 && x[64] == '\0' && y[64] == '\0';
}

/* Kiem tra vector chuan da biet */
static int check_known(const char *msg, const char *expected) {
    char ref[65];
    sha256_hash(msg, ref);
    int ok_ref = (strcmp(ref, expected) == 0);

    /* Chay qua AVX2 bang cach nhet vao lane 0, cac lane khac la rong */
    const char *empty = "";
    const char *msgs[8];
    size_t lens[8];
    char out[8][65];
    for (int i = 0; i < 8; i++) { msgs[i] = empty; lens[i] = 0; }
    msgs[3] = msg; lens[3] = strlen(msg);  /* dat o lane 3 de kiem lane khong-0 */
    sha256_avx2_8x(msgs, lens, out);
    int ok_avx = (strcmp(out[3], expected) == 0);

    printf("  \"%s\"\n    ref   = %s  [%s]\n    avx2  = %s  [%s]\n    exp   = %s\n",
           msg, ref, ok_ref ? "OK" : "SAI",
           out[3], ok_avx ? "OK" : "SAI", expected);
    return ok_ref && ok_avx;
}

int main(void) {
    POOL_LEN = (int)strlen(POOL);
    srand(12345);  /* co dinh de tai lap */

    int fail = 0;

    /* ---- 1. Vector chuan da biet ---- */
    printf("== Vector SHA-256 chuan ==\n");
    int known_ok = 1;
    known_ok &= check_known("",
        "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    known_ok &= check_known("abc",
        "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    known_ok &= check_known("123456",
        "8d969eef6ecad3c29a3a629280e686cf0c3f5d5a86aff3ca12020c923adc6c92");
    if (!known_ok) { fail = 1; printf("  -> Vector chuan: SAI\n"); }
    else printf("  -> Vector chuan: tat ca KHOP\n");

    /* ---- 2. Fuzz ngau nhien, do dai tron lan 0..55 ---- */
    const int BATCHES = 2000;          /* 2000 * 8 = 16000 phep thu */
    long total = 0, mism = 0;
    char buf[8][56];                   /* tối đa 55 + '\0' */
    const char *msgs[8];
    size_t lens[8];
    char out[8][65];

    printf("\n== Fuzz ngau nhien (do dai tron lan 0..55) ==\n");
    for (int bt = 0; bt < BATCHES; bt++) {
        for (int i = 0; i < 8; i++) {
            int L;
            /* Chen them cac ca bien vao vai lane dau cua lo dau tien */
            if (bt == 0 && i == 0) L = 0;
            else if (bt == 0 && i == 1) L = 1;
            else if (bt == 0 && i == 2) L = 55;
            else if (bt == 0 && i == 3) L = 54;
            else L = rand() % 56;      /* 0..55, do dai tron lan giua cac lane */
            for (int k = 0; k < L; k++)
                buf[i][k] = POOL[rand() % POOL_LEN];
            buf[i][L] = '\0';
            msgs[i] = buf[i];
            lens[i] = (size_t)L;
        }

        sha256_avx2_8x(msgs, lens, out);

        for (int i = 0; i < 8; i++) {
            char ref[65];
            sha256_hash(buf[i], ref);
            total++;
            if (!hex_eq(ref, out[i])) {
                mism++;
                if (mism <= 10) {
                    printf("  SAI [len=%zu] input=\"%s\"\n    avx2 = %s\n    ref  = %s\n",
                           lens[i], buf[i], out[i], ref);
                }
            }
        }
    }

    printf("\n== Ket qua ==\n");
    printf("  Tong so phep thu : %ld\n", total);
    printf("  So sai           : %ld\n", mism);
    printf("  Vector chuan     : %s\n", known_ok ? "KHOP" : "SAI");

    if (mism != 0 || !known_ok) fail = 1;

    printf("\n  KET LUAN: ban AVX2 %s\n", fail ? "KHONG DAT" : "DAT");
    return fail ? 1 : 0;
}
