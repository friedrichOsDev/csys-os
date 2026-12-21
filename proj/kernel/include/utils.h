/**
 * @file utils.h
 * @brief Kernel C-Programming Utilities
 * 
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-20
 * @version 0.1
 */

#pragma once

#undef UNUSED
#define UNUSED(VAR) (void)VAR
#undef ASM
#define ASM(...) __asm__ __volatile__(__VA_ARGS__)
#undef NORETURN
#define NORETURN [[noreturn]]
#undef MAYBE_UNUSED
#define MAYBE_UNUSED [[maybe_unused]]
