#include "serial.hpp"
#include "framebuffer.hpp"

namespace {

[[noreturn]] void halt() {
    for (;;) {
        asm volatile("cli; hlt");
    }
}

}

extern "C" [[noreturn]]
void kernel_main() {
    serial::initialize();

    serial::write_string("\n");
    serial::write_string("Axhove OS - Kernel Starting\n");

    if (!graphics::initialize()) {
        serial::write_string("[ERROR] Framebuffer initialization failed.\n");
        halt();
    }

    serial::write_string("[OK] Framebuffer initialized.\n");

    const uint64_t screen_w = graphics::width();
    const uint64_t screen_h = graphics::height();

    const graphics::Color background = {12, 14, 22};
    const graphics::Color accent = {110, 75, 255};
    const graphics::Color accent_light = {160, 135, 255};
    const graphics::Color panel = {24, 27, 40};

    graphics::clear(background);

    // Верхняя акцентная полоса.
    graphics::draw_rect(
        0, 0,
        screen_w, 5,
        accent
    );

    const uint64_t panel_w = screen_w / 2;
    const uint64_t panel_h = screen_h / 3;

    const uint64_t panel_x = (screen_w - panel_w) / 2;
    const uint64_t panel_y = (screen_h - panel_h) / 2;

    graphics::draw_rect(
        panel_x,
        panel_y,
        panel_w,
        panel_h,
        panel
    );

    const uint64_t logo_size = screen_h / 12;
    const uint64_t logo_x = screen_w / 2 - logo_size / 2;
    const uint64_t logo_y = panel_y + panel_h / 4;

    graphics::draw_rect(
        logo_x,
        logo_y,
        logo_size,
        logo_size,
        accent
    );

    graphics::draw_rect(
        logo_x + logo_size / 4,
        logo_y + logo_size / 4,
        logo_size / 2,
        logo_size / 2,
        accent_light
    );

    graphics::draw_rect(
        panel_x + panel_w / 4,
        panel_y + panel_h * 3 / 4,
        panel_w / 2,
        4,
        accent
    );

    serial::write_string("[OK] Axhove graphics initialized.\n");
    serial::write_string("[OK] Splash screen rendered.\n");

    halt();
}
