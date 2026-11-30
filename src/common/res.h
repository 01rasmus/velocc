#pragma once

typedef enum velo_exit_code_t {
    VELO_EXIT_OK = 0,
    VELO_EXIT_ERR_ARGS,
    VELO_EXIT_ERR_IO,
    VELO_EXIT_ERR_COMPILE
} velo_exit_code_t;