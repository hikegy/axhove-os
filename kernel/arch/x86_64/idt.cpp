#include <stdint.h>
#include "interrupts.hpp"
#include "serial.hpp"

namespace {

struct __attribute__((packed)) IdtEntry {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t type_attr;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t zero;
};

struct __attribute__((packed)) Idtr {
    uint16_t limit;
    uint64_t base;
};

IdtEntry idt[256];

extern "C" void isr_unhandled();
extern "C" void isr_divide_by_zero();

void set_gate(uint8_t vector, void (*handler)(), uint16_t selector) {
    uint64_t address = reinterpret_cast<uint64_t>(handler);

    idt[vector].offset_low = address & 0xFFFF;
    idt[vector].selector = selector;
    idt[vector].ist = 0;
    idt[vector].type_attr = 0x8E;
    idt[vector].offset_mid = (address >> 16) & 0xFFFF;
    idt[vector].offset_high = (address >> 32) & 0xFFFFFFFF;
    idt[vector].zero = 0;
}

} // namespace

namespace interrupts {

void initialize() {
    asm volatile("cli");

    uint16_t code_segment;
    asm volatile("mov %%cs, %0" : "=r"(code_segment));

    for (uint16_t i = 0; i < 256; ++i) {
        set_gate(
            static_cast<uint8_t>(i),
            isr_unhandled,
            code_segment
        );
    }

    set_gate(0, isr_divide_by_zero, code_segment);

    Idtr idtr;
    idtr.limit = sizeof(idt) - 1;
    idtr.base = reinterpret_cast<uint64_t>(&idt[0]);

    asm volatile("lidt %0" : : "m"(idtr));

    serial::write_string("[IDT] Interrupt table loaded.\n");
    void (*irq_handlers[16])() = {
    irq0_stub, irq1_stub, irq2_stub, irq3_stub,
    irq4_stub, irq5_stub, irq6_stub, irq7_stub,
    irq8_stub, irq9_stub, irq10_stub, irq11_stub,
    irq12_stub, irq13_stub, irq14_stub, irq15_stub
    };
}
extern "C" {
    void irq0_stub();
    void irq1_stub();
    void irq2_stub();
    void irq3_stub();
    void irq4_stub();
    void irq5_stub();
    void irq6_stub();
    void irq7_stub();
    void irq8_stub();
    void irq9_stub();
    void irq10_stub();
    void irq11_stub();
    void irq12_stub();
    void irq13_stub();
    void irq14_stub();
    void irq15_stub();
}

} // namespace interrupts

extern "C" [[noreturn]] void exception_unhandled() {
    serial::write_string("\n[EXCEPTION] Unhandled CPU exception!\n");

    for (;;) {
        asm volatile("cli; hlt");
    }
}

extern "C" [[noreturn]] void exception_divide_by_zero() {
    serial::write_string("\n[PANIC] Division by zero!\n");

    for (;;) {
        asm volatile("cli; hlt");
    }
}
