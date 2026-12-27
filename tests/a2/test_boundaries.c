/* Adapted from TTSS/code/test_sha256_shani.c and test_sha256_avx2.c.
 * Compare the portable C function with OpenSSL for generated test data.
 * The C interface accepts NUL-terminated strings, not arbitrary buffers.
 */
#include "sha256.h"
#include <openssl/evp.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static uint32_t state = 42;

static uint32_t sample(void) {
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

static int check(const char *text, size_t length, size_t trial) {
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int bytes = 0;
    if (strlen(text) != length ||
        EVP_Digest(text, length, digest, &bytes, EVP_sha256(), NULL) != 1 ||
        bytes != 32) {
        fprintf(stderr, "Reference or input error at trial %zu\n", trial);
        return 1;
    }

    char expected[65], actual[65];
    memset(actual, 0xff, sizeof actual);
    for (unsigned i = 0; i < bytes; ++i)
        snprintf(expected + 2*i, 3, "%02x", (unsigned)digest[i]);
    sha256_hash(text, actual);
    if (memcmp(expected, actual, sizeof actual) != 0) {
        fprintf(stderr, "Mismatch at trial %zu, length %zu\n", trial, length);
        return 1;
    }
    return 0;
}

int main(void) {
    static const size_t edges[] = {
        0,1,2,3,54,55,56,57,62,63,64,65,66,
        118,119,120,121,127,128,129,
        182,183,184,191,192,193,255,256,257,300
    };
    static const char pool[] =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"
        "!@#$%^&*()_+-=[]{};:',.<>/?`~ \t\\\"|";
    char buf[301];
    size_t count = 0;
    for (size_t i = 0; i < sizeof edges / sizeof edges[0]; ++i) {
        size_t n = edges[i];
        for (int rep = 0; rep < 50; ++rep) {
            for (size_t j = 0; j < n; ++j)
                buf[j] = (char)(1 + sample() % 255);
            buf[n] = 0;
            if (check(buf, n, ++count)) return 1;
        }
    }
    printf("Boundary checks: %zu PASS\n", count);

    for (size_t n = 0; n <= 55; ++n) {
        for (size_t j = 0; j < n; ++j)
            buf[j] = pool[sample() % (sizeof pool - 1)];
        buf[n] = 0;
        if (check(buf, n, ++count)) return 1;
    }
    puts("Short ASCII checks: 56 PASS");

    for (int i = 0; i < 20000; ++i) {
        size_t n = sample() % sizeof buf;
        for (size_t j = 0; j < n; ++j)
            buf[j] = (char)(1 + sample() % 255);
        buf[n] = 0;
        if (check(buf, n, ++count)) return 1;
    }
    printf("OpenSSL cross-checks: %zu PASS (seed 42)\n", count);
    return 0;
}
