#pragma once
#include <stddef.h>
#include <stdint.h>
#include "common/arena.h"
#include "reg.h"

typedef struct velo_ir_ins_t velo_ir_ins_t;

typedef void (*velo_ir_ins_on_reg_callback_t)(const velo_ir_ins_t *ins, velo_ir_reg_t *def_reg, velo_ir_reg_t *const *used_regs, size_t used_regs_n, void *user);

typedef enum velo_ir_ins_type_t {
    VELO_IR_INS_ALLOCI = 0,
    VELO_IR_INS_ARG,
    VELO_IR_INS_MOV,
    VELO_IR_INS_MOVI,
    VELO_IR_INS_ADD,
    VELO_IR_INS_ADDI,
    VELO_IR_INS_SUB,
    VELO_IR_INS_SUBI,
    VELO_IR_INS_LOAD,
    VELO_IR_INS_STORE,
    VELO_IR_INS_CALL,
    VELO_IR_INS_JUMP,
    VELO_IR_INS_BRANCH,
    VELO_IR_INS_RETURN,
    VELO_IR_INS_RETURNI,
} velo_ir_ins_type_t;

typedef enum velo_ir_condition_t {
    VELO_IR_CND_IS_ZERO,
} velo_ir_condition_t;

typedef struct velo_ir_ins_alloci_t {
    uint64_t size;
    velo_ir_reg_t *ptr;
} velo_ir_ins_alloci_t;

typedef struct velo_ir_ins_arg_t {
    velo_ir_reg_t *dst;
    uint64_t arg_index;
} velo_ir_ins_arg_t;

typedef struct velo_ir_ins_mov_t {
    velo_ir_reg_t *dst;
    velo_ir_reg_t *val;
} velo_ir_ins_mov_t;

typedef struct velo_ir_ins_movi_t {
    velo_ir_reg_t *dst;
    uint64_t val;
} velo_ir_ins_movi_t;

typedef struct velo_ir_ins_add_t {
    velo_ir_reg_t *dst;
    velo_ir_reg_t *lhs;
    velo_ir_reg_t *rhs;
} velo_ir_ins_add_t;

typedef struct velo_ir_ins_addi_t {
    velo_ir_reg_t *dst;
    velo_ir_reg_t *lhs;
    uint64_t rhs;
} velo_ir_ins_addi_t;

typedef struct velo_ir_ins_sub_t {
    velo_ir_reg_t *dst;
    velo_ir_reg_t *lhs;
    velo_ir_reg_t *rhs;
} velo_ir_ins_sub_t;

typedef struct velo_ir_ins_subi_t {
    velo_ir_reg_t *dst;
    velo_ir_reg_t *lhs;
    uint64_t rhs;
} velo_ir_ins_subi_t;

typedef struct velo_ir_ins_load_t {
    velo_ir_reg_t *dst;
    velo_ir_reg_t *address;
} velo_ir_ins_load_t;

typedef struct velo_ir_ins_store_t {
    velo_ir_reg_t *address;
    velo_ir_reg_t *value;
} velo_ir_ins_store_t;

typedef struct velo_ir_ins_call_t {
    const char *symbol;
    velo_ir_reg_t *ret;
    velo_ir_reg_t **args;
    size_t argc;
} velo_ir_ins_call_t;

typedef struct velo_ir_ins_jump_t {
    const velo_ir_bb_t *block;
    velo_ir_reg_t **args;
    size_t argc;
} velo_ir_ins_jump_t;

typedef struct velo_ir_ins_branch_t {
    velo_ir_condition_t cnd_type;
    velo_ir_reg_t *condition;
    const velo_ir_bb_t *dst_if_true;
    const velo_ir_bb_t *dst_if_false;
    velo_ir_reg_t **if_true_args;
    size_t if_true_argc;
    velo_ir_reg_t **if_false_args;
    size_t if_false_argc;
} velo_ir_ins_branch_t;

typedef struct velo_ir_ins_return_t {
    velo_ir_reg_t *value;
} velo_ir_ins_return_t;

typedef struct velo_ir_ins_returni_t {
    uint64_t value;
} velo_ir_ins_returni_t;

typedef struct velo_ir_ins_t {
    velo_ir_ins_type_t type;
    
    union {
        velo_ir_ins_alloci_t alloci;
        velo_ir_ins_arg_t arg;
        velo_ir_ins_mov_t mov;
        velo_ir_ins_movi_t movi;
        velo_ir_ins_add_t add;
        velo_ir_ins_addi_t addi;
        velo_ir_ins_sub_t sub;
        velo_ir_ins_subi_t subi;
        velo_ir_ins_load_t load;
        velo_ir_ins_store_t store;
        velo_ir_ins_call_t call;
        velo_ir_ins_jump_t jump;
        velo_ir_ins_branch_t branch;
        velo_ir_ins_return_t ret;
        velo_ir_ins_returni_t reti;
    };

    //linked list
    velo_ir_ins_t *next;
    velo_ir_ins_t *prev;
} velo_ir_ins_t;

velo_ir_ins_t *velo_ir_ins_new(const velo_ir_bb_t *bb);
velo_ir_reg_t **velo_ir_ins_copy_args(velo_arena_allocator_t *allocator, velo_ir_reg_t **args, size_t count);
void velo_ir_ins_enumerate_registers(velo_ir_ins_t *ins, velo_ir_ins_on_reg_callback_t on_regs, void *user);
