#pragma once
#include <stddef.h>
#include <stdint.h>
#include "reg.h"
#include "ins.h"

typedef struct velo_ir_bb_predecessor_t velo_ir_bb_predecessor_t;
typedef struct velo_ir_func_t velo_ir_func_t;
typedef struct velo_ir_bb_t velo_ir_bb_t;

typedef enum velo_ir_bb_state_t {
    VELO_IR_BB_STATE_START,
    VELO_IR_BB_STATE_MIDDLE,
    VELO_IR_BB_STATE_LOCKED,
} velo_ir_bb_state_t;

typedef struct velo_ir_bb_predecessor_t {
    velo_ir_bb_predecessor_t *next;
    velo_ir_bb_predecessor_t *prev;

    velo_ir_bb_t *src;                          //the predecessor basic block
    velo_ir_reg_t **termination_args;     //its termination arguments
} velo_ir_bb_predecessor_t;

typedef struct velo_ir_bb_liveness_t {
    velo_ir_reg_t **def_reg;
    size_t def_reg_n;
    velo_ir_reg_t **used_reg;
    size_t used_reg_n;

    //in/out
    velo_ir_reg_t **live_in;
    velo_ir_reg_t **live_out;
} velo_ir_bb_liveness_t;

typedef struct velo_ir_bb_t {
    velo_ir_bb_state_t state;
    velo_ir_func_t *func;
    uint64_t index;
    uint64_t arg_count;

    //linked list
    velo_ir_bb_t *next;
    velo_ir_bb_t *prev;
    
    //instruction list
    velo_ir_ins_t *ins_first;
    velo_ir_ins_t *ins_last;

    //predecessors list
    velo_ir_bb_predecessor_t *pred_first;
    velo_ir_bb_predecessor_t *pred_last;

    //liveness information
    velo_ir_bb_liveness_t liveness;
} velo_ir_bb_t;

velo_ir_bb_t *velo_ir_bb_new(velo_ir_func_t *func);
int32_t velo_ir_bb_add_predecessor_edge(velo_ir_bb_t *dst, velo_ir_bb_t *src, velo_ir_reg_t **termination_args);
uint64_t velo_ir_bb_id(const velo_ir_bb_t *bb);

/**
  * the following functions can only be used in the START state
  */
velo_ir_reg_t *velo_ir_bb_emit_alloci(velo_ir_bb_t *bb, uint64_t size);
velo_ir_reg_t *velo_ir_bb_emit_arg(velo_ir_bb_t *bb, velo_ir_type_t arg_type);

/**
  * the following functions transition into the MIDDLE state.
  * the START functions can not be used in the MIDDLE state
  */
velo_ir_reg_t *velo_ir_bb_emit_add(velo_ir_bb_t *bb, velo_ir_reg_t *lhs, velo_ir_reg_t *rhs);
velo_ir_reg_t *velo_ir_bb_emit_addi(velo_ir_bb_t *bb, velo_ir_reg_t *lhs, const uint64_t rhs);

velo_ir_reg_t *velo_ir_bb_emit_sub(velo_ir_bb_t *bb, velo_ir_reg_t *lhs, velo_ir_reg_t *rhs);
velo_ir_reg_t *velo_ir_bb_emit_subi(velo_ir_bb_t *bb, velo_ir_reg_t *lhs, const uint64_t rhs);

velo_ir_reg_t *velo_ir_bb_emit_mov(velo_ir_bb_t *bb, velo_ir_reg_t *value);
velo_ir_reg_t *velo_ir_bb_emit_movi(velo_ir_bb_t *bb, velo_ir_type_t type, const uint64_t value);

velo_ir_reg_t *velo_ir_bb_emit_load(velo_ir_bb_t *bb, velo_ir_type_t dst_type, velo_ir_reg_t *src_address);
int32_t velo_ir_bb_emit_store(velo_ir_bb_t *bb, velo_ir_reg_t *dst_address, velo_ir_reg_t *value);

velo_ir_reg_t *velo_ir_bb_emit_call(velo_ir_bb_t *bb, velo_ir_type_t ret_type, const char *symbol, velo_ir_reg_t **args, size_t argc);

/**
  * the following functions transition into the LOCKED state.
  * no emit function can be used after a basic block is in the locked state
  * (that means that only one branch instruction is allowed)
  */

int32_t velo_ir_bb_emit_jump(velo_ir_bb_t *bb, velo_ir_bb_t *destination_block, velo_ir_reg_t **args, size_t argc);
int32_t velo_ir_bb_emit_branch(velo_ir_bb_t *bb, velo_ir_condition_t cnd_type, velo_ir_reg_t *condition, velo_ir_bb_t *dst_if_true, velo_ir_bb_t *dst_if_false, velo_ir_reg_t **if_true_args, size_t if_true_argc, velo_ir_reg_t **if_false_args, size_t if_false_argc);
int32_t velo_ir_bb_emit_returni(velo_ir_bb_t *bb, uint64_t value);
int32_t velo_ir_bb_emit_return(velo_ir_bb_t *bb, velo_ir_reg_t *value);
