#pragma once

#include <stdint.h>

// Object-oriented wrapper around the COM1 hardware serial port.
// This class deliberately uses only freestanding C++ features.
class SerialConsole {
public:
    void Initialize();
    void WriteChar(char value);
    void Write(const char* text);
    void WriteHex(uint64_t value);
};

// Trivially constructed global console; no C++ runtime is required.
extern SerialConsole console;
