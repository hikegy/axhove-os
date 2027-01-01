#pragma once

#include <stdint.h>

namespace serial {

constexpr uint16_t COM1 = 0x3F8;

void initialize();
void write_char(char c);
void write_string(const char* str);

}
