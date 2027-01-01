#include "terminal.hpp"
#include "font.hpp"
#include "framebuffer.hpp"

namespace {

constexpr uint8_t FONT_SCALE = 2;
constexpr uint64_t CELL_WIDTH = 6 * FONT_SCALE;
constexpr uint64_t CELL_HEIGHT = 8 * FONT_SCALE;

constexpr uint64_t MAX_COLUMNS = 160;
constexpr uint64_t MAX_ROWS = 60;

char screen[MAX_ROWS][MAX_COLUMNS];

uint64_t columns = 0;
uint64_t rows = 0;
uint64_t cursor_x = 0;
uint64_t cursor_y = 0;

const graphics::Color foreground = {220, 225, 240};
const graphics::Color background = {12, 14, 22};
const graphics::Color accent = {160, 135, 255};

void draw_cell(uint64_t x, uint64_t y) {
    const graphics::Color color =
        (screen[y][x] == ' ') ? background : foreground;

    font::draw_char(
        x * CELL_WIDTH + 12,
        y * CELL_HEIGHT + 12,
        screen[y][x],
        color,
        background,
        FONT_SCALE
    );
}

void redraw() {
    graphics::clear(background);

    for (uint64_t y = 0; y < rows; ++y) {
        for (uint64_t x = 0; x < columns; ++x) {
            draw_cell(x, y);
        }
    }

    graphics::draw_rect(0, 0, graphics::width(), 3, accent);
}

void newline() {
    cursor_x = 0;
    ++cursor_y;

    if (cursor_y >= rows) {
        for (uint64_t y = 1; y < rows; ++y) {
            for (uint64_t x = 0; x < columns; ++x) {
                screen[y - 1][x] = screen[y][x];
            }
        }

        for (uint64_t x = 0; x < columns; ++x) {
            screen[rows - 1][x] = ' ';
        }

        cursor_y = rows - 1;
        redraw();
    }
}

}

namespace terminal {

void initialize() {
    columns = graphics::width() / CELL_WIDTH;
    rows = graphics::height() / CELL_HEIGHT;

    if (columns > MAX_COLUMNS) columns = MAX_COLUMNS;
    if (rows > MAX_ROWS) rows = MAX_ROWS;

    if (columns == 0 || rows == 0) {
        columns = 0;
        rows = 0;
        return;
    }

    clear();
}

void clear() {
    cursor_x = 0;
    cursor_y = 0;

    for (uint64_t y = 0; y < rows; ++y) {
        for (uint64_t x = 0; x < columns; ++x) {
            screen[y][x] = ' ';
        }
    }

    redraw();
}

void put_char(char c) {
    if (columns == 0 || rows == 0) {
        return;
    }

    if (c == '\r') {
        cursor_x = 0;
        return;
    }

    if (c == '\n') {
        newline();
        return;
    }

    if (c == '\b') {
        if (cursor_x > 0) {
            --cursor_x;
            screen[cursor_y][cursor_x] = ' ';
            draw_cell(cursor_x, cursor_y);
        }
        return;
    }

    if (cursor_x >= columns) {
        newline();
    }

    screen[cursor_y][cursor_x] = c;
    draw_cell(cursor_x, cursor_y);

    ++cursor_x;

    if (cursor_x >= columns) {
        newline();
    }
}

void write(const char* text) {
    while (*text != '\0') {
        put_char(*text);
        ++text;
    }
}

}
