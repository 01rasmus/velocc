#pragma once
#include <stdio.h>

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

#define velo_log_err(...) \
    fprintf(stderr, VELO_BOLD VELO_NAME ": " VELO_RED "error: " VELO_RESET __VA_ARGS__)
