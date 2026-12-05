// Minimal CJK bitmap font (111 glyphs, 14x14 cell)
#ifndef ATS_CN_FONT_H
#define ATS_CN_FONT_H
#include <stdint.h>

#define CN_FONT_CELL   14
#define CN_FONT_COUNT  111
#define CN_FONT_BYTES_PER_GLYPH  (14 * 2)  // 2 bytes per row (MSB first)

// Returns bitmap pointer for codepoint, or nullptr if not found.
// Bitmap format: 14 rows * 2 bytes per row, MSB = leftmost pixel of each row.
const uint8_t* cn_font_get(uint32_t codepoint);

// UTF-8 aware draw helper: draws CJK chars from str using cn_font,
// ASCII chars using the provided fallback font.
// Text is drawn left-to-right, returns total advance width.
// color: RGB565 for CJK glyphs (0xFFFF=white)
uint32_t cn_font_draw_string(LGFX_Sprite& spr, const char* str, size_t len,
                              int x, int y, uint16_t color,
                              const lgfx::IFont* ascii_font);

#endif
