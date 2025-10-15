#include <stdio.h>
#include <math.h>
#include <stddef.h>
#include "arithmetic.h"

int arithmetic_compressed_bits(const unsigned char* data, size_t len) {
    if (len == 0) return 0;

    // Step 1: Initialize adaptive frequency table
    int freq[256] = {1};  // Start with 1 for each symbol to avoid zero-frequency
    for (int i = 1; i < 256; i++) freq[i] = 1;
    int total = 256;  // Initial total with uniform prior

    // Step 2: Encode using adaptive model
    double low = 0.0, high = 1.0;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = data[i];

        // Compute cumulative frequency
        int cum = 0;
        for (int j = 0; j < c; j++) cum += freq[j];

        double range = high - low;
        double sym_low  = (double)cum / total;
        double sym_high = (double)(cum + freq[c]) / total;
        high = low + range * sym_high;
        low  = low + range * sym_low;

        // Update model
        freq[c]++;
        total++;
    }

    // Step 3: Estimate bits needed to represent final interval
    double final_range = high - low;
    int bits = (int)ceil(log2(1.0 / final_range));

    return bits;
}

void arithmetic_encode(const unsigned char* data, size_t len) {
    int bits = arithmetic_compressed_bits(data, len);
    printf("📊 Arithmetic encoding complete. Compressed size: %d bits\n", bits);
}
