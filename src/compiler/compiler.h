#pragma once
#include <stdint.h>
#include "common/measure.h"
#include "cli/args.h"

typedef struct velo_ir_module_t velo_ir_module_t; 
typedef struct velo_target_t velo_target_t;
typedef struct velo_args_t velo_args_t;

typedef struct velo_compiler_frontend_t {
    const char *file_ending;
    velo_ir_module_t *(*compile)(const char *filename, const char *content, velo_args_t *args, velo_measurements_t *measurements);
} velo_compiler_frontend_t;

int32_t velo_compile(const char *filename, const velo_target_t *target, velo_args_t *args, velo_measurements_t *measurements);
