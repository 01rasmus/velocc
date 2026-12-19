#pragma once
#include <stdio.h>
#include <string.h>

#define VELO_NAME             "velocc"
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

#define velo_log(...) \
    fprintf(stderr, VELO_BOLD VELO_NAME ": " VELO_RESET __VA_ARGS__)

#define velo_log_warn(...) \
    fprintf(stderr, VELO_BOLD VELO_NAME ": " VELO_YELLOW "warning: " VELO_RESET __VA_ARGS__)

#define velo_log_debug(...) \
    fprintf(stderr, VELO_BOLD VELO_NAME ": " VELO_CYAN "debug: " VELO_RESET __VA_ARGS__)
    
#define velo_log_err(...) \
    fprintf(stderr, VELO_BOLD VELO_NAME ": " VELO_RED "error: " VELO_RESET __VA_ARGS__)

void velo_log_underlined_err(size_t line, size_t col, const char *file, const char *start, size_t underlined_length, const char *format, ...);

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
#define velo_log_token_err(TOKEN, ...) \
    velo_log_underlined_err((TOKEN)->line, (TOKEN)->col, (TOKEN)->file, (TOKEN)->str, (TOKEN)->str_len, __VA_ARGS__);

#define velo_log_tok(TOKEN) \
    velo_log(VELO_BOLD "%s:%zu:%zu: " VELO_RESET "type=%d; value='%.*s'\n", (TOKEN)->file, (TOKEN)->line, (TOKEN)->col, (TOKEN)->type, (int)(TOKEN)->str_len, (TOKEN)->str)
