#include <stdint.h>
#include "interrupts.hpp"
#include "serial.hpp"
#include "framebuffer.hpp"
#include "terminal.hpp"
#include "keyboard.hpp"

namespace {

constexpr uint64_t INPUT_SIZE = 128;

char input[INPUT_SIZE];
uint64_t input_length = 0;

void print_number(uint64_t value) {
    char buffer[21];
    uint64_t length = 0;

    if (value == 0) {
        terminal::put_char('0');
        return;
    }

    while (value > 0 && length < sizeof(buffer)) {
        buffer[length++] = '0' + (value % 10);
        value /= 10;
    }

    while (length > 0) {
        terminal::put_char(buffer[--length]);
    }
}

bool equals(const char* a, const char* b) {
    while (*a && *b) {
        if (*a != *b) {
            return false;
        }

        ++a;
        ++b;
    }

    return *a == '\0' && *b == '\0';
}

bool starts_with(const char* text, const char* prefix) {
    while (*prefix) {
        if (*text != *prefix) {
            return false;
        }

        ++text;
        ++prefix;
    }

    return true;
}

void prompt() {
    terminal::write("\n");
    terminal::write("axhove> ");
}

void execute_command() {
    input[input_length] = '\0';

    if (equals(input, "help")) {
        terminal::write("Axhove Kernel Terminal\n");
        terminal::write("Available commands:\n");
        terminal::write("  help    - show this help\n");
        terminal::write("  clear   - clear terminal\n");
        terminal::write("  info    - system information\n");
        terminal::write("  version - kernel version\n");
        terminal::write("  echo    - print text\n");
    }
    else if (equals(input, "clear")) {
        terminal::clear();
    }
    else if (equals(input, "info")) {
        terminal::write("System: Axhove OS\n");
        terminal::write("Architecture: x86_64\n");
        terminal::write("Kernel: freestanding C++20\n");
        terminal::write("Framebuffer: ");

        print_number(graphics::width());
        terminal::write(" x ");
        print_number(graphics::height());

        terminal::write("\nInput: PS/2 polling\n");
    }
    else if (equals(input, "version")) {
        terminal::write("Axhove OS kernel 0.1.0\n");
    }
    else if (starts_with(input, "echo ")) {
        terminal::write(input + 5);
        terminal::write("\n");
    }
    else if (input_length != 0) {
        terminal::write("Unknown command. Type 'help'.\n");
    }

    input_length = 0;
}

}

extern "C" [[noreturn]]
void kernel_main() {
    serial::initialize();
    interrupts::initialize();
    // TEMPORARY: test CPU divide-by-zero exception.
    asm volatile(
        "xor %%edx, %%edx\n\t"
        "xor %%eax, %%eax\n\t"
        "divl %%eax\n\t"
        :
        :
        : "rax", "rdx"
    );
    serial::write_string("[BOOT] Axhove kernel started.\n");

    if (!graphics::initialize()) {
        serial::write_string("[ERROR] Framebuffer unavailable.\n");

        for (;;) {
            asm volatile("cli; hlt");
        }
    }

    terminal::initialize();

    if (!keyboard::initialize()) {
        serial::write_string("[ERROR] Keyboard initialization failed.\n");
        terminal::write("Keyboard initialization failed.\n");

        for (;;) {
            asm volatile("cli; hlt");
        }
    }

    serial::write_string("[OK] Graphics initialized.\n");
    serial::write_string("[OK] Keyboard initialized.\n");
    serial::write_string("[OK] Kernel terminal ready.\n");

    terminal::write("AXHOVE OS [Version 0.1.0]\n");
    terminal::write("Kernel terminal initialized.\n");
    terminal::write("Type 'help' to see available commands.\n");

    prompt();

    for (;;) {
        char c;

        if (!keyboard::poll_char(c)) {
            asm volatile("pause");
            continue;
        }

        if (c == '\n') {
            terminal::put_char('\n');
            execute_command();
            prompt();
            continue;
        }

        if (c == '\b') {
            if (input_length > 0) {
                --input_length;
                terminal::put_char('\b');
            }

            continue;
        }

        if (input_length < INPUT_SIZE - 1) {
            input[input_length++] = c;
            terminal::put_char(c);
        }
    }
}
