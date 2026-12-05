#include <stdarg.h>
#include "log.h"

void velo_log_underlined_err(size_t line, size_t col, const char *file, const char *start, size_t underlined_length, const char *format, ...) {
    const char *line_start = start - col + 1;
    const char *line_end = strpbrk(line_start, "\n\r");
    size_t line_length = line_end ? line_end - line_start : (col + underlined_length);
    velo_log_err(VELO_BOLD "%s:%zu:%zu: " VELO_RESET, file, line, col);

    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    fputc('\n', stderr);

    int line_str_len = snprintf(NULL, 0, "%zu", line);
    fputc(' ', stderr);
    for(int i = 0; i < (5 - line_str_len); i++) {
        fputc(' ', stderr);
    }
    fprintf(stderr, "%zu | %.*s\n", line, (int)line_length, line_start);
    fprintf(stderr, "       | ");
    for(size_t i = 0; i < col - 1; i++) {
        fputc(' ', stderr);
    }
    fprintf(stderr, VELO_RED VELO_BOLD);
    for(size_t i = 0; i < underlined_length; i++) {
        fputc('^', stderr);
    }
    fprintf(stderr, VELO_RESET "\n");
}