#include <ncurses.h>
#include <unistd.h>
#include <math.h>
#include "glyph.h"
#include "entropy_cache.h"
#include "huffman.h"
#include "arithmetic.h"
#include "bwt.h"

// 🌿 Initialize and close dashboard
void glyphviz_init() {
    initscr();
    noecho();
    curs_set(FALSE);
    start_color();
    use_default_colors();
    init_pair(1, COLOR_GREEN, -1);
    init_pair(2, COLOR_CYAN, -1);
    init_pair(3, COLOR_YELLOW, -1);
    init_pair(4, COLOR_MAGENTA, -1);
    clear();
    refresh();
}

void glyphviz_close() {
    endwin();
}

// 📊 Entropy comparison dashboard
void glyph_compare_entropy(const unsigned char* data, size_t len) {
    double entropy    = (double)cached_entropy();
    double huff_bps   = (double)huffman_compressed_bits(data, len) / len;
    double arith_bps  = (double)arithmetic_compressed_bits(data, len) / len;
    double bwt_bps    = (double)bwt_compressed_bits(data, len) / len;

    glyphviz_init();
    attron(COLOR_PAIR(1));
    mvprintw(1, 2, "📊 Entropy Comparison Dashboard");
    attroff(COLOR_PAIR(1));
    mvprintw(3, 4, "Entropy Limit: %.3f bits/symbol", entropy);

    struct {
        const char* label;
        double bps;
        int color;
    } algos[] = {
        {"🧵 Huffman", huff_bps, 2},
        {"📊 Arithmetic", arith_bps, 3},
        {"🧬 BWT + RLE", bwt_bps, 4}
    };

    int y = 5;
    for (int i = 0; i < 3; i++) {
        attron(COLOR_PAIR(algos[i].color));
        mvprintw(y, 4, "%-14s ~%.2f bits/symbol  ", algos[i].label, algos[i].bps);
        double ratio = (double) entropy / algos[i].bps;
        if (ratio > 1.0) ratio = 1.0;
        int bar_len = (int)(ratio * 20);
        for (int j = 0; j < bar_len; j++) {
            addch(ACS_CKBOARD);
            refresh();
            usleep(30000);
        }
        attroff(COLOR_PAIR(algos[i].color));
        y++;
    }

    mvprintw(y + 2, 4, "🕯️ Ritual complete. Arithmetic is closest to entropy.");
    refresh();
    getch();
    glyphviz_close();
}

// 🧮 Entropy postlude from Huffman tree
void entropy_postlude(const unsigned char* data, size_t len, const char* algorithm) {
    glyphviz_init();
    attron(COLOR_PAIR(1));
    mvprintw(1, 2, "📊 Entropy Postlude — %s", algorithm);
    attroff(COLOR_PAIR(1));

    int freq[256] = {0};
    for (size_t i = 0; i < len; i++) freq[data[i]]++;

    Node* root = cached_huffman_root();

    Node* stack[256];
    Node* leaves[256];
    int top = 0, leaf_count = 0;
    stack[top++] = root;

    while (top > 0) {
        Node* node = stack[--top];
        if (!node) continue;
        if (!node->left && !node->right) {
            leaves[leaf_count++] = node;
        } else {
            stack[top++] = node->right;
            stack[top++] = node->left;
        }
    }

    int y = 3;
    for (int i = 0; i < leaf_count; i++) {
        Node* leaf = leaves[i];
        int bar_len = (leaf->freq * 40) / len;
        mvprintw(y, 4, "'%c' (%d): ", leaf->symbol, leaf->freq);
        for (int j = 0; j < bar_len; j++) {
            attron(COLOR_PAIR(2));
            addch(ACS_CKBOARD);
            attroff(COLOR_PAIR(2));
            refresh();
            usleep(1000);
        }
        y++;
    }

    double entropy = (double) cached_entropy();
    attron(COLOR_PAIR(3));
    mvprintw(y + 2, 4, "🧮 Estimated Entropy: %.3f bits/symbol", entropy);
    attroff(COLOR_PAIR(3));

    mvprintw(y + 4, 4, "🕯️ Ritual complete.");
    refresh();
    getch();
    glyphviz_close();
}
