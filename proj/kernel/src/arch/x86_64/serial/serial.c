/**
 * @file serial.c
 * @brief Simple Serial Port driver
 *
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-21
 * @version 0.1
 */

#include <stdint.h>
#include <stdbool.h>
#include <arch/x86_64/x86_64.h>

enum : uint8_t {
    COM1_BIT = (1U << 0), // 0x01
    COM2_BIT = (1U << 1), // 0x02
    COM3_BIT = (1U << 2), // 0x04
    COM4_BIT = (1U << 3)  // 0x08
};

static serial_port_t serial_port;
static uint8_t com_init = 0;

/**
 * @brief Map a serial port enum to its bitmask flag
 *
 * @param port Serial port to convert
 * @return uint8_t Bitmask for the port, or 0 if invalid
 */
static uint8_t port_to_bit(serial_port_t port) {
    switch (port) {
        case COM1: return COM1_BIT;
        case COM2: return COM2_BIT;
        case COM3: return COM3_BIT;
        case COM4: return COM4_BIT;
        default:   return 0;
    }
}

/**
 * @brief Check whether a serial port has been initialized
 *
 * @param port Serial port to check
 * @return true If the port is initialized
 * @return false Otherwise
 */
static bool serial_is_initialized(serial_port_t port) {
    return (com_init & port_to_bit(port)) != 0;
}

/**
 * @brief Check if the UART transmit holding register is empty
 *
 * @return true If ready to transmit a byte
 * @return false If the transmitter is busy
 */
static bool serial_is_transmit_empty() {
    return (io_inb((uint16_t)(serial_port + 5)) & 0x20) != 0;
}

/**
 * @brief Initialize a UART serial port at 115200 8N1
 *
 * @param port Base I/O port to initialize
 */
void serial_init(serial_port_t port) {
    serial_port = port;

    io_outb((uint16_t)(port + 1), 0x00); // Disable interrupts
    io_outb((uint16_t)(port + 3), 0x80); // Enable DLAB (set baud rate divisor)
    io_outb((uint16_t)(port + 0), 0x01); // Divisor Low Byte (115200 baud)
    io_outb((uint16_t)(port + 1), 0x00); // Divisor High Byte
    io_outb((uint16_t)(port + 3), 0x03); // 8 bits, no parity, 1 stop bit (8N1)
    io_outb((uint16_t)(port + 2), 0xC7); // Enable FIFO, clear buffer, 14-byte threshold
    io_outb((uint16_t)(port + 4), 0x0B); // Enable IRQs, set RTS/DSR pins

    com_init |= port_to_bit(port);
}

/**
 * @brief Switch the active serial port if already initialized
 *
 * @param port Target serial port
 * @return true If the port was switched
 * @return false If the port is not initialized
 */
bool serial_select_port(serial_port_t port) {
    if (serial_is_initialized(port)) {
        serial_port = port;
        return true;
    }
    return false;
}

/**
 * @brief Write a single character to the active serial port
 *
 * @param c Character to transmit
 */
void serial_putc(char c) {
    if (c == '\n') {
        serial_putc('\r');
    }
    while (!serial_is_transmit_empty()) {}
    io_outb(serial_port, (uint8_t)c);
}

/**
 * @brief Write a null-terminated string to the active serial port
 *
 * @param s String to transmit
 */
void serial_puts(const char * s) {
    if (!s) {
        return;
    }
    while (*s) {
        serial_putc(*s++);
    }
}

/**
 * @brief Write a 64-bit unsigned integer in hexadecimal with 0x prefix
 *
 * @param hex Value to print in hex
 */
void serial_puthex(uint64_t hex) {
    static const char digits[] = "0123456789ABCDEF";
    serial_puts("0x");
    for (int shift = 60; shift >= 0; shift -= 4) {
        serial_putc(digits[(hex >> shift) & 0x0F]);
    }
}

/**
 * @brief Write a signed 64-bit integer in base 10
 *
 * @param i Signed value to print
 */
void serial_puti(int64_t i) {
    uint64_t mag;
    if (i < 0) {
        serial_putc('-');
        mag = (uint64_t)(-(i + 1)) + 1ULL; // Avoid INT64_MIN UB
    } else {
        mag = (uint64_t)i;
    }

    char buf[20];
    int idx = 0;
    do {
        buf[idx++] = (char)('0' + (mag % 10ULL));
        mag /= 10ULL;
    } while (mag > 0);

    while (idx > 0) {
        serial_putc(buf[--idx]);
    }
}