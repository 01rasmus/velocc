#pragma once
#include <stdint.h>
#include "common/time.h"

typedef struct velo_ir_module_t velo_ir_module_t;
typedef struct velo_args_t velo_args_t;

velo_ir_module_t *velo_bf_compile(const char *filename, const char *content, velo_args_t *args, velo_timings_t *timings);
