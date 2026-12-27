#include "mapping.h"
#include <string.h>

/* Charset dùng chung, định nghĩa một nơi duy nhất */
const char CHARSET[] =
    "abcdefghijklmnopqrstuvwxyz"
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "0123456789"
    "!@#$%^&*()-_=+[]{};:,.<>?/";

int charset_size(void) {
    return (int)strlen(CHARSET);
}

void index_to_string(uint64_t idx, int length, char *out) {
    uint64_t B = (uint64_t)charset_size();
    for (int pos = 0; pos < length; pos++) {
        out[pos] = CHARSET[idx % B];
        idx /= B;
    }
    out[length] = '\0';
}

uint64_t total_candidates(int a, int b) {
    uint64_t B = (uint64_t)charset_size();
    uint64_t total = 0;
    for (int L = a; L <= b; L++) {
        uint64_t count = 1;
        for (int i = 0; i < L; i++) count *= B;
        total += count;
    }
    return total;
}

int global_index_to_string(uint64_t gidx, int a, int b, char *out) {
    uint64_t B = (uint64_t)charset_size();
    for (int L = a; L <= b; L++) {
        uint64_t count = 1;
        for (int i = 0; i < L; i++) count *= B;
        if (gidx < count) {          /* gidx thuộc nhóm độ dài L */
            index_to_string(gidx, L, out);
            return L;
        }
        gidx -= count;               /* bỏ qua nhóm độ dài L, sang nhóm sau */
    }
    return -1;                       /* ngoài dải */
}
