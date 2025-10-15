#ifndef ARITHMETIC_H
#define ARITHMETIC_H

#include <stddef.h>

// 🔐 Arithmetic encoding: returns compressed bit count
int arithmetic_compressed_bits(const unsigned char* data, size_t len);

// 🧪 Optional: print encoding steps
void arithmetic_encode(const unsigned char* data, size_t len);

#endif
