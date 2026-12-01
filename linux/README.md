# KIX Linux

KIX Linux is the Linux-kernel-based distribution target in this repository.

## Current milestone

- Build upstream Linux 6.12 for x86_64.
- Boot a static PID 1 from an initramfs through GRUB.
- Enable the Linux input stack and built-in keyboard drivers:
  - PS/2 keyboard: `CONFIG_KEYBOARD_ATKBD` and `CONFIG_SERIO_I8042`.
  - Linux input events: `CONFIG_INPUT_EVDEV`.
  - USB HID keyboard support: `CONFIG_USB_HID` and `CONFIG_HID_GENERIC`.
  - Virtual terminals and device nodes: `CONFIG_VT`, `CONFIG_DEVTMPFS`.
- Start KIX Terminal on both `/dev/tty1` (the virtual screen keyboard console) and `/dev/ttyS0` (QEMU serial console).
- Keep the boot message:

```text
Hello, Everyone.
```

## KIX Terminal commands

```text
help
about
version
uname
echo TEXT
clear
reboot
poweroff
```

The terminal is a small static userspace program. It reads from a Linux TTY, so Linux's keyboard driver and TTY line discipline deliver translated key input to it. It does not implement a second low-level keyboard driver.

On a graphical QEMU window, use the keyboard while the `tty1` virtual terminal is active. In headless QEMU, the serial terminal on `ttyS0` can be tested by sending text to QEMU's serial standard input.

## Build and test

Use GitHub Actions → **KIX Linux ISO**. The workflow:

1. Compiles PID 1 and KIX Terminal as static binaries.
2. Configures and verifies the Linux keyboard, TTY, HID, and device-node options.
3. Builds the Linux kernel and bootable BIOS/UEFI ISO.
4. Boots the ISO in QEMU and sends `help` and `about` to the serial terminal.
5. Checks the boot message and terminal command output, then uploads the ISO and serial log.

This is a Linux-kernel-based distribution, separate from the repository's earlier freestanding C++ KIX kernel under `kernel/`.
