/**
 * @file gdt.h
 * @brief GDT definitions for the kernel
 * 
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-23
 * @version 0.1
 */

#pragma once

// IWYU pragma: private, include <arch/x86_64/x86_64.h>

#include <stdint.h>
#include <stddef.h>
#include <utils.h>

struct tss64;

#define GDT_ENTRY_COUNT 7U

/** @brief GDT entry indices */
enum gdt_entry_index {
    GDT_INDEX_NULL = 0,
    GDT_INDEX_KERNEL_CODE = 1,
    GDT_INDEX_KERNEL_DATA = 2,
    GDT_INDEX_USER_DATA = 3,
    GDT_INDEX_USER_CODE = 4,
    GDT_INDEX_TSS_LOW = 5,
    GDT_INDEX_TSS_HIGH = 6
};

/** @brief GDT segment selectors */
enum gdt_selector {
    GDT_SELECTOR_NULL = 0x00,

    GDT_SELECTOR_KERNEL_CODE = 0x08,
    GDT_SELECTOR_KERNEL_DATA = 0x10,

    GDT_SELECTOR_USER_DATA = 0x1B,
    GDT_SELECTOR_USER_CODE = 0x23,

    GDT_SELECTOR_TSS = 0x28
};

/** @brief Global Descriptor Table */
struct gdt {
    uint64_t entries[GDT_ENTRY_COUNT];
} ATTR_ALIGNED(8);

/** @brief GDTR operand used by the LGDT instruction */
struct gdt_pointer {
    uint16_t limit;
    uint64_t base;
} ATTR_PACKED;

/**
 * @brief Creates a GDT pointer structure from a given GDT instance
 * 
 * @param gdt Pointer to the GDT structure to be referenced
 * @return struct gdt_pointer Initialized GDTR operand containing the size limit and base address
 */
static inline struct gdt_pointer gdt_pointer_create(const struct gdt *gdt) {
    return (struct gdt_pointer){
        .limit = (uint16_t)(sizeof(*gdt) - 1U),
        .base  = (uint64_t)(uintptr_t)gdt
    };
}

void gdt_init(struct gdt *gdt, const struct tss64 *tss);

/* Compile-time layout checks */
STATIC_ASSERT(sizeof(struct gdt) == 56, "Invalid GDT size");
STATIC_ASSERT(sizeof(struct gdt_pointer) == 10, "Invalid GDTR size");
STATIC_ASSERT(GDT_SELECTOR_KERNEL_CODE == 0x08, "Invalid kernel code selector");
STATIC_ASSERT(GDT_SELECTOR_USER_DATA == 0x1B, "Invalid user data selector");
STATIC_ASSERT(GDT_SELECTOR_USER_CODE == 0x23, "Invalid user code selector");
STATIC_ASSERT(GDT_SELECTOR_TSS == 0x28, "Invalid TSS selector");