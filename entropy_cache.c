#include <math.h>
#include <stddef.h>
#include "entropy_cache.h"

static double cached = -1.0;

void cache_entropy(const unsigned char* data, size_t len) {
    int freq[256] = {0};
    for (size_t i = 0; i < len; i++) {
        freq[data[i]]++;
    }

    double entropy = 0.0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            double p = (double)freq[i] / len;
            entropy -= p * log2(p);
        }
    }

    cached = entropy;
}

double cached_entropy(void) {
    return cached;
}
