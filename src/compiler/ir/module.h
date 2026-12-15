#pragma once

typedef struct velo_ir_func_t velo_ir_func_t;
typedef struct velo_ir_bb_t velo_ir_bb_t;
typedef struct velo_ir_reg_t velo_ir_reg_t;

/**
 * centralized structure for a whole program.
 * this abstraction owns all of the memory and
 * also acts as an allocator for all other objects
 */
typedef struct velo_ir_module_t {
    velo_ir_func_t **functions;
    velo_ir_bb_t **basic_blocks;
    velo_ir_reg_t **registers;
} velo_ir_module_t;

velo_ir_module_t *velo_ir_module_new();

/**
 * allocation functions
 */
velo_ir_func_t *velo_ir_module_alloc_func(velo_ir_module_t *module);
velo_ir_bb_t *velo_ir_module_alloc_bb(velo_ir_module_t *module);
velo_ir_reg_t *velo_ir_module_alloc_reg(velo_ir_module_t *module);
 
/**
 * frees all of the internal objects as well
 */
void velo_ir_module_free(velo_ir_module_t *module);
