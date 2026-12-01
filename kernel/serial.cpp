#include "serial.hpp"

namespace {
constexpr uint16_t COM1 = 0x3F8;

inline void out8(uint16_t port, uint8_t value) {
    asm volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

inline uint8_t in8(uint16_t port) {
    uint8_t value;
    asm volatile("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}
}

SerialConsole console;

void SerialConsole::Initialize() {
    out8(COM1 + 1, 0x00);
    out8(COM1 + 3, 0x80);
    out8(COM1 + 0, 0x01);
    out8(COM1 + 1, 0x00);
    out8(COM1 + 3, 0x03);
    out8(COM1 + 2, 0xC7);
    out8(COM1 + 4, 0x0B);
}

void SerialConsole::WriteChar(char value) {
    while ((in8(COM1 + 5) & 0x20) == 0) {
        asm volatile("pause");
    }
    out8(COM1, static_cast<uint8_t>(value));
}

void SerialConsole::Write(const char* text) {
    if (!text) return;
    while (*text) {
        if (*text == '\n') WriteChar('\r');
        WriteChar(*text++);
    }
}

void SerialConsole::WriteHex(uint64_t value) {
    static constexpr char digits[] = "0123456789ABCDEF";
    Write("0x");
    bool started = false;
    for (int shift = 60; shift >= 0; shift -= 4) {
        const uint8_t digit = static_cast<uint8_t>((value >> shift) & 0xF);
        if (digit != 0 || started || shift == 0) {
            started = true;
            WriteChar(digits[digit]);
        }
    }
}
