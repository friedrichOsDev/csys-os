/**
 * @file io.h
 * @brief Simple wrapper for x86_64 port I/O operations
 *
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-20
 * @version 0.1
 */

#pragma once

// IWYU pragma: private, include <arch/x86_64/x86_64.h>

#include <stdint.h>
#include <utils.h>

/**
 * @brief Reads one byte from an x86_64 I/O port
 *
 * @param port Target I/O port address
 * @return Byte read from the port
 */
static inline uint8_t io_inb(uint16_t port) {
    uint8_t value;
    ASM("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

/**
 * @brief Writes one byte to an x86_64 I/O port
 *
 * @param port Target I/O port address
 * @param value Byte to write
 */
static inline void io_outb(uint16_t port, uint8_t value) {
    ASM("outb %0, %1" : : "a"(value), "Nd"(port));
}

/**
 * @brief Reads one 16-bit word from an x86_64 I/O port
 *
 * @param port Target I/O port address
 * @return 16-bit word read from the port
 */
static inline uint16_t io_inw(uint16_t port) {
    uint16_t value;
    ASM("inw %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

/**
 * @brief Writes one 16-bit word to an x86_64 I/O port
 *
 * @param port Target I/O port address
 * @param value 16-bit word to write
 */
static inline void io_outw(uint16_t port, uint16_t value) {
    ASM("outw %0, %1" : : "a"(value), "Nd"(port));
}

/**
 * @brief Reads one 32-bit dword from an x86_64 I/O port
 *
 * @param port Target I/O port address
 * @return 32-bit dword read from the port
 */
static inline uint32_t io_inl(uint16_t port) {
    uint32_t value;
    ASM("inl %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

/**
 * @brief Writes one 32-bit dword to an x86_64 I/O port
 *
 * @param port Target I/O port address
 * @param value 32-bit dword to write
 */
static inline void io_outl(uint16_t port, uint32_t value) {
    ASM("outl %0, %1" : : "a"(value), "Nd"(port));
}

/** @brief Short I/O delay using port 0x80 */
static inline void io_wait() {
    io_outb(0x80, 0);
}