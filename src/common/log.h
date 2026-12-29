#pragma once
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "diagnostic.h"

#define VELO_NAME             "velocc: "
#define VELO_RESET            "\x1B[0m"
#define VELO_BOLD             "\x1B[1m"
#define VELO_BLACK            "\x1B[30m"
#define VELO_RED              "\x1B[31m"
#define VELO_GREEN            "\x1B[32m"
#define VELO_YELLOW           "\x1B[33m"
#define VELO_BLUE             "\x1B[34m"
#define VELO_MAGENTA          "\x1B[35m"
#define VELO_CYAN             "\x1B[36m"
#define VELO_WHITE            "\x1B[37m"

typedef struct velo_args_t velo_args_t;

typedef enum velo_log_format_t {
    VELO_LOG_FORMAT_DEFAULT = 0,
    VELO_LOG_FORMAT_CODE,
} velo_log_format_t;

typedef enum velo_log_type_t {
    VELO_LOG_TYPE_INFO = 0,
    VELO_LOG_TYPE_ERROR,
    VELO_LOG_TYPE_FATAL_ERROR,
    VELO_LOG_TYPE_WARNING,
    VELO_LOG_TYPE_DEBUG,
    VELO_LOG_TYPE_RAWR,
} velo_log_type_t;

#define velo_log(DIAGNOSTIC_CODE, ...) \
    velo_log_internal(VELO_LOG_TYPE_INFO, (DIAGNOSTIC_CODE), __VA_ARGS__)

#define velo_log_warn(DIAGNOSTIC_CODE, ...) \
    velo_log_internal(VELO_LOG_TYPE_WARNING, (DIAGNOSTIC_CODE), __VA_ARGS__)

#define velo_log_debug(DIAGNOSTIC_CODE, ...) \
    velo_log_internal(VELO_LOG_TYPE_DEBUG, (DIAGNOSTIC_CODE), __VA_ARGS__)
    
#define velo_log_err(DIAGNOSTIC_CODE, ...) \
    velo_log_internal(VELO_LOG_TYPE_ERROR, (DIAGNOSTIC_CODE), __VA_ARGS__)

#define velo_log_rawr(DIAGNOSTIC_CODE, ...) \
    velo_log_internal(VELO_LOG_TYPE_RAWR, (DIAGNOSTIC_CODE), __VA_ARGS__)
    
void velo_log_token_underlined(velo_log_type_t type, velo_diagnostic_code_t code, size_t line, size_t col, const char *file, const char *start, size_t underlined_length, const char *format, ...);
void velo_log_internal(velo_log_type_t type, velo_diagnostic_code_t code, const char *format, ...);

_Noreturn void velo_panic(velo_diagnostic_code_t code);

/**
 * the `TOKEN` argument has to be token-like.
 * Meaning, it has to have the following member vars:
 * 
 * - size_t line;           // the source line
 * - size_t col;            // the source column
 * - const char *file;      // the source filename
 * - const char *str;       // the start pointer to the token's string in the source content
 * - size_t str_len;        // the length of that token's string in the source content
 */
#define velo_log_token_errf(TOKEN, DIAGNOSTIC_CODE, ...) \
    velo_log_token_underlined(VELO_LOG_TYPE_ERROR, (DIAGNOSTIC_CODE), (TOKEN)->line, (TOKEN)->col, (TOKEN)->file, (TOKEN)->str, (TOKEN)->str_len, __VA_ARGS__);

#define velo_log_token_err(TOKEN, DIAGNOSTIC_CODE) \
    velo_log_token_underlined(VELO_LOG_TYPE_ERROR, (DIAGNOSTIC_CODE), (TOKEN)->line, (TOKEN)->col, (TOKEN)->file, (TOKEN)->str, (TOKEN)->str_len, NULL);

#define velo_log_token_warnf(TOKEN, DIAGNOSTIC_CODE, ...) \
    velo_log_token_underlined(VELO_LOG_TYPE_WARNING, (DIAGNOSTIC_CODE), (TOKEN)->line, (TOKEN)->col, (TOKEN)->file, (TOKEN)->str, (TOKEN)->str_len, __VA_ARGS__);

#define velo_log_token_warn(TOKEN, DIAGNOSTIC_CODE) \
    velo_log_token_underlined(VELO_LOG_TYPE_WARNING, (DIAGNOSTIC_CODE), (TOKEN)->line, (TOKEN)->col, (TOKEN)->file, (TOKEN)->str, (TOKEN)->str_len, NULL);
    
#define velo_log_tok(TOKEN) \
    velo_log(VELO_BOLD "%s:%zu:%zu: " VELO_RESET "type=%d; value='%.*s'\n", (TOKEN)->file, (TOKEN)->line, (TOKEN)->col, (TOKEN)->type, (int)(TOKEN)->str_len, (TOKEN)->str)

const char *velo_log_type_str(velo_log_type_t type, int32_t uppercase);
velo_log_format_t velo_log_get_format();
void velo_log_set_options(velo_args_t *args);
