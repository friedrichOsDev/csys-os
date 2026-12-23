/**
 * @file gdt.c
 * @brief GDT initialization for the kernel
 * 
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-23
 * @version 0.1
 */

#include <arch/x86_64/x86_64.h>
#include <stddef.h>
#include <stdint.h>
#include <utils.h>

/**
 * @brief Build a flat 8-byte code or data segment descriptor
 * 
 * @param access Access byte (including Present, DPL and type bits)
 * @param flags 4-bit descriptor flags (G, D/B, L and AVL)
 * @return uint64_t Encoded GDT descriptor
 */
static uint64_t gdt_make_segment_descriptor(const uint8_t access, const uint8_t flags) {
    const uint32_t limit = 0xFFFFFU;

    return ((uint64_t)(limit & 0xFFFFU)) | ((uint64_t)access << 40U) | ((uint64_t)((limit >> 16U) & 0x0FU) << 48U) | ((uint64_t)(flags & 0x0FU) << 52U);
}

/**
 * @brief Build the 16-byte 64-bit available-TSS descriptor
 * 
 * @param tss TSS whose address is stored in the descriptor
 * @param low Low 64-bit descriptor words (Return)
 * @param high High 64-bit descriptor words (Return)
 */
static void gdt_make_tss_descriptor(const struct tss64 *tss, uint64_t *low, uint64_t *high) {
    const uint64_t base = (uint64_t)(uintptr_t)tss;
    const uint32_t limit = (uint32_t)(sizeof(*tss) - 1U);
    const uint8_t access = 0x89U; /* Present, DPL 0, available 64-bit TSS. */

    *low = ((uint64_t)(limit & 0xFFFFU)) | ((base & 0xFFFFFFU) << 16U) | ((uint64_t)access << 40U) | ((uint64_t)((limit >> 16U) & 0x0FU) << 48U) | (((base >> 24U) & 0xFFU) << 56U);
    *high = base >> 32U;
}

/**
 * @brief Initialize a GDT
 *
 * @param gdt GDT to initialize
 * @param tss TSS associated with this GDT
 */
void gdt_init(struct gdt *gdt, const struct tss64 *tss) {
    RETURN_IF_NULL(gdt);
    RETURN_IF_NULL(tss);

    uint64_t tss_low;
    uint64_t tss_high;

    for (size_t i = 0; i < GDT_ENTRY_COUNT; ++i) {
        gdt->entries[i] = 0U;
    }

    /*
     * Long-mode code descriptors use L=1 and D=0 (flags 0xA).
     * Data descriptors use L=0 and D/B=1 (flags 0xC).
     * Accessed bits are preset to avoid hardware writes on first use.
     */
    gdt->entries[GDT_INDEX_KERNEL_CODE] = gdt_make_segment_descriptor(0x9BU, 0xAU);
    gdt->entries[GDT_INDEX_KERNEL_DATA] = gdt_make_segment_descriptor(0x93U, 0xCU);
    gdt->entries[GDT_INDEX_USER_DATA] = gdt_make_segment_descriptor(0xF3U, 0xCU);
    gdt->entries[GDT_INDEX_USER_CODE] = gdt_make_segment_descriptor(0xFBU, 0xAU);

    gdt_make_tss_descriptor(tss, &tss_low, &tss_high);
    gdt->entries[GDT_INDEX_TSS_LOW] = tss_low;
    gdt->entries[GDT_INDEX_TSS_HIGH] = tss_high;
}
