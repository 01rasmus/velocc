#include <ctype.h>
#include <stdarg.h>
#include "unicode.h"
#include "log.h"

static const char *find_start(const char *start) {

    while(*start) {
        if(*start == '\n' || *start == '\r') {
            break;
        }
        start--;
    }
    
    return start + 1;
}

void velo_log_underlined_err(size_t line, size_t col, const char *file, const char *start, size_t underlined_length, const char *format, ...) {
    const char *line_start = find_start(start);
    const char *line_end = strpbrk(start, "\n\r");
    size_t line_length = line_end - line_start;
    velo_log_err(VELO_BOLD "%s:%zu:%zu: " VELO_RESET, file, line, col);

    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    fputc('\n', stderr);

    int line_str_len = snprintf(NULL, 0, "%zu", line);
    fputc(' ', stderr);
    for(int i = 0; i < (4 - line_str_len); i++) {
        fputc(' ', stderr);
    }
    fprintf(stderr, "%zu | %.*s\n", line, (int)line_length, line_start);
    fprintf(stderr, "      | ");

    size_t offset = 0;
    for(size_t i = 0; i < col - 1; i++) {

        //make sure we print tabs as tabs and not a single space,
        //otherwise the red arrows that are printed further down
        //will be misplaced
        if(isspace(line_start[i])) {
            fputc(line_start[i], stderr);
            offset += 1;
        } else {
            velo_unicode_t decoded;
            size_t byte_width = velo_unicode_decode(line_start + offset, &decoded);
            int32_t display_width = velo_unicode_display_width(decoded);
            if(display_width == -1) {
                display_width = 1;
            }
            if(byte_width == 0) {
                byte_width = 1;
            }
            
            offset += byte_width;
            for(int32_t w = 0; w < display_width; w++) {
                fputc(' ', stderr);
            }
        }
    }
    
    fprintf(stderr, VELO_RED VELO_BOLD);
    for(size_t i = 0; i < underlined_length; i++) {
        fputc('^', stderr);
    }
    fprintf(stderr, VELO_RESET "\n");
}
