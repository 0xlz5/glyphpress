#ifndef BWT_H
#define BWT_H

#include <stddef.h>

// 📦 Full BWT pipeline: BWT → MTF → RLE → bit count
int bwt_compressed_bits(const unsigned char* data, size_t len);

// 🧬 Optional: show BWT transform (hex output)
void bwt_transform(const unsigned char* data, size_t len);

#endif
