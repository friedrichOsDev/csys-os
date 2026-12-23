/**
 * @file cpu.h
 * @brief CPU control functions for the x86_64 kernel
 *
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-23
 * @version 0.1
 */

#pragma once

// IWYU pragma: private, include <arch/x86_64/x86_64.h>

#include <stdint.h>

struct gdt_pointer;

void cpu_load_gdt(const struct gdt_pointer *gdtr);
void cpu_load_tss(uint16_t selector);