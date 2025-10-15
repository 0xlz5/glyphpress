🕯️ Glyphpress — Ritual Compression and Entropy Visualization
──────────────────────────────────────────────────────────────

Glyphpress is a terminal-based compression ritual that blends Huffman encoding,
entropy analysis, and animated glyph overlays. It visualizes entropy as ceremony,
rendering compression as a poetic act.

──────────────────────────────────────────────────────────────
📦 Structure

├── main.c                 → Entry point: invokes ritual_compress()
├── huffman.c / huffman.h  → Builds Huffman tree, counts symbols
├── arithmetic.c / .h      → Placeholder for arithmetic encoding
├── bwt.c / .h             → Placeholder for Burrows-Wheeler transform
├── glyph.c / glyph.h      → Glyph overlays, color pairs, echo effects, ..
├── Makefile               → Build system
└── README.txt             → This ceremonial guide

──────────────────────────────────────────────────────────────
🧵 Ritual Flow

1. Input string passed to `ritual_compress(input, algorithm)`
2. Selected algorithm runs (Huffman, Arithmetic, BWT)
3. `entropy_postlude()` visualizes:
   - Animated entropy bars
   - Symbol frequency
   - Adaptive compression stamp
   - Glyph echo ripple
4. Terminal ceremony completes with glyph overlays

──────────────────────────────────────────────────────────────
📊 Entropy Dashboard

- Bars scaled to symbol frequency
- Entropy estimated in bits/symbol
- Stamp varies by algorithm, entropy level, and input length
- Echo ripple trails the final seal

──────────────────────────────────────────────────────────────
🧪 Build & Run

$ make
$ ./glyphpress

To compress with Huffman:
→ ritual_compress("aaabbcc", "huffman");

To visualize entropy only:
→ glyph_draw_entropy_dashboard("aaabbcc");

──────────────────────────────────────────────────────────────
🧬 Extend the Ritual

- Customize glyph stamps and fade-outs
- Integrate spiral entropy trails or TUI dashboards
- Animate compression steps with glyph overlays

──────────────────────────────────────────────────────────────
🕯️ Authored by Federico — Compression as Ceremony
──────────────────────────────────────────────────────────────
