#ifndef GLYPH_H
#define GLYPH_H

#include <stddef.h>

// 🌿 Dashboard lifecycle
void glyphviz_init(void);
void glyphviz_close(void);

// 🧬 Entropy comparison dashboard
void glyph_compare_entropy(const unsigned char* data, size_t len);

void entropy_postlude(const unsigned char* data, size_t total, const char* algorithm);

// 📊 Arithmetic interval visualization
typedef struct {
    double low;
    double high;
} Interval;



#endif
