/**
 * @file x86_64.h
 * @brief Umbrella header for the x86_64 architecture
 * 
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-20
 * @version 0.1
 */

#pragma once

// IWYU pragma: begin_exports
#include "io/io.h"
#include "serial/serial.h"
#include "cpu/gdt.h"
#include "cpu/tss.h"
#include "cpu/cpu.h"
// IWYU pragma: end_exports