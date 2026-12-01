# KIX Linux

KIX Linux is the Linux-kernel-based distribution target in this repository.

The first milestone is intentionally minimal:

- Build a real x86_64 Linux kernel from upstream Linux 6.12 sources.
- Embed a tiny initramfs containing a statically linked PID 1 program.
- Boot through GRUB from a BIOS/UEFI-capable ISO.
- Print exactly:

```text
Hello, Everyone.
```

The initial process is `linux/init.c`. It is PID 1 and intentionally pauses after printing, leaving the machine running for the next development stage.

## Build

Use GitHub Actions → **KIX Linux ISO**. The workflow compiles the kernel, creates `kix-linux.iso`, boots it in QEMU, checks the serial output, and uploads the ISO as an artifact.

This is a real Linux kernel boot, not a Linux simulator and not the earlier freestanding KIX kernel. The original bare-metal project files remain in the repository.
