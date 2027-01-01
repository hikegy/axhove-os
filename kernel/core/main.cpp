#include "serial.hpp"

extern "C" [[noreturn]]
void kernel_main() {
    serial::initialize();

    serial::write_string("\n");
    serial::write_string("================================\n");
    serial::write_string("       Welcome to Axhove OS\n");
    serial::write_string("================================\n");

    serial::write_string("[OK] Kernel entry reached.\n");
    serial::write_string("[OK] COM1 serial initialized.\n");

    for (;;) {
        asm volatile("cli; hlt");
    }
}
