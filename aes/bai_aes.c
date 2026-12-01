#include <stdio.h>

const int S_BOX[256] = {
    0x63, 0x7C, 0x77, 0x7B, 0xF2, 0x6B, 0x6F, 0xC5, 0x30, 0x01, 0x67, 0x2B, 0xFE, 0xD7, 0xAB, 0x76,
    0xCA, 0x82, 0xC9, 0x7D, 0xFA, 0x59, 0x47, 0xF0, 0xAD, 0xD4, 0xA2, 0xAF, 0x9C, 0xA4, 0x72, 0xC0,
    0xB7, 0xFD, 0x93, 0x26, 0x36, 0x3F, 0xF7, 0xCC, 0x34, 0xA5, 0xE5, 0xF1, 0x71, 0xD8, 0x31, 0x15,
    0x04, 0xC7, 0x23, 0xC3, 0x18, 0x96, 0x05, 0x9A, 0x07, 0x12, 0x80, 0xE2, 0xEB, 0x27, 0xB2, 0x75,
    0x09, 0x83, 0x2C, 0x1A, 0x1B, 0x6E, 0x5A, 0xA0, 0x52, 0x3B, 0xD6, 0xB3, 0x29, 0xE3, 0x2F, 0x84,
    0x53, 0xD1, 0x00, 0xED, 0x20, 0xFC, 0xB1, 0x5B, 0x6A, 0xCB, 0xBE, 0x39, 0x4A, 0x4C, 0x58, 0xCF,
    0xD0, 0xEF, 0xAA, 0xFB, 0x43, 0x4D, 0x33, 0x85, 0x45, 0xF9, 0x02, 0x7F, 0x50, 0x3C, 0x9F, 0xA8,
    0x51, 0xA3, 0x40, 0x8F, 0x92, 0x9D, 0x38, 0xF5, 0xBC, 0xB6, 0xDA, 0x21, 0x10, 0xFF, 0xF3, 0xD2,
    0xCD, 0x0C, 0x13, 0xEC, 0x5F, 0x97, 0x44, 0x17, 0xC4, 0xA7, 0x7E, 0x3D, 0x64, 0x5D, 0x19, 0x73,
    0x60, 0x81, 0x4F, 0xDC, 0x22, 0x2A, 0x90, 0x88, 0x46, 0xEE, 0xB8, 0x14, 0xDE, 0x5E, 0x0B, 0xDB,
    0xE0, 0x32, 0x3A, 0x0A, 0x49, 0x06, 0x24, 0x5C, 0xC2, 0xD3, 0xAC, 0x62, 0x91, 0x95, 0xE4, 0x79,
    0xE7, 0xC8, 0x37, 0x6D, 0x8D, 0xD5, 0x4E, 0xA9, 0x6C, 0x56, 0xF4, 0xEA, 0x65, 0x7A, 0xAE, 0x08,
    0xBA, 0x78, 0x25, 0x2E, 0x1C, 0xA6, 0xB4, 0xC6, 0xE8, 0xDD, 0x74, 0x1F, 0x4B, 0xBD, 0x8B, 0x8A,
    0x70, 0x3E, 0xB5, 0x66, 0x48, 0x03, 0xF6, 0x0E, 0x61, 0x35, 0x57, 0xB9, 0x86, 0xC1, 0x1D, 0x9E,
    0xE1, 0xF8, 0x98, 0x11, 0x69, 0xD9, 0x8E, 0x94, 0x9B, 0x1E, 0x87, 0xE9, 0xCE, 0x55, 0x28, 0xDF,
    0x8C, 0xA1, 0x89, 0x0D, 0xBF, 0xE6, 0x42, 0x68, 0x41, 0x99, 0x2D, 0x0F, 0xB0, 0x54, 0xBB, 0x16,
};

const int RCON[10] = {
    0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36,
};

int hex_value(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

int hex_to_bytes(const char hex[], int data[16]) {
    int i, a, b;
    for (i = 0; i < 16; i++) {
        a = hex_value(hex[2*i]);
        if (a < 0) return 0;
        b = hex_value(hex[2*i+1]);
        if (b < 0) return 0;
        data[i] = 16*a + b;
    }
    return hex[32] == '\0';
}

void make_state(const int data[16], int state[4][4]) {
    int r, c;
    for (r = 0; r < 4; r++)
        for (c = 0; c < 4; c++) state[r][c] = data[4*c+r];
}

void print_bytes(const int data[], int n) {
    int i;
    for (i = 0; i < n; i++) printf("%02X", (unsigned int)data[i]);
    printf("\n");
}

void state_to_bytes(int state[4][4], int data[16]) {
    int r, c;
    for (c = 0; c < 4; c++)
        for (r = 0; r < 4; r++) data[4*c+r] = state[r][c];
}

void print_state(const char name[], int state[4][4]) {
    int r, c, data[16];
    state_to_bytes(state, data);
    printf("%s = ", name); print_bytes(data, 16);
    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) printf("%02X ", (unsigned int)state[r][c]);
        printf("\n");
    }
}

// Nhan da thuc trong GF(2^8), modulo x^8+x^4+x^3+x+1.
int mul(int a, int b) {
    int result = 0;
    while (b != 0) {
        if (b & 1) result ^= a;
        a <<= 1;
        if (a & 0x100) a ^= 0x11B;
        b >>= 1;
    }
    return result;
}

void sub_bytes(int state[4][4]) {
    int r, c;
    for (r = 0; r < 4; r++)
        for (c = 0; c < 4; c++) state[r][c] = S_BOX[state[r][c]];
}

