#include "framebuffer.hpp"
#include "limine_requests.hpp"

namespace {

limine_framebuffer* framebuffer = nullptr;

uint64_t screen_width = 0;
uint64_t screen_height = 0;
uint64_t screen_pitch = 0;
uint16_t screen_bpp = 0;

uint32_t encode_channel(uint8_t value, uint8_t size, uint8_t shift) {
    if (size == 0 || size > 8 || shift >= 32) {
        return 0;
    }

    const uint32_t maximum = (1u << size) - 1u;
    const uint32_t scaled =
        (static_cast<uint32_t>(value) * maximum + 127u) / 255u;

    return scaled << shift;
}

uint32_t encode_color(graphics::Color color) {
    return
        encode_channel(
            color.red,
            framebuffer->red_mask_size,
            framebuffer->red_mask_shift
        ) |
        encode_channel(
            color.green,
            framebuffer->green_mask_size,
            framebuffer->green_mask_shift
        ) |
        encode_channel(
            color.blue,
            framebuffer->blue_mask_size,
            framebuffer->blue_mask_shift
        );
}

}

namespace graphics {

bool initialize() {
    auto* response = framebuffer_request.response;

    if (response == nullptr ||
        response->framebuffer_count == 0 ||
        response->framebuffers == nullptr ||
        response->framebuffers[0] == nullptr) {
        return false;
    }

    framebuffer = response->framebuffers[0];

    if (framebuffer->address == nullptr ||
        framebuffer->width == 0 ||
        framebuffer->height == 0 ||
        framebuffer->pitch == 0 ||
        (framebuffer->bpp != 24 && framebuffer->bpp != 32) ||
        framebuffer->memory_model != 1) {
        framebuffer = nullptr;
        return false;
    }

    if (framebuffer->red_mask_size == 0 ||
        framebuffer->green_mask_size == 0 ||
        framebuffer->blue_mask_size == 0 ||
        framebuffer->red_mask_size > 8 ||
        framebuffer->green_mask_size > 8 ||
        framebuffer->blue_mask_size > 8 ||
        framebuffer->red_mask_shift >= 32 ||
        framebuffer->green_mask_shift >= 32 ||
        framebuffer->blue_mask_shift >= 32) {
        framebuffer = nullptr;
        return false;
    }

    screen_width = framebuffer->width;
    screen_height = framebuffer->height;
    screen_pitch = framebuffer->pitch;
    screen_bpp = framebuffer->bpp;

    return true;
}

void put_pixel(uint64_t x, uint64_t y, Color color) {
    if (framebuffer == nullptr ||
        x >= screen_width ||
        y >= screen_height) {
        return;
    }

    const uint64_t bytes_per_pixel = screen_bpp / 8;
    const uint64_t offset = y * screen_pitch + x * bytes_per_pixel;

    auto* pixel = static_cast<volatile uint8_t*>(framebuffer->address)
                  + offset;

    const uint32_t encoded = encode_color(color);

    for (uint64_t i = 0; i < bytes_per_pixel; ++i) {
        pixel[i] = static_cast<uint8_t>(encoded >> (i * 8));
    }
}

void clear(Color color) {
    draw_rect(0, 0, screen_width, screen_height, color);
}

void draw_rect(
    uint64_t x,
    uint64_t y,
    uint64_t rect_width,
    uint64_t rect_height,
    Color color
) {
    if (framebuffer == nullptr ||
        x >= screen_width ||
        y >= screen_height ||
        rect_width == 0 ||
        rect_height == 0) {
        return;
    }

    const uint64_t end_x =
        rect_width > screen_width - x
            ? screen_width
            : x + rect_width;

    const uint64_t end_y =
        rect_height > screen_height - y
            ? screen_height
            : y + rect_height;

    for (uint64_t py = y; py < end_y; ++py) {
        for (uint64_t px = x; px < end_x; ++px) {
            put_pixel(px, py, color);
        }
    }
}

uint64_t width() {
    return screen_width;
}

uint64_t height() {
    return screen_height;
}

}
