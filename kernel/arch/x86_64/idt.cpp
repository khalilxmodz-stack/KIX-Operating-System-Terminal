#include "interrupts.hpp"
#include <stdint.h>
#include "serial.hpp"
#include "panic.hpp"

extern "C" void* isr_stub_table[49];

namespace {
struct __attribute__((packed)) IdtEntry {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t ist;
    uint8_t attributes;
    uint16_t offset_middle;
    uint32_t offset_high;
    uint32_t reserved;
};

struct __attribute__((packed)) IdtPointer {
    uint16_t limit;
    uint64_t base;
};

alignas(16) IdtEntry idt[256] = {};
IdtPointer idt_pointer = {
    static_cast<uint16_t>(sizeof(idt) - 1),
    reinterpret_cast<uint64_t>(&idt[0])
};

void set_gate(uint8_t vector, void* handler, uint8_t attributes = 0x8E) {
    const uint64_t address = reinterpret_cast<uint64_t>(handler);
    idt[vector].offset_low = static_cast<uint16_t>(address & 0xFFFF);
    idt[vector].selector = 0x08;
    idt[vector].ist = 0;
    idt[vector].attributes = attributes;
    idt[vector].offset_middle = static_cast<uint16_t>((address >> 16) & 0xFFFF);
    idt[vector].offset_high = static_cast<uint32_t>(address >> 32);
    idt[vector].reserved = 0;
}

inline void out8(uint16_t port, uint8_t value) {
    asm volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

volatile uint64_t ticks = 0;
volatile bool first_timer_irq = false;

void pic_eoi(uint8_t irq) {
    if (irq >= 8) out8(0xA0, 0x20);
    out8(0x20, 0x20);
}
}

extern "C" void idt_load(const IdtPointer* pointer);

void InterruptDescriptorTable::Initialize() {
    for (uint16_t vector = 0; vector < 48; ++vector) {
        set_gate(static_cast<uint8_t>(vector), isr_stub_table[vector]);
    }

    set_gate(0x80, isr_stub_table[48], 0x8E);
    idt_load(&idt_pointer);
    console.Write("[OK] IDT: 256 entries prepared; exceptions 0-31, PIC IRQs 32-47, int 0x80\n");
}

void ProgrammableInterruptController::Initialize() {
    const uint8_t master_mask = 0xFE;
    const uint8_t slave_mask = 0xFF;

    out8(0x20, 0x11);
    out8(0xA0, 0x11);
    out8(0x21, 0x20);
    out8(0xA1, 0x28);
    out8(0x21, 0x04);
    out8(0xA1, 0x02);
    out8(0x21, 0x01);
    out8(0xA1, 0x01);
    out8(0x21, master_mask);
    out8(0xA1, slave_mask);

    console.Write("[OK] PIC: remapped to vectors 32-47; IRQ0 unmasked\n");
}

void ProgrammableIntervalTimer::Initialize(uint32_t frequency_hz) {
    if (frequency_hz == 0 || frequency_hz > 1193182) {
        Panic::Halt("Invalid PIT frequency");
    }

    const uint32_t divisor = 1193182 / frequency_hz;
    out8(0x43, 0x36);
    out8(0x40, static_cast<uint8_t>(divisor & 0xFF));
    out8(0x40, static_cast<uint8_t>((divisor >> 8) & 0xFF));
    console.Write("[OK] PIT: programmed periodic timer\n");
}

uint64_t InterruptManager::TimerTicks() {
    return ticks;
}

void InterruptManager::Dispatch(InterruptFrame* frame) {
    if (!frame) Panic::Halt("Null interrupt frame");

    const uint64_t vector = frame->vector;

    if (vector < 32) {
        console.Write("\n[EXCEPTION] Vector ");
        console.WriteHex(vector);
        console.Write(" error=");
        console.WriteHex(frame->error_code);
        console.Write(" RIP=");
        console.WriteHex(frame->rip);
        console.Write("\n");
        Panic::Halt("CPU exception");
    }

    if (vector >= 32 && vector <= 47) {
        const uint8_t irq = static_cast<uint8_t>(vector - 32);
        if (irq == 0) {
            ticks = ticks + 1;
            if (!first_timer_irq) {
                first_timer_irq = true;
                console.Write("[OK] IRQ0: first timer interrupt received\n");
            }
        }
        pic_eoi(irq);
        return;
    }

    if (vector == 0x80) return;

    console.Write("[WARN] Unhandled interrupt vector ");
    console.WriteHex(vector);
    console.Write("\n");
}

// C ABI bridge required by the assembly interrupt stubs.
extern "C" void interrupt_dispatch(InterruptFrame* frame) {
    InterruptManager::Dispatch(frame);
}