void shift_rows(int state[4][4]) {
    int r, c, j, first;
    for (r = 1; r < 4; r++) {
        for (j = 0; j < r; j++) {
            first = state[r][0];
            for (c = 0; c < 3; c++) state[r][c] = state[r][c+1];
            state[r][3] = first;
        }
    }
}

void mix_columns(int state[4][4]) {
    int c, a, b, d, e;
    for (c = 0; c < 4; c++) {
        a = state[0][c]; b = state[1][c];
        d = state[2][c]; e = state[3][c];
        state[0][c] = mul(2,a) ^ mul(3,b) ^ d ^ e;
        state[1][c] = a ^ mul(2,b) ^ mul(3,d) ^ e;
        state[2][c] = a ^ b ^ mul(2,d) ^ mul(3,e);
        state[3][c] = mul(3,a) ^ b ^ d ^ mul(2,e);
    }
}

void add_round_key(int state[4][4], int key[4][4]) {
    int r, c;
    for (r = 0; r < 4; r++)
        for (c = 0; c < 4; c++) state[r][c] ^= key[r][c];
}

void key_expansion(const int key[16], int keys[11][4][4]) {
    int w[44][4], temp[4], i, j, t, r, c, data[16];
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) w[i][j] = key[4*i+j];
        printf("W%d = ", i); print_bytes(w[i], 4);
    }
    for (i = 4; i < 44; i++) {
        for (j = 0; j < 4; j++) temp[j] = w[i-1][j];
        if (i % 4 == 0) {
            t = temp[0];
            for (j = 0; j < 3; j++) temp[j] = temp[j+1];
            temp[3] = t;
            printf("RotWord = "); print_bytes(temp, 4);
            for (j = 0; j < 4; j++) temp[j] = S_BOX[temp[j]];
            printf("SubWord = "); print_bytes(temp, 4);
            printf("Rcon = %02X000000\n", (unsigned int)RCON[i/4-1]);
            temp[0] ^= RCON[i/4-1];
            printf("g(W%d) = ", i-1); print_bytes(temp, 4);
        }
        for (j = 0; j < 4; j++) w[i][j] = w[i-4][j] ^ temp[j];
        printf("W%d = ", i); print_bytes(w[i], 4);
    }
    for (i = 0; i < 11; i++) {
        for (c = 0; c < 4; c++)
            for (r = 0; r < 4; r++) keys[i][r][c] = w[4*i+c][r];
        state_to_bytes(keys[i], data);
        printf("K%d = ", i); print_bytes(data, 16);
    }
}

void encrypt(const int plain[16], const int key[16], int cipher[16], int round1[16], int k1[16]) {
    int state[4][4], keys[11][4][4], i;
    key_expansion(key, keys);
    state_to_bytes(keys[1], k1);
    make_state(plain, state);
    print_state("State ban dau", state);
    add_round_key(state, keys[0]);
    print_state("AddRoundKey 0", state);
    for (i = 1; i <= 10; i++) {
        printf("\nVong %d\n", i);
        sub_bytes(state); print_state("SubBytes", state);
        shift_rows(state); print_state("ShiftRows", state);
        if (i != 10) { mix_columns(state); print_state("MixColumns", state); }
        add_round_key(state, keys[i]); print_state("AddRoundKey", state);
        if (i == 1) state_to_bytes(state, round1);
    }
    state_to_bytes(state, cipher);
    printf("Ciphertext = "); print_bytes(cipher, 16);
}

int check(const char name[], const int result[16], const char expected[]) {
    int test[16], i;
    if (!hex_to_bytes(expected, test)) return 0;
    printf("%s: expected = %s\n", name, expected);
    for (i = 0; i < 16; i++) {
        if (result[i] != test[i]) { printf("FAIL\n"); return 0; }
    }
    printf("PASS\n"); return 1;
}

int run_test(const char plaintext[], const char key[], const char expected[], const char expected_r1[], const char expected_k1[]) {
    int p[16], k[16], result[16], r1[16], k1[16], ok = 1;
    if (!hex_to_bytes(plaintext, p) || !hex_to_bytes(key, k)) return 0;
    printf("Plaintext = %s\nKey = %s\n", plaintext, key);
    encrypt(p, k, result, r1, k1);
    if (!check("Khoa con vong 1", k1, expected_k1)) ok = 0;
    if (!check("Dau ra vong 1", r1, expected_r1)) ok = 0;
    if (!check("Ban ma", result, expected)) ok = 0;
    return ok;
}

int main(void) {
    int ok1, ok2;
    printf("AES-128 - Bai tap tuan 11\n");
    ok1 = run_test("00000000000000000000000000000011",
                   "00000000000000000000000000000000",
                   "0410BEFCCDE6944B69DD007DEBE39A9D",
                   "E0E138D9010000000100000001000000",
                   "62636363626363636263636362636363");
    printf("\nAES-128 - Vector chuan bo sung\n");
    ok2 = run_test("00112233445566778899AABBCCDDEEFF",
                   "000102030405060708090A0B0C0D0E0F",
                   "69C4E0D86A7B0430D8CDB78070B4C55A",
                   "89D810E8855ACE682D1843D8CB128FE4",
                   "D6AA74FDD2AF72FADAA678F1D6AB76FE");
    if (ok1 && ok2) { printf("\nKiem tra AES: PASS\n"); return 0; }
    printf("\nKiem tra AES: FAIL\n"); return 1;
}
