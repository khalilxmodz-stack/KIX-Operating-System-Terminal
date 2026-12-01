#pragma once

#include <stdint.h>

namespace serial {
    void initialize();
    void write_char(char value);
    void write(const char* text);
    void write_hex(uint64_t value);
}
