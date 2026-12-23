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
#undef RETURN_IF_NULL
#define RETURN_IF_NULL(PTR) do { if (!(PTR)) return; } while (0)

#undef ASM
#define ASM(...) __asm__ __volatile__(__VA_ARGS__)

#undef NORETURN
#define NORETURN [[noreturn]]

#undef ATTR_ALIGNED
#define ATTR_ALIGNED(alignment) __attribute__((aligned(alignment)))
#undef ATTR_PACKED
#define ATTR_PACKED __attribute__((packed))

#undef STATIC_ASSERT
#define STATIC_ASSERT(...) _Static_assert(__VA_ARGS__)