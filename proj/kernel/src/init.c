/**
 * @file init.c
 * @brief Kernel Core Initialization
 * 
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-20
 * @version 0.1
 */

#include <utils.h>
#include <arch/arch.h>

#ifdef CSYS_ARCH_X86_64
    #include <arch/x86_64/x86_64.h>
#endif

/**
 * @brief x86_64 Kernel Initialization
 * 
 * @param magic Multiboot2 Magic Number
 * @param info_ptr Pointer to the Multiboot2 Info
 */
NORETURN static void x86_64_init(const uint64_t magic, const uint64_t info_ptr) {
    UNUSED(magic);
    UNUSED(info_ptr);

    serial_init(COM1); // Bootstrap Logging (Testing and Debugging only, never a dependency for a part of the kernel)

    

    while (true) {
        ASM("cli; hlt");
    }
}

/**
 * @brief C-Code Entrypoint
 * 
 * @param magic Multiboot2 Magic Number
 * @param info_ptr Pointer to the Multiboot2 Info
 */
NORETURN void kernel_init(const uint64_t magic, const uint64_t info_ptr);
NORETURN void kernel_init(const uint64_t magic, const uint64_t info_ptr) {
    #ifdef CSYS_ARCH_X86_64
        x86_64_init(magic, info_ptr);
    #endif

    while (true) {
        ASM("cli; hlt");
    }
}
