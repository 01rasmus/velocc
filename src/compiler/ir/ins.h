#pragma once
#include "ir.h"

typedef enum velo_ir_ins_type_t {
    VELO_IR_INS_ADD,
    VELO_IR_INS_SUB,
    VELO_IR_INS_LOAD,
    VELO_IR_INS_STORE,
    VELO_IR_INS_ALLOCA,
    VELO_IR_INS_LABEL,
    VELO_IR_INS_JUMP,
    VELO_IR_INS_CALL,
    VELO_IR_INS_RET,
} velo_ir_ins_type_t;

typedef enum velo_ir_ins_jump_type_t {
    VELO_IR_INS_JUMP_ALWAYS,
    VELO_IR_INS_JUMP_ZERO,
} velo_ir_ins_jump_type_t;

typedef enum velo_ir_ins_operand_type_t {
    VELO_IR_OPERAND_IMM,
    VELO_IR_OPERAND_REG,
} velo_ir_ins_operand_type_t;

typedef struct velo_ir_ins_operand_t {
    velo_ir_ins_operand_type_t type;

    union {
        velo_ir_reg_t reg;
        uint64_t imm;
    };
} velo_ir_ins_operand_t;

typedef struct velo_ir_ins_arg_t {
    velo_ir_type_t type;
    velo_ir_ins_operand_t value;
} velo_ir_ins_arg_t;

typedef struct velo_ir_ins_t {
    velo_ir_ins_type_t instruction;
    velo_ir_type_t type;

    union {
        struct {
            velo_ir_reg_t dst;
            velo_ir_reg_t lhs;
            velo_ir_ins_operand_t rhs;
        } arithmetics;

        struct {
            velo_ir_reg_t dst;
            velo_ir_reg_t addr;
        } load;

        struct {
            velo_ir_reg_t addr;
            velo_ir_reg_t src;
        } store;

        struct {
            velo_ir_reg_t dst;
            velo_ir_ins_operand_t size;
        } alloca;

        struct {
            velo_ir_label_t dst;
            velo_ir_ins_operand_t condition;
            velo_ir_ins_jump_type_t type;
        } jump;

        struct {
            velo_ir_reg_t dst;
            velo_ir_ins_arg_t *args;
            size_t arg_count;
            const char *symbol;
        } call;

        velo_ir_label_t label;
    };
} velo_ir_ins_t;

/**
 * misc creators
 */

velo_ir_ins_operand_t velo_ir_ins_operand_imm(uint64_t constant);
velo_ir_ins_operand_t velo_ir_ins_operand_reg(velo_ir_reg_t reg);
velo_ir_ins_arg_t velo_ir_ins_arg(velo_ir_type_t type, velo_ir_ins_operand_t value);

/**
 * instruction creators
 */

velo_ir_ins_t velo_ir_ins_add(velo_ir_type_t type, velo_ir_reg_t dst, velo_ir_reg_t lhs, velo_ir_ins_operand_t rhs);
velo_ir_ins_t velo_ir_ins_sub(velo_ir_type_t type, velo_ir_reg_t dst, velo_ir_reg_t lhs, velo_ir_ins_operand_t rhs);
velo_ir_ins_t velo_ir_ins_load(velo_ir_type_t type, velo_ir_reg_t dst, velo_ir_reg_t addr); //loads a value from memory into a regsiter
velo_ir_ins_t velo_ir_ins_store(velo_ir_type_t type, velo_ir_reg_t addr, velo_ir_reg_t src); //stores a value from a register to memory
velo_ir_ins_t velo_ir_ins_label(velo_ir_label_t label);
velo_ir_ins_t velo_ir_ins_alloca(velo_ir_reg_t dst, velo_ir_ins_operand_t size);
velo_ir_ins_t velo_ir_ins_jump(velo_ir_type_t type, velo_ir_label_t dst, velo_ir_ins_operand_t condition, velo_ir_ins_jump_type_t jump_type);
velo_ir_ins_t velo_ir_ins_call(velo_ir_type_t ret_type, velo_ir_reg_t dst, const velo_ir_ins_arg_t *args, size_t arg_count, const char *symbol);
velo_ir_ins_t velo_ir_ins_ret_void();


/**
 * memory management
 */

velo_ir_ins_arg_t *velo_ir_ins_copy_args(const velo_ir_ins_arg_t *in, size_t count);
void velo_ir_ins_free(velo_ir_ins_t *ins);