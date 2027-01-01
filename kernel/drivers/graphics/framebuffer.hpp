#pragma once

#include <stdint.h>

namespace graphics {

struct Color {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
};

bool initialize();

void clear(Color color);

void put_pixel(uint64_t x, uint64_t y, Color color);

void draw_rect(
    uint64_t x,
    uint64_t y,
    uint64_t width,
    uint64_t height,
    Color color
);

uint64_t width();
uint64_t height();

}
