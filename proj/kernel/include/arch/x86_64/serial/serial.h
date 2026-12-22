/**
 * @file serial.h
 * @brief Simple Serial COM1 driver
 * 
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-21
 * @version 0.1
 */

#pragma once

// IWYU pragma: private, include <arch/x86_64/x86_64.h>

#include <stdint.h>
#include <stdbool.h>
#include <utils.h>

/** @brief Serial COM Port */
typedef enum : uint16_t {
    COM1 = 0x3F8,
    COM2 = 0x2F8,
    COM3 = 0x3E8,
    COM4 = 0x2E8
} serial_port_t;

#ifdef KERNEL_DEBUG_BUILD

void serial_init(serial_port_t port);
bool serial_select_port(serial_port_t port);
void serial_putc(char c);
void serial_puts(const char * s);
void serial_puthex(uint64_t hex);
void serial_puti(int64_t i);

#else

static inline void serial_init(serial_port_t port) { UNUSED(port); }
static inline bool serial_select_port(serial_port_t port) { UNUSED(port); return false; }
static inline void serial_putc(char c) { UNUSED(c); }
static inline void serial_puts(const char * s) { UNUSED(s); }
static inline void serial_puthex(uint64_t hex) { UNUSED(hex); }
static inline void serial_puti(int64_t i) { UNUSED(i); }

#endif