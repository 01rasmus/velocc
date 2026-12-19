#pragma once
#include <stdint.h>
#include "common/arena.h"

typedef struct velo_ir_func_t velo_ir_func_t;
typedef struct velo_ir_reg_t velo_ir_reg_t;

typedef struct velo_ir_module_t {
    velo_arena_allocator_t *allocator;

    //linked lists
    velo_ir_func_t *fn_first;
    velo_ir_func_t *fn_last;
    velo_ir_reg_t *reg_first;
    velo_ir_reg_t *reg_last;

    //counters
    uint64_t reg_counter;
} velo_ir_module_t;

velo_ir_module_t *velo_ir_module_new();

/**
 * allocation functions
 */
velo_ir_func_t *velo_ir_module_alloc_func(velo_ir_module_t *module);
velo_ir_reg_t *velo_ir_module_alloc_reg(velo_ir_module_t *module);
 
/**
 * frees all of the internal objects as well
 */
void velo_ir_module_free(velo_ir_module_t *module);
