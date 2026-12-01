# KIX Operating System

A from-scratch x86_64 bare-metal operating system project.

## Current scope

This repository currently implements only:

- **Phase 1 — Boot:** Limine boot protocol, ELF64 kernel, linker script, bootable BIOS/UEFI ISO, and QEMU boot.
- **Phase 2 — Kernel Core:** freestanding C++, kernel GDT, 256-entry IDT, CPU exception stubs, legacy PIC IRQ handling, PIT timer interrupt, and panic handler.

The terminal shell, memory manager, keyboard driver, filesystem, process manager, and user applications are intentionally out of scope for this milestone.

## Kernel architecture

The kernel is organized around a C++ object-oriented core:

- `Kernel` coordinates boot-time initialization and self-tests.
- `SerialConsole` encapsulates COM1 output.
- `Gdt`, `InterruptDescriptorTable`, `ProgrammableInterruptController`, and `ProgrammableIntervalTimer` encapsulate architecture services.
- `InterruptManager` owns interrupt dispatch and timer tick reporting.
- `Panic` provides the centralized fatal-error path.
- Assembly is kept only at hardware/CPU ABI boundaries (GDT load, IDT load, and interrupt entry stubs).

The kernel is freestanding C++20. It uses normal C++ classes, methods, access control, and objects, but does not yet assume a hosted C++ runtime or standard library. Features such as `iostream`, dynamic allocation, exceptions, RTTI, and STL containers require runtime and memory-management support and will be introduced only when those foundations exist.

The linker keeps Limine request data, executable code, read-only data, and writable data in separate ordered ELF load segments.

## Technology

- C++20 (freestanding, object-oriented kernel core)
- x86_64
- Limine boot protocol
- GNU assembler / GNU binutils
- QEMU
- GitHub Actions

## Build the kernel

Requirements: GCC/G++, GNU binutils, and Make.

```sh
make clean all check
```

The resulting ELF kernel is `build/kernel.elf`.

## Build and boot the ISO

The CI workflow downloads the official Limine binary release, creates a BIOS/UEFI bootable ISO, and boots it in QEMU. The QEMU serial log is checked for:

- Kernel entry reached
- GDT loaded
- IDT installed
- Software interrupt `int 0x80` returned successfully
- First PIT IRQ0 timer interrupt received

Run the workflow from **Actions → KIX OS - Kernel Build and QEMU Test**.

## Serial output

QEMU writes kernel diagnostics to COM1 (serial port 0). The CI workflow captures this as `build/qemu-serial.log`.

## Important

This is an educational early kernel, not yet a general-purpose operating system. Interrupt handling currently remaps the legacy 8259 PIC and unmasks only the PIT timer IRQ. Other hardware IRQs remain masked until their drivers are implemented.
