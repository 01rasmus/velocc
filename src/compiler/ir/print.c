#include <inttypes.h>
#include <stdio.h>
#include "print.h"
#include "ins.h"
#include "ir.h"

static inline const char *type_string(velo_ir_type_t type) {
    switch(type) {
        case VELO_IR_TYPE_U8: return "U8";
        case VELO_IR_TYPE_U16: return "U16";
        case VELO_IR_TYPE_U32: return "U32";
        case VELO_IR_TYPE_U64: return "U64";
        case VELO_IR_TYPE_I8: return "I8";
        case VELO_IR_TYPE_I16: return "I16";
        case VELO_IR_TYPE_I32: return "I32";
        case VELO_IR_TYPE_I64: return "I64";
        case VELO_IR_TYPE_F32: return "F32";
        case VELO_IR_TYPE_F64: return "F64";
        case VELO_IR_TYPE_PTR: return "PTR";
        case VELO_IR_TYPE_VOID: return "VOID";
        default: return "UNKNOWN";
    }
}

static inline void print_operand(velo_ir_ins_operand_t op) {
    if(op.type == VELO_IR_OPERAND_IMM) {
        fprintf(stdout, " %" PRIu64, op.imm);
    } else {
        fprintf(stdout, " R%" PRIu64, op.reg);
    }
}

static inline void print_arg(velo_ir_ins_arg_t *arg) {
    print_operand(arg->value);
    fprintf(stdout, "(%s)", type_string(arg->type));
}

static inline void print_jump_compare_type(velo_ir_ins_jump_type_t type) {
    switch(type) {
        case VELO_IR_INS_JUMP_ALWAYS: fprintf(stdout, " ALWAYS"); break;
        case VELO_IR_INS_JUMP_ZERO: fprintf(stdout, " ZERO"); break;
    }
}

void velo_ir_print(velo_ir_t *ir) {
    for(size_t i = 0; i < ir->function_count; i++) {
        velo_ir_print_func(ir->functions[i]);
    }
}

void velo_ir_print_func(velo_ir_func_t *f) {
    fprintf(stdout, "func '%s'", f->name);

    for(size_t i = 0; i < f->instruction_count; i++) {
        velo_ir_ins_t* ins = &f->instructions[i];

        switch(ins->instruction) {
            case VELO_IR_INS_ADD: {
                fprintf(stdout, "\n\tR%zu\t= ADD.%s", ins->arithmetics.dst, type_string(ins->type));
                print_operand(ins->arithmetics.lhs);
                print_operand(ins->arithmetics.rhs);
                break;
            }
            case VELO_IR_INS_SUB: {
                fprintf(stdout, "\n\tR%zu\t= SUB.%s", ins->arithmetics.dst, type_string(ins->type));
                print_operand(ins->arithmetics.lhs);
                print_operand(ins->arithmetics.rhs);
                break;
            }
            case VELO_IR_INS_LOAD: {
                fprintf(stdout, "\n\tR%" PRIu64 "\t= LOAD.%s", ins->load.dst, type_string(ins->type));
                print_operand(ins->load.addr);
                break;
            }
            case VELO_IR_INS_STORE: {
                fprintf(stdout, "\n\t\t  STORE.%s", type_string(ins->type));
                print_operand(ins->store.addr);
                print_operand(ins->store.value);
                break;
            }
            case VELO_IR_INS_ALLOCA: {
                fprintf(stdout, "\n\tR%" PRIu64 "\t= ALLOCA", ins->alloca.dst);
                print_operand(ins->alloca.size);
                break;
            }
            case VELO_IR_INS_LABEL: {
                fprintf(stdout, "\nlabel_%" PRIu64 ":" , ins->label);
                break;
            }
            case VELO_IR_INS_JUMP: {
                fprintf(stdout, "\n\tjump  'label_%" PRIu64 "'", ins->jump.dst);
                print_operand(ins->jump.condition);
                print_jump_compare_type(ins->jump.type);
                break;
            }
            case VELO_IR_INS_CALL: {
                fprintf(stdout, "\n\tR%zu\t= CALL.%s '%s'", ins->call.dst, type_string(ins->type), ins->call.symbol);
                for(size_t i = 0; i < ins->call.arg_count; i++) {
                    print_arg(&ins->call.args[i]);
                }
                break;
            }
            case VELO_IR_INS_RET: {
                fprintf(stdout, "\n\tRET");
                break;
            }
        }
    }
    fprintf(stdout, "\n");
}