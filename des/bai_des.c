#include <stdio.h>

// Cac bang DES danh so tu 1.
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

const int FP[64] = {
    40,  8, 48, 16, 56, 24, 64, 32,
    39,  7, 47, 15, 55, 23, 63, 31,
    38,  6, 46, 14, 54, 22, 62, 30,
    37,  5, 45, 13, 53, 21, 61, 29,
    36,  4, 44, 12, 52, 20, 60, 28,
    35,  3, 43, 11, 51, 19, 59, 27,
    34,  2, 42, 10, 50, 18, 58, 26,
    33,  1, 41,  9, 49, 17, 57, 25,
};

const int PC1[56] = {
    57, 49, 41, 33, 25, 17,  9,
     1, 58, 50, 42, 34, 26, 18,
    10,  2, 59, 51, 43, 35, 27,
    19, 11,  3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,
     7, 62, 54, 46, 38, 30, 22,
    14,  6, 61, 53, 45, 37, 29,
    21, 13,  5, 28, 20, 12,  4,
};

const int PC2[48] = {
    14, 17, 11, 24,  1,  5,
     3, 28, 15,  6, 21, 10,
    23, 19, 12,  4, 26,  8,
    16,  7, 27, 20, 13,  2,
    41, 52, 31, 37, 47, 55,
    30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53,
    46, 42, 50, 36, 29, 32,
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

const int SHIFTS[16] = {
     1,  1,  2,  2,  2,  2,  2,  2,
     1,  2,  2,  2,  2,  2,  2,  1,
};

const int S_BOX[8][4][16] = {
    {
        {14,  4, 13,  1,  2, 15, 11,  8,  3, 10,  6, 12,  5,  9,  0,  7},
        { 0, 15,  7,  4, 14,  2, 13,  1, 10,  6, 12, 11,  9,  5,  3,  8},
        { 4,  1, 14,  8, 13,  6,  2, 11, 15, 12,  9,  7,  3, 10,  5,  0},
        {15, 12,  8,  2,  4,  9,  1,  7,  5, 11,  3, 14, 10,  0,  6, 13},
    },
    {
        {15,  1,  8, 14,  6, 11,  3,  4,  9,  7,  2, 13, 12,  0,  5, 10},
        { 3, 13,  4,  7, 15,  2,  8, 14, 12,  0,  1, 10,  6,  9, 11,  5},
        { 0, 14,  7, 11, 10,  4, 13,  1,  5,  8, 12,  6,  9,  3,  2, 15},
        {13,  8, 10,  1,  3, 15,  4,  2, 11,  6,  7, 12,  0,  5, 14,  9},
    },
    {
        {10,  0,  9, 14,  6,  3, 15,  5,  1, 13, 12,  7, 11,  4,  2,  8},
        {13,  7,  0,  9,  3,  4,  6, 10,  2,  8,  5, 14, 12, 11, 15,  1},
        {13,  6,  4,  9,  8, 15,  3,  0, 11,  1,  2, 12,  5, 10, 14,  7},
        { 1, 10, 13,  0,  6,  9,  8,  7,  4, 15, 14,  3, 11,  5,  2, 12},
    },
    {
        { 7, 13, 14,  3,  0,  6,  9, 10,  1,  2,  8,  5, 11, 12,  4, 15},
        {13,  8, 11,  5,  6, 15,  0,  3,  4,  7,  2, 12,  1, 10, 14,  9},
        {10,  6,  9,  0, 12, 11,  7, 13, 15,  1,  3, 14,  5,  2,  8,  4},
        { 3, 15,  0,  6, 10,  1, 13,  8,  9,  4,  5, 11, 12,  7,  2, 14},
    },
    {
        { 2, 12,  4,  1,  7, 10, 11,  6,  8,  5,  3, 15, 13,  0, 14,  9},
        {14, 11,  2, 12,  4,  7, 13,  1,  5,  0, 15, 10,  3,  9,  8,  6},
        { 4,  2,  1, 11, 10, 13,  7,  8, 15,  9, 12,  5,  6,  3,  0, 14},
        {11,  8, 12,  7,  1, 14,  2, 13,  6, 15,  0,  9, 10,  4,  5,  3},
    },
    {
        {12,  1, 10, 15,  9,  2,  6,  8,  0, 13,  3,  4, 14,  7,  5, 11},
        {10, 15,  4,  2,  7, 12,  9,  5,  6,  1, 13, 14,  0, 11,  3,  8},
        { 9, 14, 15,  5,  2,  8, 12,  3,  7,  0,  4, 10,  1, 13, 11,  6},
        { 4,  3,  2, 12,  9,  5, 15, 10, 11, 14,  1,  7,  6,  0,  8, 13},
    },
    {
        { 4, 11,  2, 14, 15,  0,  8, 13,  3, 12,  9,  7,  5, 10,  6,  1},
        {13,  0, 11,  7,  4,  9,  1, 10, 14,  3,  5, 12,  2, 15,  8,  6},
        { 1,  4, 11, 13, 12,  3,  7, 14, 10, 15,  6,  8,  0,  5,  9,  2},
        { 6, 11, 13,  8,  1,  4, 10,  7,  9,  5,  0, 15, 14,  2,  3, 12},
    },
    {
        {13,  2,  8,  4,  6, 15, 11,  1, 10,  9,  3, 14,  5,  0, 12,  7},
        { 1, 15, 13,  8, 10,  3,  7,  4, 12,  5,  6, 11,  0, 14,  9,  2},
        { 7, 11,  4,  1,  9, 12, 14,  2,  0,  6, 10, 13, 15,  3,  5,  8},
        { 2,  1, 14,  7,  4, 10,  8, 13, 15, 12,  9,  0,  3,  5,  6, 11},
    },
};


int hex_value(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

int hex_to_bits(const char hex[], int bits[], int n) {
    int i, j, v;
    for (i = 0; i < n / 4; i++) {
        v = hex_value(hex[i]);
        if (v < 0) return 0;
        for (j = 0; j < 4; j++)
            bits[4*i+j] = (v >> (3-j)) & 1;
    }
    return hex[n/4] == '\0';
}

void print_hex(const char name[], const int bits[], int n) {
    int i, v;
    printf("%s = ", name);
    for (i = 0; i < n; i += 4) {
        v = 8*bits[i] + 4*bits[i+1] + 2*bits[i+2] + bits[i+3];
        printf("%X", (unsigned int)v);
    }
    printf("\n");
}

void permute(const int in[], int out[], const int table[], int n) {
    int i;
    for (i = 0; i < n; i++) out[i] = in[table[i]-1];
}

void xor_bits(const int a[], const int b[], int out[], int n) {
    int i;
    for (i = 0; i < n; i++) out[i] = a[i] ^ b[i];
}

void rotate_left(int a[], int n, int shift) {
    int i, j, first;
    for (j = 0; j < shift; j++) {
        first = a[0];
        for (i = 0; i < n-1; i++) a[i] = a[i+1];
        a[n-1] = first;
    }
}

void make_keys(const int key[], int keys[16][48]) {
    int cd[56], c[28], d[28], i, j;
    permute(key, cd, PC1, 56);
    print_hex("PC1", cd, 56);
    for (j = 0; j < 28; j++) {
        c[j] = cd[j]; d[j] = cd[28+j];
    }
    print_hex("C0", c, 28); print_hex("D0", d, 28);
    for (i = 0; i < 16; i++) {
        rotate_left(c, 28, SHIFTS[i]);
        rotate_left(d, 28, SHIFTS[i]);
        for (j = 0; j < 28; j++) {
            cd[j] = c[j]; cd[28+j] = d[j];
        }
        permute(cd, keys[i], PC2, 48);
        printf("\nSinh khoa vong %d\n", i+1);
        print_hex("C", c, 28); print_hex("D", d, 28);
        print_hex("K", keys[i], 48);
    }
}

void feistel(const int r[], const int k[], int out[]) {
    int expanded[48], b[48], s[32];
    int i, j, row, col, v;
    permute(r, expanded, E, 48);
    xor_bits(expanded, k, b, 48);
    print_hex("E(R)", expanded, 48);
    print_hex("E(R) XOR K", b, 48);
    for (i = 0; i < 8; i++) {
        row = 2*b[6*i] + b[6*i+5];
        col = 0;
        for (j = 1; j <= 4; j++) col = 2*col + b[6*i+j];
        v = S_BOX[i][row][col];
        printf("S%d: ", i+1);
        for (j = 0; j < 6; j++) printf("%d", b[6*i+j]);
        printf(" -> hang %d, cot %d -> ", row, col);
        for (j = 0; j < 4; j++) {
            s[4*i+j] = (v >> (3-j)) & 1;
            printf("%d", s[4*i+j]);
        }
        printf("\n");
    }
    print_hex("S-box", s, 32);
    permute(s, out, P, 32);
    print_hex("P", out, 32);
}

void encrypt(const int plain[], const int key[], int cipher[]) {
    int keys[16][48], block[64], l[32], r[32], f[32], new_r[32];
    int i, j;
    make_keys(key, keys);
    permute(plain, block, IP, 64);
    print_hex("IP", block, 64);
    for (j = 0; j < 32; j++) { l[j] = block[j]; r[j] = block[32+j]; }
    print_hex("L0", l, 32); print_hex("R0", r, 32);
    for (i = 0; i < 16; i++) {
        printf("\nVong %d\n", i+1);
        print_hex("K", keys[i], 48);
        feistel(r, keys[i], f);
        xor_bits(l, f, new_r, 32);
        for (j = 0; j < 32; j++) { l[j] = r[j]; r[j] = new_r[j]; }
        print_hex("L", l, 32); print_hex("R", r, 32);
    }
    for (j = 0; j < 32; j++) { block[j] = r[j]; block[32+j] = l[j]; }
    print_hex("R16 || L16", block, 64);
    permute(block, cipher, FP, 64);
    print_hex("Ciphertext (IP nghich dao)", cipher, 64);
}

int main(void) {

    char plaintext[] = "0123456789ABCDEF";
    char key[] = "133457799BBCDFF1";
    char expected[] = "85E813540F0AB405";
    int p[64], k[64], result[64], test[64], i;
    if (!hex_to_bits(plaintext, p, 64) || !hex_to_bits(key, k, 64)
        || !hex_to_bits(expected, test, 64)) {
        printf("Du lieu HEX khong hop le\n"); return 1;
    }
    printf("Plaintext = %s\nKey = %s\n", plaintext, key);
    encrypt(p, k, result);
    printf("Expected = %s\n", expected);
    for (i = 0; i < 64; i++) {
        if (result[i] != test[i]) { printf("Kiem tra: FAIL\n"); return 1; }
    }
    printf("Kiem tra: PASS\n");
    return 0;
}
