#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "cli/args.h"
#include "diagnostic.h"
#include "unicode.h"
#include "log.h"

static velo_log_format_t _velo_log_format = VELO_LOG_FORMAT_DEFAULT;
static int32_t _velo_print_diagnostic_codes = 0;

static const char *find_start(const char *start) {

    while(*start) {
        if(*start == '\n' || *start == '\r') {
            break;
        }
        start--;
    }
    
    return start + 1;
}

void velo_log_internal(velo_log_type_t type, velo_diagnostic_code_t code, const char *format, ...) {

    if(_velo_log_format == VELO_LOG_FORMAT_CODE) {
        fprintf(stderr, "%s:%s", velo_log_type_str(type, 1), velo_diagnostic_code_str_short(code));
        if(_velo_print_diagnostic_codes) {
            fprintf(stderr, ":0X%07X\n", (uint32_t)code);
        } else {
            fputc('\n', stderr);
        }
        return;
    }

    //print normally
    fputs(velo_log_type_str(type, 0), stderr);

    if(format) {
        va_list args;
        va_start(args, format);
        vfprintf(stderr, format, args);
        va_end(args);
    } else {
        fputs(velo_diagnostic_code_str_long(code), stderr);
    }
    if(_velo_print_diagnostic_codes) {
        fprintf(stderr, VELO_BOLD " [0x%07X]\n" VELO_RESET, code);
    } else {
        fputc('\n', stderr);
    }
}

void velo_log_token_underlined(velo_log_type_t type, velo_diagnostic_code_t code, size_t line, size_t col, const char *file, const char *start, size_t underlined_length, const char *format, ...) {

    //if it is in diagnostic mode, only print "LOG_TYPE:LINE:COL:SHORT_STR"
    if(_velo_log_format == VELO_LOG_FORMAT_CODE) {
        fprintf(stderr, "%s:%zu:%zu:%s", velo_log_type_str(type, 1), line, col, velo_diagnostic_code_str_short(code));
        if(_velo_print_diagnostic_codes) {
            fprintf(stderr, ":0X%07X\n", (uint32_t)code);
        } else {
            fputc('\n', stderr);
        }
        return;
    }

    //otherwise, print it normally
    const char *line_start = find_start(start);
    const char *line_end = strpbrk(start, "\n\r");
    size_t line_length = line_end - line_start;
    fputs(velo_log_type_str(type, 0), stderr);
    fprintf(stderr, VELO_BOLD "%s:%zu:%zu: " VELO_RESET, file, line, col);

    if(format) {
        va_list args;
        va_start(args, format);
        vfprintf(stderr, format, args);
        va_end(args);
    } else {
        fputs(velo_diagnostic_code_str_long(code), stderr);
    }
    if(_velo_print_diagnostic_codes) {
        fprintf(stderr, VELO_BOLD " [0x%07X]\n" VELO_RESET, code);
    } else {
        fputc('\n', stderr);
    }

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

_Noreturn void velo_panic(velo_diagnostic_code_t code) {
    velo_log_internal(VELO_LOG_TYPE_FATAL_ERROR, code, NULL);
    exit(EXIT_FAILURE);
}

const char *velo_log_type_str(velo_log_type_t type, int32_t uppercase) {
    if(uppercase) {
        switch(type) {
            case VELO_LOG_TYPE_INFO: return "INFO";
            case VELO_LOG_TYPE_ERROR: return "ERR";
            case VELO_LOG_TYPE_WARNING: return "WARN";
            case VELO_LOG_TYPE_DEBUG: return "DEBUG";
            case VELO_LOG_TYPE_RAWR: return "RAWR";
            case VELO_LOG_TYPE_FATAL_ERROR: return "FATAL_ERROR";
        }
    }

    switch(type) {
        case VELO_LOG_TYPE_ERROR: return VELO_BOLD VELO_NAME VELO_RED "error: " VELO_RESET;
        case VELO_LOG_TYPE_WARNING: return VELO_BOLD VELO_NAME VELO_YELLOW "warning: " VELO_RESET;
        case VELO_LOG_TYPE_DEBUG: return VELO_BOLD VELO_NAME VELO_CYAN "debug: " VELO_RESET;
        case VELO_LOG_TYPE_RAWR: return VELO_BOLD VELO_NAME VELO_GREEN "rawr: " VELO_RESET;
        case VELO_LOG_TYPE_FATAL_ERROR: return VELO_BOLD VELO_NAME VELO_RED "fatal error: " VELO_RESET;
        default:
        case VELO_LOG_TYPE_INFO: return VELO_BOLD VELO_NAME VELO_WHITE "info: " VELO_RESET;
    }
}

velo_log_format_t velo_log_get_format() {
    return _velo_log_format;
}

void velo_log_set_options(velo_args_t *args) {
    _velo_print_diagnostic_codes = args->print_diagnostic_codes;
    _velo_log_format = args->diagnostic_format;
}
