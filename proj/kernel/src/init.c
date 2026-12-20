/**
 * @file init.c
 * @brief Kernel Core Initialization
 * 
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-20
 * @version 0.1
 */

#include <utils.h>
#include <pch.h>


#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-prototypes"

/**
 * @brief C-Code Entrypoint
 * 
 * @param magic Multiboot2 Magic Number
 * @param info_ptr Pointer to the Multiboot2 Info
 */
void kernel_init(const uint64_t magic, const uint64_t info_ptr) {
    UNUSED(magic);
    UNUSED(info_ptr);
}

#pragma GCC diagnostic pop
