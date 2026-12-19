#include "common/arena.h"
#include "common/list.h"
#include "common/log.h"
#include "compiler/ir/ins.h"
#include "compiler/ir/reg.h"
#include "module.h"
#include "func.h"
#include "bb.h"

velo_ir_bb_t *velo_ir_bb_new(velo_ir_func_t *func) {
    velo_ir_bb_t *bb = velo_ir_func_alloc_bb(func);
    if(!bb) {
        return NULL;
    }
    bb->state = VELO_IR_BB_STATE_START;
    bb->func = func;
    bb->ins_first = NULL;
    bb->ins_last = NULL;
    return bb;
}

int32_t velo_ir_bb_add_predecessor_edge(velo_ir_bb_t *dst, const velo_ir_bb_t *src, const velo_ir_reg_t **termination_args) {
    velo_ir_bb_predecessor_t *pred = velo_aa_calloc(src->func->module->allocator, 1, sizeof(velo_ir_bb_predecessor_t));
    if(!pred) {
        return 0;
    }
    pred->src = src;
    pred->termination_args = termination_args;
    velo_list_append(dst->pred_first, dst->pred_last, pred);
    return 1;
}

uint64_t velo_ir_bb_id(const velo_ir_bb_t *bb) {
    return bb->index;
}

/**
  * VELO_IR_BB_STATE_START function
  */

const velo_ir_reg_t *velo_ir_bb_emit_alloci(velo_ir_bb_t *bb, uint64_t size) {
    if(bb->state != VELO_IR_BB_STATE_START) {
        return NULL;
    }
    
    const velo_ir_reg_t *reg = velo_ir_reg_new(bb, VELO_IR_TYPE_PTR);
    if(!reg) {
        return NULL;
    }

    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_ALLOCI,
        .alloci = {
            .ptr = reg,
            .size = size,
        },
    };
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return reg;
}

const velo_ir_reg_t *velo_ir_bb_emit_arg(velo_ir_bb_t *bb, velo_ir_type_t arg_type) {
    if(bb->state != VELO_IR_BB_STATE_START) {
        return NULL;
    }

    const velo_ir_reg_t *reg = velo_ir_reg_new(bb, arg_type);
    if(!reg) {
        return NULL;
    }
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_ARG,
        .arg = {
            .dst = reg,
            .arg_index = bb->arg_count++,
        }
    };
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return reg;
}

/**
  * VELO_IR_BB_STATE_MIDDLE functions
  */

const velo_ir_reg_t *velo_ir_bb_emit_mov(velo_ir_bb_t *bb, const velo_ir_reg_t *value) {
    if(bb->state != VELO_IR_BB_STATE_START && bb->state != VELO_IR_BB_STATE_MIDDLE) {
        return NULL;
    }
    bb->state = VELO_IR_BB_STATE_MIDDLE;
    const velo_ir_reg_t *reg = velo_ir_reg_new(bb, value->type);
    if(!reg) {
        return NULL;
    }
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_MOV,
        .mov = {
            .dst = reg,
            .val = value,
        }
    };
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return reg;
}

const velo_ir_reg_t *velo_ir_bb_emit_movi(velo_ir_bb_t *bb, velo_ir_type_t type, const uint64_t value) {
    if(bb->state != VELO_IR_BB_STATE_START && bb->state != VELO_IR_BB_STATE_MIDDLE) {
        return NULL;
    }
    bb->state = VELO_IR_BB_STATE_MIDDLE;
    const velo_ir_reg_t *reg = velo_ir_reg_new(bb, type);
    if(!reg) {
        return NULL;
    }
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_MOVI,
        .movi = {
            .dst = reg,
            .val = value,
        }
    };
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return reg;
}

