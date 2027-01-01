
#include <stdint.h>

extern "C" [[noreturn]]
void kernel_main()
{
    for (;;)
    {
        asm volatile("cli; hlt");
    }
}
