#include "gdt.hpp"
#include <stdint.h>
#include "serial.hpp"
#include "panic.hpp"

namespace {
struct __attribute__((packed)) GdtEntry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_middle;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
};

struct __attribute__((packed)) GdtPointer {
    uint16_t limit;
    uint64_t base;
};

alignas(16) GdtEntry gdt[5] = {
    {0, 0, 0, 0, 0, 0},
    {0xFFFF, 0, 0, 0x9A, 0xAF, 0},
    {0xFFFF, 0, 0, 0x92, 0xCF, 0},
    {0xFFFF, 0, 0, 0xFA, 0xAF, 0},
    {0xFFFF, 0, 0, 0xF2, 0xCF, 0}
};

GdtPointer gdt_pointer = {
    static_cast<uint16_t>(sizeof(gdt) - 1),
    reinterpret_cast<uint64_t>(&gdt[0])
};
}

extern "C" void gdt_flush(const GdtPointer* pointer);

void Gdt::Initialize() {
    if (gdt_pointer.base == 0) {
        Panic::Halt("Invalid GDT address");
    }

    gdt_flush(&gdt_pointer);
    console.Write("[OK] GDT: loaded (kernel code/data + user descriptors)\n");
}
