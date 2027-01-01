#pragma once

#include <stdint.h>
#include "framebuffer.hpp"

namespace font {

void draw_char(
    uint64_t x,
    uint64_t y,
    char c,
    graphics::Color foreground,
    graphics::Color background,
    uint8_t scale
);

}
