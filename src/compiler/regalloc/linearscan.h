#pragma once
#include <stdint.h>

typedef struct velo_ir_func_t velo_ir_func_t;
typedef struct velo_target_t velo_target_t;

int32_t velo_regalloc_linearscan(velo_ir_func_t *func, const velo_target_t *target);
