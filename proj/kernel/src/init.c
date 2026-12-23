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

    /*
     * Temporary bootstrap stacks for BSP0.
     *
     * These can later be replaced by VM-managed stacks with guard pages.
     * Keep each stack 16-byte aligned and use a separate stack for every
     * IST class to avoid accidental stack sharing between exceptions.
     */
    #define BSP0_KERNEL_STACK_SIZE (16U * 1024U)
    #define BSP0_DOUBLE_FAULT_STACK_SIZE (16U * 1024U)
    #define BSP0_NMI_STACK_SIZE (16U * 1024U)
    #define BSP0_MACHINE_CHECK_STACK_SIZE (16U * 1024U)

    static struct gdt bsp0_gdt ATTR_ALIGNED(8);
    static struct tss64 bsp0_tss ATTR_ALIGNED(TSS64_ALIGNMENT);

    static uint8_t bsp0_kernel_stack[BSP0_KERNEL_STACK_SIZE] ATTR_ALIGNED(16);
    static uint8_t bsp0_double_fault_stack[BSP0_DOUBLE_FAULT_STACK_SIZE] ATTR_ALIGNED(16);
    static uint8_t bsp0_nmi_stack[BSP0_NMI_STACK_SIZE] ATTR_ALIGNED(16);
    static uint8_t bsp0_machine_check_stack[BSP0_MACHINE_CHECK_STACK_SIZE] ATTR_ALIGNED(16);

    /** @brief Initialize the GDT and TSS for the bootstrap processor */
    static void bsp0_descriptor_init() {
        struct gdt_pointer gdtr;

        tss_init(&bsp0_tss);

        tss_set_rsp0(
            &bsp0_tss,
            (uint64_t)(uintptr_t)(bsp0_kernel_stack + sizeof(bsp0_kernel_stack))
        );

        (void)tss_set_ist(
            &bsp0_tss,
            TSS_IST_DOUBLE_FAULT,
            (uint64_t)(uintptr_t)(bsp0_double_fault_stack + sizeof(bsp0_double_fault_stack))
        );

        (void)tss_set_ist(
            &bsp0_tss,
            TSS_IST_NMI,
            (uint64_t)(uintptr_t)(bsp0_nmi_stack + sizeof(bsp0_nmi_stack))
        );

        (void)tss_set_ist(
            &bsp0_tss,
            TSS_IST_MACHINE_CHECK,
            (uint64_t)(uintptr_t)(bsp0_machine_check_stack + sizeof(bsp0_machine_check_stack))
        );

        gdt_init(&bsp0_gdt, &bsp0_tss);
        gdtr = gdt_pointer_create(&bsp0_gdt);

        cpu_load_gdt(&gdtr);
        cpu_load_tss(GDT_SELECTOR_TSS);
    }

    /**
    * @brief x86_64 Kernel Initialization
    *
    * @param magic Multiboot2 Magic Number
    * @param info_ptr Pointer to the Multiboot2 Info
    */
    NORETURN static void x86_64_init(const uint64_t magic, const uint64_t info_ptr) {
        UNUSED(magic);
        UNUSED(info_ptr);

        ASM("cli"); /* Keep interrupts disabled until the IDT is ready. */

        bsp0_descriptor_init();

        serial_init(COM1); /* Bootstrap logging; never a kernel dependency. */

        serial_puts("\nLOL it is working!\n");
        serial_puti(-123456789);

        while (true) {
            ASM("cli; hlt");
        }
    }

#endif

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
