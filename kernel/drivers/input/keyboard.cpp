#include "keyboard.hpp"
#include <stdint.h>

namespace {

constexpr uint16_t DATA_PORT = 0x60;
constexpr uint16_t STATUS_PORT = 0x64;
constexpr uint16_t COMMAND_PORT = 0x64;

bool shift_pressed = false;

inline void outb(uint16_t port, uint8_t value) {
    asm volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

inline uint8_t inb(uint16_t port) {
    uint8_t value;

    asm volatile("inb %1, %0" : "=a"(value) : "Nd"(port));

    return value;
}

bool wait_input_clear() {
    for (uint32_t i = 0; i < 100000; ++i) {
        if ((inb(STATUS_PORT) & 2) == 0) {
            return true;
        }
        asm volatile("pause");
    }

    return false;
}

char translate(uint8_t code, bool shift) {
    switch (code) {
        case 0x02: return shift ? '!' : '1';
        case 0x03: return shift ? '@' : '2';
        case 0x04: return shift ? '#' : '3';
        case 0x05: return shift ? '$' : '4';
        case 0x06: return shift ? '%' : '5';
        case 0x07: return shift ? '^' : '6';
        case 0x08: return shift ? '&' : '7';
        case 0x09: return shift ? '*' : '8';
        case 0x0A: return shift ? '(' : '9';
        case 0x0B: return shift ? ')' : '0';

        case 0x0C: return shift ? '_' : '-';
        case 0x0D: return shift ? '+' : '=';
        case 0x0E: return '\b';
        case 0x0F: return ' ';

        case 0x10: return shift ? 'Q' : 'q';
        case 0x11: return shift ? 'W' : 'w';
        case 0x12: return shift ? 'E' : 'e';
        case 0x13: return shift ? 'R' : 'r';
        case 0x14: return shift ? 'T' : 't';
        case 0x15: return shift ? 'Y' : 'y';
        case 0x16: return shift ? 'U' : 'u';
        case 0x17: return shift ? 'I' : 'i';
        case 0x18: return shift ? 'O' : 'o';
        case 0x19: return shift ? 'P' : 'p';

        case 0x1A: return shift ? '{' : '[';
        case 0x1B: return shift ? '}' : ']';
        case 0x1C: return '\n';

        case 0x1E: return shift ? 'A' : 'a';
        case 0x1F: return shift ? 'S' : 's';
        case 0x20: return shift ? 'D' : 'd';
        case 0x21: return shift ? 'F' : 'f';
        case 0x22: return shift ? 'G' : 'g';
        case 0x23: return shift ? 'H' : 'h';
        case 0x24: return shift ? 'J' : 'j';
        case 0x25: return shift ? 'K' : 'k';
        case 0x26: return shift ? 'L' : 'l';

        case 0x27: return shift ? ':' : ';';
        case 0x28: return shift ? '"' : '\'';
        case 0x29: return shift ? '~' : '`';

        case 0x2B: return shift ? '|' : '\\';

        case 0x2C: return shift ? 'Z' : 'z';
        case 0x2D: return shift ? 'X' : 'x';
        case 0x2E: return shift ? 'C' : 'c';
        case 0x2F: return shift ? 'V' : 'v';
        case 0x30: return shift ? 'B' : 'b';
        case 0x31: return shift ? 'N' : 'n';
        case 0x32: return shift ? 'M' : 'm';

        case 0x33: return shift ? '<' : ',';
        case 0x34: return shift ? '>' : '.';
        case 0x35: return shift ? '?' : '/';

        case 0x39: return ' ';

        default: return 0;
    }
}

}

namespace keyboard {

bool initialize() {
    shift_pressed = false;

    // Включаем первый PS/2 порт.
    if (!wait_input_clear()) {
        return false;
    }

    outb(COMMAND_PORT, 0xAE);

    // Удаляем оставшиеся байты из буфера контроллера.
    for (uint32_t i = 0; i < 32; ++i) {
        if ((inb(STATUS_PORT) & 1) == 0) {
            break;
        }

        (void)inb(DATA_PORT);
    }

    return true;
}

bool poll_char(char& result) {
    if ((inb(STATUS_PORT) & 1) == 0) {
        return false;
    }

    const uint8_t code = inb(DATA_PORT);

    // Отпускание клавиши.
    if ((code & 0x80) != 0) {
        const uint8_t released = code & 0x7F;

        if (released == 0x2A || released == 0x36) {
            shift_pressed = false;
        }

        return false;
    }

    // Shift.
    if (code == 0x2A || code == 0x36) {
        shift_pressed = true;
        return false;
    }

    result = translate(code, shift_pressed);

    return result != 0;
}

}
