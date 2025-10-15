#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "entropy_cache.h"
#include "huffman.h"
#include "arithmetic.h"
#include "bwt.h"
#include "glyph.h"

#define MAX_SIZE 1024 * 4

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("🕯️ Usage: %s <input_file> [--visual]\n", argv[0]);
        return 1;
    }

    const char* filename = argv[1];
    bool visual = false;

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--visual") == 0) {
            visual = true;
        }
    }

    FILE* f = fopen(filename, "rb");
    if (!f) {
        perror("❌ Failed to open input file");
        return 1;
    }

    unsigned char* buffer = malloc(MAX_SIZE);
    size_t len = fread(buffer, 1, MAX_SIZE, f);
    fclose(f);

    if (len == 0) {
        printf("⚠️ Empty input — no ceremony today.\n");
        free(buffer);
        return 1;
    }

    cache_entropy(buffer, len);

    int huff_bits   = huffman_compressed_bits(buffer, len);
    int arith_bits  = arithmetic_compressed_bits(buffer, len);
    int bwt_bits    = bwt_compressed_bits(buffer, len);

    double huff_bps  = (double)huff_bits / len;
    double arith_bps = (double)arith_bits / len;
    double bwt_bps   = (double)bwt_bits / len;

    printf("\n🔢 Raw bit counts:\n");
    printf("Huffman:    %d bits (%.3f bits/symbol)\n", huff_bits, huff_bps);
    printf("Arithmetic: %d bits (%.3f bits/symbol)\n", arith_bits, arith_bps);
    printf("BWT:        %d bits (%.3f bits/symbol)\n", bwt_bits, bwt_bps);

    if (visual) {
        entropy_postlude(buffer, len, "Hybrid Ritual");
        glyph_compare_entropy(buffer, len);
    }

    free(buffer);
    return 0;
}
