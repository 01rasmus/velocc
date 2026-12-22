#pragma once
#include <stdint.h>

typedef struct velo_ir_bb_t velo_ir_bb_t;
typedef struct velo_ir_ins_t velo_ir_ins_t;
typedef struct velo_ir_reg_t velo_ir_reg_t;

typedef enum velo_ir_type_t {
    VELO_IR_TYPE_VOID,
    VELO_IR_TYPE_PTR,
    VELO_IR_TYPE_U8,
    VELO_IR_TYPE_U16,
    VELO_IR_TYPE_U32,
    VELO_IR_TYPE_U64,
    VELO_IR_TYPE_I8,
    VELO_IR_TYPE_I16,
    VELO_IR_TYPE_I32,
    VELO_IR_TYPE_I64,
    VELO_IR_TYPE_F32,
    VELO_IR_TYPE_F64
} velo_ir_type_t;

typedef struct velo_ir_reg_t {
    velo_ir_type_t type;
    uint64_t id;
    
    //linked list
    velo_ir_reg_t *next;
    velo_ir_reg_t *prev;

    //register allocation
    int64_t phys_reg;
    int64_t def;
    int64_t last_used;
} velo_ir_reg_t;

velo_ir_reg_t *velo_ir_reg_new(const velo_ir_bb_t *bb, velo_ir_type_t type);
uint64_t velo_ir_reg_id(const velo_ir_reg_t *reg);
