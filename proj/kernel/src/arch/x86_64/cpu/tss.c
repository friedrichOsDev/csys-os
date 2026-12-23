/**
 * @file tss.c
 * @brief TSS initialization for the kernel
 * 
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-23
 * @version 0.1
 */

#include <arch/x86_64/x86_64.h>
#include <utils.h>

/**
 * @brief Initialize a TSS
 *
 * @param tss TSS to initialize
 */
void tss_init(struct tss64 *tss) {
    RETURN_IF_NULL(tss);

    *tss = (struct tss64){0};
    tss->iomap_base = TSS64_IO_BITMAP_DISABLED_OFFSET;
}

/**
 * @brief Set the Ring 0 stack pointer
 *
 * @param tss TSS to modify
 * @param stack_top Top address of the kernel stack
 */
void tss_set_rsp0(struct tss64 *tss, uint64_t stack_top) {
    RETURN_IF_NULL(tss);
    
    tss->rsp0 = stack_top;
}

/**
 * @brief Set an Interrupt Stack Table entry
 *
 * @param tss TSS to modify
 * @param ist_index IST entry to configure (1-7)
 * @param stack_top Top address of the interrupt stack
 * @return True if the entry was updated, false for an invalid index
 */
bool tss_set_ist(struct tss64 *tss, enum tss_ist_index ist_index, uint64_t stack_top) {
    if (tss == NULL || ist_index < TSS_IST_DOUBLE_FAULT || ist_index > TSS_IST_RESERVED_7) {
        return false;
    }

    tss->ist[(unsigned int)ist_index - 1U] = stack_top;
    return true;
}
