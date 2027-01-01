#pragma once

#include <stdint.h>

namespace pic {
    void initialize();
    void send_eoi(uint8_t irq);
}
