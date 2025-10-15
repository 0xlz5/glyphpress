#ifndef ENTROPY_CACHE_H
#define ENTROPY_CACHE_H

#include <stddef.h>

// 🧮 Compute and cache entropy for binary input
void cache_entropy(const unsigned char* data, size_t len);

// 🔁 Retrieve cached entropy value
double cached_entropy(void);

#endif
