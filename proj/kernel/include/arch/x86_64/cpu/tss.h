/**
 * @file tss.h
 * @brief TSS definitions for the kernel
 * 
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-23
 * @version 0.1
 */

#pragma once

// IWYU pragma: private, include <arch/x86_64/x86_64.h>

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <utils.h>

#define TSS_IST_COUNT 7U
#define TSS64_SIZE 104U
#define TSS64_LIMIT (TSS64_SIZE - 1U)
#define TSS64_ALIGNMENT 16U
#define TSS64_IO_BITMAP_DISABLED_OFFSET TSS64_SIZE

/** @brief Interrupt Stack Table indices */
enum tss_ist_index {
    TSS_IST_NONE = 0,
    TSS_IST_DOUBLE_FAULT = 1,
    TSS_IST_NMI = 2,
    TSS_IST_MACHINE_CHECK = 3,
    TSS_IST_DEBUG = 4,
    TSS_IST_RESERVED_5 = 5,
    TSS_IST_RESERVED_6 = 6,
    TSS_IST_RESERVED_7 = 7
};

/** @brief 64-bit Task State Segment */
struct tss64 {
    uint32_t reserved0;

    uint64_t rsp0;
    uint64_t rsp1;
    uint64_t rsp2;

    uint64_t reserved1;

    uint64_t ist[TSS_IST_COUNT];

    uint64_t reserved2;
    uint16_t reserved3;

    uint16_t iomap_base;
} ATTR_PACKED;

void tss_init(struct tss64 *tss);
void tss_set_rsp0(struct tss64 *tss, uint64_t stack_top);
bool tss_set_ist(struct tss64 *tss, enum tss_ist_index ist_index, uint64_t stack_top);

/* Compile-time hardware layout checks */
STATIC_ASSERT(sizeof(struct tss64) == TSS64_SIZE, "Invalid TSS size");
STATIC_ASSERT(offsetof(struct tss64, rsp0) == 4, "Invalid TSS RSP0 offset");
STATIC_ASSERT(offsetof(struct tss64, rsp1) == 12, "Invalid TSS RSP1 offset");
STATIC_ASSERT(offsetof(struct tss64, rsp2) == 20, "Invalid TSS RSP2 offset");
STATIC_ASSERT(offsetof(struct tss64, ist) == 36, "Invalid TSS IST offset");
STATIC_ASSERT(offsetof(struct tss64, iomap_base) == 102, "Invalid TSS I/O bitmap offset");