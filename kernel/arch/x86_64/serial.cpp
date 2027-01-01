#include "serial.hpp"

namespace {

inline void outb(uint16_t port, uint8_t value) {
    asm volatile(
        "outb %0, %1"
        :
        : "a"(value), "Nd"(port)
    );
}

inline uint8_t inb(uint16_t port) {
    uint8_t value;

    asm volatile(
        "inb %1, %0"
        : "=a"(value)
        : "Nd"(port)
    );

    return value;
}

}

namespace serial {

void initialize() {
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xC7);
    outb(COM1 + 4, 0x0B);
}

void write_char(char c) {
    while ((inb(COM1 + 5) & 0x20) == 0) {
        asm volatile("pause");
    }

    outb(COM1, static_cast<uint8_t>(c));
}

void write_string(const char* str) {
    while (*str != '\0') {
        if (*str == '\n') {
            write_char('\r');
        }

        write_char(*str);
        ++str;
    }
}

}
