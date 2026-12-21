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
    #error "CsysOS erfordert eine 64-Bit-Architektur (x86_64). 32-Bit x86 wird nicht unterstuetzt."

#elif defined(__aarch64__)
    #define CSYS_ARCH_ARM64  1
    #define CSYS_ARCH_NAME   "aarch64"
    #define CSYS_ARCH_BITS   64
    #error "CsysOS unterstuetzt aktuell nur x86_64 (ARM64 ist nicht implementiert)."

#elif defined(__riscv) && (__riscv_xlen == 64)
    #define CSYS_ARCH_RISCV64 1
    #define CSYS_ARCH_NAME    "riscv64"
    #define CSYS_ARCH_BITS    64
    #error "CsysOS unterstuetzt aktuell nur x86_64 (RISC-V 64 ist nicht implementiert)."

#else
    #error "Unbekannte oder nicht unterstuetzte Zielarchitektur!"
#endif

#if defined(CSYS_ARCH_X86_64)
    #if defined(__AVX__) || defined(__AVX2__) || defined(__AVX512F__)
        #warning "AVX ist beim Kompilieren aktiv! Stelle sicher, dass XCR0 im Boot-Code initialisiert wird."
    #endif
#endif