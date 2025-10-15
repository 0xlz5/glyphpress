#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

static Node* cached;

static Node* build_tree(const int* freq) {
    Node* nodes[256];
    int count = 0;

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            nodes[count] = malloc(sizeof(Node));
            nodes[count]->symbol = i;
            nodes[count]->freq = freq[i];
            nodes[count]->left = nodes[count]->right = NULL;
            count++;
        }
    }

    while (count > 1) {
        // Find two lowest
        int min1 = 0, min2 = 1;
        if (nodes[min2]->freq < nodes[min1]->freq) {
            int tmp = min1; min1 = min2; min2 = tmp;
        }
        for (int i = 2; i < count; i++) {
            if (nodes[i]->freq < nodes[min1]->freq) {
                min2 = min1; min1 = i;
            } else if (nodes[i]->freq < nodes[min2]->freq) {
                min2 = i;
            }
        }

        Node* merged = malloc(sizeof(Node));
        merged->symbol = -1;
        merged->freq = nodes[min1]->freq + nodes[min2]->freq;
        merged->left = nodes[min1];
        merged->right = nodes[min2];

        nodes[min1] = merged;
        nodes[min2] = nodes[count - 1];
        count--;
    }

    return nodes[0];
}

static void assign_lengths(Node* node, int depth, int* lengths) {
    if (!node) return;
    if (!node->left && !node->right) {
        lengths[node->symbol] = depth;
    } else {
        assign_lengths(node->left, depth + 1, lengths);
        assign_lengths(node->right, depth + 1, lengths);
    }
}

int huffman_compressed_bits(const unsigned char* data, size_t len) {
    int freq[256] = {0};
    for (size_t i = 0; i < len; i++) freq[data[i]]++;
	
	Node* root = build_tree(freq);
    int lengths[256] = {0};
   	assign_lengths(root, 0, lengths);
	cached = root;			// make it avail. for later use, eg. free();

    int bits = 0;
    for (size_t i = 0; i < len; i++) {
        bits += lengths[data[i]];
    }

    return bits;
}

void huffman_encode(const unsigned char* data, size_t len) {
    int bits = huffman_compressed_bits(data, len);
    printf("📦 Huffman encoding complete. Compressed size: %d bits\n", bits);
}

Node* cached_huffman_root() {
	return cached;
}
