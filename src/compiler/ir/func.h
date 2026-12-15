#pragma once
#include <stdint.h>

typedef struct velo_ir_module_t velo_ir_module_t;

typedef struct velo_ir_func_t {
    velo_ir_module_t *module;
    uint32_t *blocks_indices;
    const char *name;
} velo_ir_func_t;

velo_ir_func_t *velo_ir_func_new(velo_ir_module_t *module, const char *name);