const velo_ir_reg_t *velo_ir_bb_emit_add(velo_ir_bb_t *bb, const velo_ir_reg_t *lhs, const velo_ir_reg_t *rhs) {
    if(bb->state != VELO_IR_BB_STATE_START && bb->state != VELO_IR_BB_STATE_MIDDLE) {
        return NULL;
    }
    bb->state = VELO_IR_BB_STATE_MIDDLE;
    const velo_ir_reg_t *reg = velo_ir_reg_new(bb, lhs->type);
    if(!reg) {
        return NULL;
    }
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_ADD,
        .add = {
            .dst = reg,
            .lhs = lhs,
            .rhs = rhs,
        }
    };
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return reg;
}

const velo_ir_reg_t *velo_ir_bb_emit_addi(velo_ir_bb_t *bb, const velo_ir_reg_t *lhs, const uint64_t rhs) {
    if(bb->state != VELO_IR_BB_STATE_START && bb->state != VELO_IR_BB_STATE_MIDDLE) {
        return NULL;
    }
    bb->state = VELO_IR_BB_STATE_MIDDLE;
    const velo_ir_reg_t *reg = velo_ir_reg_new(bb, lhs->type);
    if(!reg) {
        return NULL;
    }
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_ADDI,
        .addi = {
            .dst = reg,
            .lhs = lhs,
            .rhs = rhs,
        }
    };
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return reg;
}

const velo_ir_reg_t *velo_ir_bb_emit_sub(velo_ir_bb_t *bb, const velo_ir_reg_t *lhs, const velo_ir_reg_t *rhs) {
    if(bb->state != VELO_IR_BB_STATE_START && bb->state != VELO_IR_BB_STATE_MIDDLE) {
        return NULL;
    }
    bb->state = VELO_IR_BB_STATE_MIDDLE;
    const velo_ir_reg_t *reg = velo_ir_reg_new(bb, lhs->type);
    if(!reg) {
        return NULL;
    }
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_SUB,
        .sub = {
            .dst = reg,
            .lhs = lhs,
            .rhs = rhs,
        }
    };
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return reg;
}

const velo_ir_reg_t *velo_ir_bb_emit_subi(velo_ir_bb_t *bb, const velo_ir_reg_t *lhs, const uint64_t rhs) {
    if(bb->state != VELO_IR_BB_STATE_START && bb->state != VELO_IR_BB_STATE_MIDDLE) {
        return NULL;
    }
    bb->state = VELO_IR_BB_STATE_MIDDLE;
    const velo_ir_reg_t *reg = velo_ir_reg_new(bb, lhs->type);
    if(!reg) {
        return NULL;
    }
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_SUBI,
        .subi = {
            .dst = reg,
            .lhs = lhs,
            .rhs = rhs,
        }
    };
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return reg;
}

const velo_ir_reg_t *velo_ir_bb_emit_load(velo_ir_bb_t *bb, velo_ir_type_t dst_type, const velo_ir_reg_t *src_address) {
    if(bb->state != VELO_IR_BB_STATE_START && bb->state != VELO_IR_BB_STATE_MIDDLE) {
        return NULL;
    }
    bb->state = VELO_IR_BB_STATE_MIDDLE;
    const velo_ir_reg_t *reg = velo_ir_reg_new(bb, dst_type);
    if(!reg) {
        return NULL;
    }
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_LOAD,
        .load = {
            .dst = reg,
            .address = src_address,
        }
    };
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return reg;
}

int32_t velo_ir_bb_emit_store(velo_ir_bb_t *bb, const velo_ir_reg_t *dst_address, const velo_ir_reg_t *value) {
    if(bb->state != VELO_IR_BB_STATE_START && bb->state != VELO_IR_BB_STATE_MIDDLE) {
        return 0;
    }
    bb->state = VELO_IR_BB_STATE_MIDDLE;
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_STORE,
        .store = {
            .value = value,
            .address = dst_address,
        }
    };
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return 1;
}

