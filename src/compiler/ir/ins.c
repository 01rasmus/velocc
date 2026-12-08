#include "common/arr.h"
#include "ins.h"

velo_ir_ins_operand_t velo_ir_ins_operand_imm(uint64_t constant) {
    return (velo_ir_ins_operand_t){
        .type = VELO_IR_OPERAND_IMM,
        .imm = constant,
    };
}

velo_ir_ins_operand_t velo_ir_ins_operand_reg(velo_ir_reg_t reg) {
    return (velo_ir_ins_operand_t){
        .type = VELO_IR_OPERAND_REG,
        .reg = reg,
    };
}

velo_ir_ins_arg_t velo_ir_ins_arg(velo_ir_type_t type, velo_ir_ins_operand_t value) {
    return (velo_ir_ins_arg_t){
        .type = type,
        .value = value
    };
}

velo_ir_ins_t velo_ir_ins_add(velo_ir_type_t type, velo_ir_reg_t dst, velo_ir_ins_operand_t lhs, velo_ir_ins_operand_t rhs) {
    return (velo_ir_ins_t){
        .instruction = VELO_IR_INS_ADD,
        .type = type,
        .arithmetics = {
            .dst = dst,
            .lhs = lhs,
            .rhs = rhs
        }
    };
}

velo_ir_ins_t velo_ir_ins_sub(velo_ir_type_t type, velo_ir_reg_t dst, velo_ir_ins_operand_t lhs, velo_ir_ins_operand_t rhs) {
    return (velo_ir_ins_t){
        .instruction = VELO_IR_INS_SUB,
        .type = type,
        .arithmetics = {
            .dst = dst,
            .lhs = lhs,
            .rhs = rhs
        }
    };
}

velo_ir_ins_t velo_ir_ins_load(velo_ir_type_t type, velo_ir_reg_t dst, velo_ir_ins_operand_t addr) {
    return (velo_ir_ins_t){
        .instruction = VELO_IR_INS_LOAD,
        .type = type,
        .load = {
            .dst = dst,
            .addr = addr
        }
    };
}

velo_ir_ins_t velo_ir_ins_store(velo_ir_type_t type, velo_ir_ins_operand_t addr, velo_ir_ins_operand_t value) {
    return (velo_ir_ins_t){
        .instruction = VELO_IR_INS_STORE,
        .type = type,
        .store = {
            .addr = addr,
            .value = value
        }
    };
}

velo_ir_ins_t velo_ir_ins_alloca(velo_ir_reg_t dst, velo_ir_ins_operand_t size) {
    return (velo_ir_ins_t){
        .instruction = VELO_IR_INS_ALLOCA,
        .type = VELO_IR_TYPE_PTR,
        .alloca = {
            .dst = dst,
            .size = size
        }
    };
}

velo_ir_ins_t velo_ir_ins_label(velo_ir_label_t label) {
    return (velo_ir_ins_t){
        .instruction = VELO_IR_INS_LABEL,
        .label = label,
    };
}

velo_ir_ins_t velo_ir_ins_jump(velo_ir_type_t type, velo_ir_label_t dst, velo_ir_ins_operand_t condition, velo_ir_ins_jump_type_t jump_type) {
    return (velo_ir_ins_t){
        .instruction = VELO_IR_INS_JUMP,
        .type = type,
        .jump = {
            .dst = dst,
            .condition = condition,
            .type = jump_type
        }
    };
}

velo_ir_ins_t velo_ir_ins_call(velo_ir_type_t ret_type, velo_ir_reg_t dst, const velo_ir_ins_arg_t *args, size_t arg_count, const char *symbol) {
    velo_ir_ins_arg_t *args_copy = velo_ir_ins_copy_args(args, arg_count);

    return (velo_ir_ins_t){
        .instruction = VELO_IR_INS_CALL,
        .type = ret_type,
        .call = {
            .dst = dst,
            .symbol = symbol,
            .args = args_copy,  //todo: maybe make all instructions be heap allocated so that we can make error codes easier?
            .arg_count = args_copy ? arg_count : 0,
        }
    };
}

velo_ir_ins_t velo_ir_ins_ret_void() {
    return (velo_ir_ins_t){
        .instruction = VELO_IR_INS_RET,
    };
}

velo_ir_ins_arg_t *velo_ir_ins_copy_args(const velo_ir_ins_arg_t *in, size_t count) {
    velo_ir_ins_arg_t *new = NULL;

    for(size_t i = 0; i < count; i++) {
        if(!velo_arr_push(new, in[i])) {
            goto err;
        }
    }

    return new;
err:
    velo_arr_free(new);
    return NULL;
}

void velo_ir_ins_free(velo_ir_ins_t *ins) {
    if(!ins) {
        return;
    }

    if(ins->instruction == VELO_IR_INS_CALL) {
        velo_arr_free(ins->call.args);
        ins->call.args = NULL;
        ins->call.arg_count = 0;
    }
}