/**
 * @file error.h
 * @brief Kernel Error handling
 * 
 * @author Friedrich Noth (f39597054@gmail.com)
 * @date 2026-12-21
 * @version 0.1
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

/** @brief Error Codes */
typedef enum {
    ERR_NONE = 0
} error_code_t;

/** @brief Error with Code and Message */
typedef struct {
    error_code_t code;
    const char * message;
} error_t;

#define DEFINE_RESULT(T, name) \
    typedef struct { \
        bool is_ok; \
        union { \
            T ok; \
            error_t err; \
        } payload; \
    } result_##name##_t

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-macros"

#define result(name) result_##name##_t

#define ok(name, val) \
    ((result(name)){ .is_ok = true, .payload = { .ok = (val) } })

#define err(name, err_code, err_msg) \
    ((result(name)){ .is_ok = false, .payload = { .err = { .code = (err_code), .message = (err_msg) } } })

#pragma GCC diagnostic pop

DEFINE_RESULT(bool, bool);
DEFINE_RESULT(char, char);
DEFINE_RESULT(const char *, cstr);
DEFINE_RESULT(void *, ptr);
DEFINE_RESULT(const void *, cptr);

DEFINE_RESULT(int8_t, i8);
DEFINE_RESULT(int16_t, i16);
DEFINE_RESULT(int32_t, i32);
DEFINE_RESULT(int64_t, i64);

DEFINE_RESULT(uint8_t, u8);
DEFINE_RESULT(uint16_t, u16);
DEFINE_RESULT(uint32_t, u32);
DEFINE_RESULT(uint64_t, u64);

DEFINE_RESULT(size_t, usize);
DEFINE_RESULT(ptrdiff_t, isize);
DEFINE_RESULT(uintptr_t, uptr);
DEFINE_RESULT(intptr_t, iptr);