const velo_ir_reg_t *velo_ir_bb_emit_call(velo_ir_bb_t *bb, velo_ir_type_t ret_type, const char *symbol, const velo_ir_reg_t **args, size_t argc) {
    if(bb->state != VELO_IR_BB_STATE_START && bb->state != VELO_IR_BB_STATE_MIDDLE) {
        return NULL;
    }
    bb->state = VELO_IR_BB_STATE_MIDDLE;
    const velo_ir_reg_t *reg = velo_ir_reg_new(bb, ret_type);
    if(!reg) {
        return NULL;
    }
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_CALL,
        .call = {
            .symbol = symbol,
            .ret = reg,
            .argc = argc,
            .args = velo_ir_ins_copy_args(bb->func->module->allocator, args, argc),
        }
    };
    if(!ins->call.args) {
        return NULL;
    }
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return reg;
}

/**
  * VELO_IR_BB_STATE_LOCKED functions
  */

int32_t velo_ir_bb_emit_jump(velo_ir_bb_t *bb, velo_ir_bb_t *destination_block, const velo_ir_reg_t **args, size_t argc) {
    if(bb->state == VELO_IR_BB_STATE_LOCKED) {
        return 0;
    }
    bb->state = VELO_IR_BB_STATE_LOCKED;

    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_JUMP,
        .jump = {
            .block = destination_block,
            .argc = argc,
            .args = velo_ir_ins_copy_args(bb->func->module->allocator, args, argc),
        }
    };
    if(argc && !ins->jump.args) {
        return 0;
    }
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    if(!velo_ir_bb_add_predecessor_edge(destination_block, bb, ins->jump.args)) {
        return 0;
    }
    return 1;
}

int32_t velo_ir_bb_emit_branch(velo_ir_bb_t *bb, velo_ir_condition_t cnd_type, const velo_ir_reg_t *condition, velo_ir_bb_t *dst_if_true, velo_ir_bb_t *dst_if_false, const velo_ir_reg_t **if_true_args, size_t if_true_argc, const velo_ir_reg_t **if_false_args, size_t if_false_argc) {
    if(bb->state == VELO_IR_BB_STATE_LOCKED) {
        return 0;
    }
    bb->state = VELO_IR_BB_STATE_LOCKED;
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_BRANCH,
        .branch = {
            .cnd_type = cnd_type,
            .condition = condition,
            .dst_if_true = dst_if_true,
            .if_true_argc = if_true_argc,
            .if_true_args = velo_ir_ins_copy_args(bb->func->module->allocator, if_true_args, if_true_argc),
            .dst_if_false = dst_if_false,
            .if_false_argc = if_false_argc,
            .if_false_args = velo_ir_ins_copy_args(bb->func->module->allocator, if_false_args, if_false_argc),
        }
    };
    if(!ins->branch.if_false_args || !ins->branch.if_true_args) {
        return 0;
    }
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    if(!velo_ir_bb_add_predecessor_edge(dst_if_false, bb, ins->branch.if_false_args)) {
        return 0;
    }
    if(!velo_ir_bb_add_predecessor_edge(dst_if_true, bb, ins->branch.if_true_args)) {
        return 0;
    }
    return 1;
}

int32_t velo_ir_bb_emit_return(velo_ir_bb_t *bb, const velo_ir_reg_t *value) {
    if(bb->state == VELO_IR_BB_STATE_LOCKED) {
        return 0;
    }
    bb->state = VELO_IR_BB_STATE_LOCKED;
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_RETURN,
        .ret = {
            .value = value,
        }
    };
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return 1;
}

int32_t velo_ir_bb_emit_returni(velo_ir_bb_t *bb, uint64_t value) {
    if(bb->state == VELO_IR_BB_STATE_LOCKED) {
        return 0;
    }
    bb->state = VELO_IR_BB_STATE_LOCKED;
    velo_ir_ins_t *ins = velo_ir_ins_new(bb);
    *ins = (velo_ir_ins_t){
        .type = VELO_IR_INS_RETURNI,
        .reti = {
            .value = value,
        }
    };
    velo_list_append(bb->ins_first, bb->ins_last, ins);
    return 1;
}
