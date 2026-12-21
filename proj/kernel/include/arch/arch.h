/**
 * @file arch.h
 * @brief Architecture Detection
 *
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-21
 * @version 0.1
 */

#pragma once

#if defined(__x86_64__) || defined(__amd64__)
    #define CSYS_ARCH_X86_64 1
    #define CSYS_ARCH_NAME   "x86_64"
    #define CSYS_ARCH_BITS   64

#elif defined(__i386__)
    #define CSYS_ARCH_X86    1
    #define CSYS_ARCH_NAME   "x86"
    #define CSYS_ARCH_BITS   32
    #error "CsysOS requires a 64-bit architecture (x86_64). 32-bit x86 is not supported."

#elif defined(__aarch64__)
    #define CSYS_ARCH_ARM64  1
    #define CSYS_ARCH_NAME   "aarch64"
    #define CSYS_ARCH_BITS   64
    #error "CsysOS currently supports only x86_64 (ARM64 is not implemented)."

#elif defined(__riscv) && (__riscv_xlen == 64)
    #define CSYS_ARCH_RISCV64 1
    #define CSYS_ARCH_NAME    "riscv64"
    #define CSYS_ARCH_BITS    64
    #error "CsysOS currently supports only x86_64 (RISC-V 64 is not implemented)."

#else
    #error "Unknown or unsupported target architecture!"
#endif

#if defined(CSYS_ARCH_X86_64)
    #if defined(__AVX__) || defined(__AVX2__) || defined(__AVX512F__)
        #warning "AVX is enabled at compile time! Ensure XCR0 is initialized in the boot code."
    #endif
#endif