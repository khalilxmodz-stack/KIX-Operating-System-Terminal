#include <stdint.h>
#include "serial.hpp"
#include "panic.hpp"
#include "limine_requests.hpp"
#include "arch/x86_64/gdt.hpp"
#include "arch/x86_64/interrupts.hpp"

extern "C" [[noreturn]] void kix_kernel_main() {
    serial::initialize();

    serial::write("\n========================================\n");
    serial::write(" KIX Operating System\n");
    serial::write(" x86_64 C++ Kernel\n");
    serial::write("========================================\n");
    serial::write("[BOOT] KIX: kernel entry reached\n");

    if (limine_base_revision.id[2] != 0) {
        panic("Limine base revision 3 is not supported");
    }

    if (limine_bootloader_info_request.response) {
        serial::write("[BOOT] Bootloader: ");
        serial::write(limine_bootloader_info_request.response->name);
        serial::write(" ");
        serial::write(limine_bootloader_info_request.response->version);
        serial::write("\n");
    }

    gdt_initialize();
    idt_initialize();
    pic_initialize();
    pit_initialize(100);

    serial::write("[TEST] Running software interrupt 0x80...\n");
    asm volatile("int $0x80");
    serial::write("[OK] IDT software interrupt test passed\n");

    serial::write("[BOOT] Enabling CPU interrupts (STI)\n");
    asm volatile("sti");
    serial::write("[BOOT] Kernel initialization complete; waiting for timer IRQs\n");

    for (;;) {
        asm volatile("hlt");
    }
}
