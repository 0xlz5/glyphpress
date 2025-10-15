#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stddef.h>

// 📦 Huffman compression: returns compressed bit count
int huffman_compressed_bits(const unsigned char* data, size_t len);
void huffman_encode(const unsigned char* data, size_t len);

typedef struct Node {
    int symbol;
    int freq;
    struct Node *left, *right;
} Node;

Node* cached_huffman_root();

#endif
