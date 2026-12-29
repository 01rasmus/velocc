#pragma once
#include <stdint.h>
#include "common/diagnostics/measure.h"

typedef struct velo_ir_module_t velo_ir_module_t;
typedef struct velo_args_t velo_args_t;

velo_ir_module_t *velo_bf_compile(const char *filename, velo_args_t *args, velo_measurements_t *measurements);
