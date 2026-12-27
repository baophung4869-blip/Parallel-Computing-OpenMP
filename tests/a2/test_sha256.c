/* Four fixed vectors adapted from TTSS/code/test_sha256_shani.c.
 * Verify the portable reference function on NUL-terminated strings.
 */
#include "sha256.h"
#include <stdio.h>
#include <string.h>

static int failures;

static void check_vector(const char *in, const char *expected, const char *label) {
    char got[65] = {0};
    sha256_hash(in, got);
    int ok = memcmp(got, expected, sizeof got) == 0;
    printf("%s: %s\n", label, ok ? "PASS" : "FAIL");
    failures += !ok;
}

int main(void) {
    check_vector("",
        "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855", "rong");
    check_vector("abc",
        "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad", "abc");
    check_vector("123456",
        "8d969eef6ecad3c29a3a629280e686cf0c3f5d5a86aff3ca12020c923adc6c92", "123456");
    check_vector("The quick brown fox jumps over the lazy dog",
        "d7a8fbb307d7809469ca9abcb0082e4f8d5651e46d3cdb762d02d0bf37c9e592", "pangram");
    return failures != 0;
}
