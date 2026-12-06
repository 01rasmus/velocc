#pragma once
#include <stdint.h>

typedef struct velo_compiler_frontend_t {
    const char *file_ending;
    int32_t (*compile)(const char *filename, const char *content);
} velo_compiler_frontend_t;

int32_t velo_compile(const char *filename);