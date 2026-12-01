#include "panic.hpp"
#include "serial.hpp"

[[noreturn]] void Panic::Halt(const char* reason) {
    asm volatile("cli");
    console.Write("\n\n*** KIX KERNEL PANIC ***\n");
    console.Write("Reason: ");
    console.Write(reason ? reason : "unknown");
    console.Write("\nSystem halted.\n");

    for (;;) {
        asm volatile("hlt");
    }
}
