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

/** @brief Error Codes */
typedef enum {
    NONE = 0
} error_code_t;

/** @brief Error with Code and Message */
typedef struct {
    error_code_t code;
    const char * message;
} error_t;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-macros"

#define result(T) \
    struct result_##T { \
        bool is_ok; \
        union { \
            T ok; \
            error_t err; \
        }; \
    }

#define ok(T, val) \
    ((result(T)){ .is_ok = true, .ok = (val) })

#define err(T, err_code, err_msg) \
    ((result(T)){ .is_ok = false, .err = { .code = (err_code), .message = (err_msg) } })

#pragma GCC diagnostic pop
