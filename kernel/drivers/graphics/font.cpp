#include "font.hpp"

namespace {

static const uint8_t glyphs[36][7] = {
    // A-Z
    {14,17,17,31,17,17,17},
    {30,17,17,30,17,17,30},
    {14,17,16,16,16,17,14},
    {30,17,17,17,17,17,30},
    {31,16,16,30,16,16,31},
    {31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15},
    {17,17,17,31,17,17,17},
    {14,4,4,4,4,4,14},
    {7,2,2,2,18,18,12},
    {17,18,20,24,20,18,17},
    {16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17},
    {17,25,21,19,17,17,17},
    {14,17,17,17,17,17,14},
    {30,17,17,30,16,16,16},
    {14,17,17,17,21,18,13},
    {30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30},
    {31,4,4,4,4,4,4},
    {17,17,17,17,17,17,14},
    {17,17,17,17,17,10,4},
    {17,17,17,21,21,21,10},
    {17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4},
    {31,1,2,4,8,16,31},

    // 0-9
    {14,17,19,21,25,17,14},
    {4,12,4,4,4,4,14},
    {14,17,1,2,4,8,31},
    {30,1,1,14,1,1,30},
    {2,6,10,18,31,2,2},
    {31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14},
    {31,1,2,4,8,8,8},
    {14,17,17,14,17,17,14},
    {14,17,17,15,1,1,14}
};

const uint8_t* get_glyph(char c) {
    if (c >= 'a' && c <= 'z') {
        c = static_cast<char>(c - 'a' + 'A');
    }

    if (c >= 'A' && c <= 'Z') {
        return glyphs[c - 'A'];
    }

    if (c >= '0' && c <= '9') {
        return glyphs[26 + c - '0'];
    }

    static const uint8_t space[7] = {};
    static const uint8_t question[7] = {14,17,1,2,4,0,4};
    static const uint8_t period[7] = {0,0,0,0,0,12,12};
    static const uint8_t comma[7] = {0,0,0,0,4,4,8};
    static const uint8_t colon[7] = {0,4,4,0,4,4,0};
    static const uint8_t dash[7] = {0,0,0,31,0,0,0};
    static const uint8_t underscore[7] = {0,0,0,0,0,0,31};
    static const uint8_t exclamation[7] = {4,4,4,4,4,0,4};
    static const uint8_t slash[7] = {1,2,2,4,8,8,16};
    static const uint8_t greater[7] = {16,8,4,2,4,8,16};
    static const uint8_t less[7] = {1,2,4,8,4,2,1};
    static const uint8_t equal[7] = {0,31,0,31,0,0,0};
    static const uint8_t plus[7] = {0,4,4,31,4,4,0};
    static const uint8_t left_bracket[7] = {14,8,8,8,8,8,14};
    static const uint8_t right_bracket[7] = {14,2,2,2,2,2,14};

    switch (c) {
        case ' ': return space;
        case '?': return question;
        case '.': return period;
        case ',': return comma;
        case ':': return colon;
        case '-': return dash;
        case '_': return underscore;
        case '!': return exclamation;
        case '/': return slash;
        case '>': return greater;
        case '<': return less;
        case '=': return equal;
        case '+': return plus;
        case '[': return left_bracket;
        case ']': return right_bracket;
        default: return question;
    }
}

}

namespace font {

void draw_char(
    uint64_t x,
    uint64_t y,
    char c,
    graphics::Color foreground,
    graphics::Color background,
    uint8_t scale
) {
    if (scale == 0) {
        return;
    }

    const uint8_t* glyph = get_glyph(c);

    graphics::draw_rect(
        x, y,
        6 * scale, 8 * scale,
        background
    );

    for (uint64_t row = 0; row < 7; ++row) {
        for (uint64_t col = 0; col < 5; ++col) {
            if ((glyph[row] & (1u << (4 - col))) != 0) {
                graphics::draw_rect(
                    x + col * scale,
                    y + row * scale,
                    scale,
                    scale,
                    foreground
                );
            }
        }
    }
}

}
