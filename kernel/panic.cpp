#include "panic.hpp"
#include "serial.hpp"

[[noreturn]] void panic(const char* reason) {
    asm volatile("cli");
    serial::write("\n\n*** KIX KERNEL PANIC ***\n");
    serial::write("Reason: ");
    serial::write(reason ? reason : "unknown");
    serial::write("\nSystem halted.\n");

    for (;;) {
        asm volatile("hlt");
    }
}
