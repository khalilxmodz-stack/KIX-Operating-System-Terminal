#include "kernel.hpp"
#include "../serial.hpp"
#include "../panic.hpp"
#include "../limine_requests.hpp"
#include "../arch/x86_64/gdt.hpp"
#include "../arch/x86_64/interrupts.hpp"

void Kernel::PrintBanner() {
    console.Write("\n========================================\n");
    console.Write(" KIX Operating System\n");
    console.Write(" x86_64 C++ OOP Kernel\n");
    console.Write("========================================\n");
    console.Write("[BOOT] KIX: kernel entry reached\n");
}

void Kernel::InitializeCore() {
    if (limine_base_revision.id[2] != 0) {
        Panic::Halt("Limine base revision 3 is not supported");
    }

    if (limine_bootloader_info_request.response) {
        console.Write("[BOOT] Bootloader: ");
        console.Write(limine_bootloader_info_request.response->name);
        console.Write(" ");
        console.Write(limine_bootloader_info_request.response->version);
        console.Write("\n");
    }

    Gdt::Initialize();
    InterruptDescriptorTable::Initialize();
    ProgrammableInterruptController::Initialize();
    ProgrammableIntervalTimer::Initialize(100);
}

void Kernel::RunSelfTests() {
    console.Write("[TEST] Running software interrupt 0x80...\n");
    asm volatile("int $0x80");
    console.Write("[OK] IDT software interrupt test passed\n");
}

[[noreturn]] void Kernel::WaitForInterrupts() {
    console.Write("[BOOT] Enabling CPU interrupts (STI)\n");
    asm volatile("sti");
    console.Write("[BOOT] Kernel initialization complete; waiting for timer IRQs\n");

    for (;;) {
        asm volatile("hlt");
    }
}

[[noreturn]] void Kernel::Start() {
    console.Initialize();
    PrintBanner();
    InitializeCore();
    RunSelfTests();
    WaitForInterrupts();
}
