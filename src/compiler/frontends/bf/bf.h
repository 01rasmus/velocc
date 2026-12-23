#pragma once
#include <stdint.h>
#include "common/measure.h"

typedef struct velo_ir_module_t velo_ir_module_t;
typedef struct velo_args_t velo_args_t;

velo_ir_module_t *velo_bf_compile(const char *filename, const char *content, velo_args_t *args, velo_measurements_t *measurements);
