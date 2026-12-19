#pragma once
#include <stdint.h>
#include "compiler/ir/reg.h"

typedef struct velo_ir_module_t velo_ir_module_t;
typedef struct velo_ir_func_t velo_ir_func_t;
typedef struct velo_ir_bb_t velo_ir_bb_t;

typedef struct velo_ir_func_t {
    const char *name;
    velo_ir_type_t return_type;
    velo_ir_module_t *module;

    //bb list
    velo_ir_bb_t *bb_first;
    velo_ir_bb_t *bb_last;
    uint64_t bb_counter;
    
    //linked list
    velo_ir_func_t *next;
    velo_ir_func_t *prev;
} velo_ir_func_t;

velo_ir_func_t *velo_ir_func_new(velo_ir_module_t *module, const char *name, velo_ir_type_t return_type);
velo_ir_bb_t *velo_ir_func_alloc_bb(velo_ir_func_t *func);
