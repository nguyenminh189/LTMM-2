#include <stdio.h>

const int IP[64] = {
    58, 50, 42, 34, 26, 18, 10,  2,
    60, 52, 44, 36, 28, 20, 12,  4,
    62, 54, 46, 38, 30, 22, 14,  6,
    64, 56, 48, 40, 32, 24, 16,  8,
    57, 49, 41, 33, 25, 17,  9,  1,
    59, 51, 43, 35, 27, 19, 11,  3,
    61, 53, 45, 37, 29, 21, 13,  5,
    63, 55, 47, 39, 31, 23, 15,  7,
};

const int E[48] = {
    32,  1,  2,  3,  4,  5,
     4,  5,  6,  7,  8,  9,
     8,  9, 10, 11, 12, 13,
    12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21,
    20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29,
    28, 29, 30, 31, 32,  1,
};

const int P[32] = {
    16,  7, 20, 21, 29, 12, 28, 17,
     1, 15, 23, 26,  5, 18, 31, 10,
     2,  8, 24, 14, 32, 27,  3,  9,
    19, 13, 30,  6, 22, 11,  4, 25,
};

void permute(const int in[], int out[], const int table[], int n) {
    int i;
    for (i = 0; i < n; i++) out[i] = in[table[i]-1];
}

void print_table(const char name[], const int a[], int n, int cols, char prefix) {
    int i;
    printf("%s\n", name);
    for (i = 0; i < n; i++) {
        printf("%c%-3d", prefix, a[i]);
        if ((i+1) % cols == 0) printf("\n");
    }
    printf("\n");
}

int is_permutation(const int a[], int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        if (a[i] < 0 || a[i] >= n) return 0;
        for (j = i+1; j < n; j++) if (a[i] == a[j]) return 0;
    }
    return 1;
}

int main(void) {
    int bits[64], block[64], l[32], r[32], el[48], er[48];
    int s[32], output[32], i;
    for (i = 0; i < 64; i++) bits[i] = i;
    permute(bits, block, IP, 64);
    for (i = 0; i < 32; i++) { l[i] = block[i]; r[i] = block[32+i]; s[i] = i; }
    print_table("IP", block, 64, 8, 'b');
    permute(l, el, E, 48);
    permute(r, er, E, 48);
    print_table("E(L0) - bai viet tay", el, 48, 6, 'b');
    print_table("E(R0) - vong 1 DES", er, 48, 6, 'b');
    permute(s, output, P, 32);
    print_table("P(S)", output, 32, 8, 's');
    if (!is_permutation(block, 64) || !is_permutation(output, 32)) {
        printf("Kiem tra hoan vi: FAIL\n"); return 1;
    }

    for (i = 0; i < 48; i++) {
        int j, found = 0;
        for (j = 0; j < 32; j++) if (er[i] == r[j]) found = 1;
        if (!found) return 1;
    }
    printf("Kiem tra tinh hop le cua hoan vi: PASS\n");
    return 0;
}
