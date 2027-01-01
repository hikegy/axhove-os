#include <stdint.h>
#include "pic.hpp"
#include "serial.hpp"

namespace {

constexpr uint16_t PIC1_COMMAND = 0x20;
constexpr uint16_t PIC1_DATA    = 0x21;
constexpr uint16_t PIC2_COMMAND = 0xA0;
constexpr uint16_t PIC2_DATA    = 0xA1;

constexpr uint8_t ICW1_INIT = 0x10;
constexpr uint8_t ICW1_ICW4 = 0x01;

constexpr uint8_t ICW4_8086 = 0x01;

void outb(uint16_t port, uint8_t value) {
    asm volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

void io_wait() {
    outb(0x80, 0);
}

} // namespace

namespace pic {

void initialize() {
    outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
    io_wait();

    outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
    io_wait();

    outb(PIC1_DATA, 0x20);
    io_wait();

    outb(PIC2_DATA, 0x28);
    io_wait();

    outb(PIC1_DATA, 0x04);
    io_wait();

    outb(PIC2_DATA, 0x02);
    io_wait();

    outb(PIC1_DATA, ICW4_8086);
    io_wait();

    outb(PIC2_DATA, ICW4_8086);
    io_wait();

    outb(PIC1_DATA, 0xFF);
    outb(PIC2_DATA, 0xFF);

    serial::write_string("[PIC] 8259 remapped. All IRQs masked.\n");
}

void send_eoi(uint8_t irq) {
    if (irq >= 8) {
        outb(PIC2_COMMAND, 0x20);
    }

    outb(PIC1_COMMAND, 0x20);
}

} // namespace pic
extern "C" void irq_dispatch(uint64_t irq) {
    if (irq >= 16) {
        return;
    }

    pic::send_eoi(static_cast<uint8_t>(irq));
}
