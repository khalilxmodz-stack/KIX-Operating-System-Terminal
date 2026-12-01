#include "core/kernel.hpp"

// Limine/ELF entry point uses the C ABI; the actual kernel is C++ OOP.
extern "C" [[noreturn]] void kix_kernel_main() {
    Kernel kernel;
    kernel.Start();
}
