#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bwt.h"

// ─────────────────────────────────────────────────────────────
// 🧬 Burrows-Wheeler Transform (binary-safe)
static unsigned char* bwt(const unsigned char* data, size_t len) {
    unsigned char** rotations = malloc(len * sizeof(unsigned char*));
    for (size_t i = 0; i < len; i++) {
        rotations[i] = malloc(len);
        for (size_t j = 0; j < len; j++) {
            rotations[i][j] = data[(i + j) % len];
        }
    }

    // Lexicographic sort
    for (size_t i = 0; i < len - 1; i++) {
        for (size_t j = i + 1; j < len; j++) {
            if (memcmp(rotations[i], rotations[j], len) > 0) {
                unsigned char* tmp = rotations[i];
                rotations[i] = rotations[j];
                rotations[j] = tmp;
            }
        }
    }

    // Collect last column
    unsigned char* result = malloc(len);
    for (size_t i = 0; i < len; i++) {
        result[i] = rotations[i][len - 1];
        free(rotations[i]);
    }
    free(rotations);
    return result;
}

// ─────────────────────────────────────────────────────────────
// 🔁 Move-to-Front Encoding
static int* mtf_encode(const unsigned char* data, size_t len, size_t* out_len) {
    unsigned char symbols[256];
    for (int i = 0; i < 256; i++) symbols[i] = i;

    int* output = malloc(len * sizeof(int));
    for (size_t i = 0; i < len; i++) {
        unsigned char c = data[i];
        int index = 0;
        while (symbols[index] != c) index++;

        output[i] = index;

        // Move to front
        for (int j = index; j > 0; j--) {
            symbols[j] = symbols[j - 1];
        }
        symbols[0] = c;
    }

    *out_len = len;
    return output;
}

// ─────────────────────────────────────────────────────────────
// 🧵 Run-Length Encoding (bit count estimate)
static int rle_bitcount(const int* input, size_t len) {
    int bits = 0;
    int count = 1;
    for (size_t i = 1; i < len; i++) {
        if (input[i] == input[i - 1]) {
            count++;
        } else {
            bits += 8 + 4;  // symbol + run length
            count = 1;
        }
    }
    bits += 8 + 4;  // final run
    return bits;
}

// ─────────────────────────────────────────────────────────────
// 📦 Full BWT pipeline: BWT → MTF → RLE → bit count
int bwt_compressed_bits(const unsigned char* data, size_t len) {
    unsigned char* bwt_out = bwt(data, len);
    size_t mtf_len = 0;
    int* mtf_out = mtf_encode(bwt_out, len, &mtf_len);
    int bits = rle_bitcount(mtf_out, mtf_len);

    free(bwt_out);
    free(mtf_out);
    return bits;
}

// ─────────────────────────────────────────────────────────────
// 🧬 Optional: print BWT transform (hex)
void bwt_transform(const unsigned char* data, size_t len) {
    unsigned char* bwt_out = bwt(data, len);
    printf("🧬 BWT transform (hex): ");
    for (size_t i = 0; i < len; i++) {
        printf("%02X ", bwt_out[i]);
    }
    printf("\n");
    free(bwt_out);
}
