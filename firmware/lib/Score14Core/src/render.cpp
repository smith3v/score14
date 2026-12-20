#include "score14/core.hpp"

namespace score14 {
namespace {

constexpr uint8_t glyphs[10][5] = {
    {7, 5, 5, 5, 7}, {2, 6, 2, 2, 7}, {7, 1, 7, 4, 7},
    {7, 1, 7, 1, 7}, {5, 5, 7, 1, 1}, {7, 4, 7, 1, 7},
    {7, 4, 7, 5, 7}, {7, 1, 1, 1, 1}, {7, 5, 7, 5, 7},
    {7, 5, 7, 1, 7},
};
constexpr int scale = 4;
constexpr int top = 6;
constexpr int stride = 14;
constexpr uint16_t white = 0xFFFF;
constexpr uint16_t cyan = 0x07FF;

void square(Frame& frame, int x, int y, uint16_t color) {
    for (int dy = 0; dy < scale; ++dy) {
        for (int dx = 0; dx < scale; ++dx) {
            frame.pixels[(y + dy) * Frame::width + x + dx] = color;
        }
    }
}

void digit(Frame& frame, int x, int value, uint16_t color) {
    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 3; ++col) {
            if ((glyphs[value][row] & (4u >> col)) != 0) {
                square(frame, x + col * scale, top + row * scale, color);
            }
        }
    }
}

void side(Frame& frame, int onesX, int value, uint16_t color) {
    // An empty leading cell keeps the units column still at 9 -> 10.
    if (value >= 10) digit(frame, onesX - stride, value / 10, color);
    digit(frame, onesX, value % 10, color);
}

} // namespace

void drawFrame(Frame& frame, const Score& score, uint8_t highlightedSides) {
    frame.pixels.fill(0);
    side(frame, 15, score.home(), (highlightedSides & 1u) != 0 ? cyan : white);
    side(frame, 51, score.away(), (highlightedSides & 2u) != 0 ? cyan : white);
    square(frame, 30, 10, white);
    square(frame, 30, 18, white);
}

} // namespace score14
