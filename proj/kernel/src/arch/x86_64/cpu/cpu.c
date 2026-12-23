/**
 * @file cpu.c
 * @brief CPU control functions for the x86_64 kernel
 *
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-23
 * @version 0.1
 */

#include <arch/x86_64/x86_64.h>
#include <utils.h>

/**
 * @brief Load a GDT into the CPU
 *
 * @param gdtr Pointer to the GDTR operand
 */
void cpu_load_gdt(const struct gdt_pointer *gdtr) {
    const uint64_t kernel_data_selector = GDT_SELECTOR_KERNEL_DATA;
    const uint64_t kernel_code_selector = GDT_SELECTOR_KERNEL_CODE;

    ASM(
        /* Load the new Global Descriptor Table. */
        "lgdt (%0)\n\t"

        /* Reload kernel data segment registers. */
        "movw %w1, %%ax\n\t"
        "movw %%ax, %%ds\n\t"
        "movw %%ax, %%es\n\t"
        "movw %%ax, %%ss\n\t"

        /*
         * Reload CS using a far return.
         *
         * The far return pops the new instruction pointer
         * followed by the new code segment selector.
         */
        "pushq %2\n\t"
        "leaq 1f(%%rip), %%rax\n\t"
        "pushq %%rax\n\t"
        "lretq\n\t"

        "1:\n\t"

        :
        : "r" (gdtr),
          "r" (kernel_data_selector),
          "r" (kernel_code_selector)
        : "rax", "memory"
    );
}

/**
 * @brief Load the Task Register into the CPU
 *
 * @param selector TSS segment selector
 */
void cpu_load_tss(uint16_t selector) {
    ASM(
        "ltr %0"
        :
        : "rm" (selector)
        : "memory"
    );
}
