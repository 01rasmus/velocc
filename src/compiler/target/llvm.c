#include <inttypes.h>
#include <stdint.h>
#include "compiler/ir/module.h"
#include "compiler/ir/func.h"
#include "compiler/ir/ins.h"
#include "compiler/ir/bb.h"
#include "common/arr.h"
#include "common/btree.h"
#include "common/log.h"
#include "compiler/ir/reg.h"
#include "llvm.h"

typedef struct caller_arg_t {
    const velo_ir_bb_t *caller_block;
    const velo_ir_reg_t *caller_value;
} caller_arg_t;

const char *llvm_type(velo_ir_type_t type) {
    switch (type) {
        case VELO_IR_TYPE_VOID: return "void";
        case VELO_IR_TYPE_PTR:  return "ptr";
        case VELO_IR_TYPE_U8:   return "i8";
        case VELO_IR_TYPE_U16:  return "i16";
        case VELO_IR_TYPE_U32:  return "i32";
        case VELO_IR_TYPE_U64:  return "i64";
        case VELO_IR_TYPE_I8:   return "i8";
        case VELO_IR_TYPE_I16:  return "i16";
        case VELO_IR_TYPE_I32:  return "i32";
        case VELO_IR_TYPE_I64:  return "i64";
        case VELO_IR_TYPE_F32:  return "f32";
        case VELO_IR_TYPE_F64:  return "f64";
    }
    return "unk";
}

static int cmpr_caller_args(const void *a, const void *b) {
    const caller_arg_t *lhs = a;
    const caller_arg_t *rhs = b;

    uintptr_t lb = (uintptr_t)lhs->caller_block;
    uintptr_t rb = (uintptr_t)rhs->caller_block;
    uintptr_t lv = (uintptr_t)lhs->caller_value;
    uintptr_t rv = (uintptr_t)rhs->caller_value;
    
    if(lb == rb) {
        if(lv > rv) {
            return 1;
        }
        if(lv < rv) {
            return -1;
        }
        return 0;
    }
    
    if(lb > rb) {
        return 1;
    }
    if(lb < rb) {
        return -1;
    }
    return 0;
}

static caller_arg_t *accumulate_caller_args(const velo_ir_func_t *func, const velo_ir_bb_t *bb, uint64_t arg_index) {
    caller_arg_t *args = NULL;

    for(size_t i = 0; i < velo_arr_len(func->blocks_indices); i++) {
        uint64_t bb_index = func->blocks_indices[i];
        velo_ir_bb_t *other = func->module->basic_blocks[bb_index];

        for(size_t ii = 0; ii < velo_arr_len(other->instructions); ii++) {
            velo_ir_ins_t *ins = &other->instructions[ii];

            switch(ins->type) {
                case VELO_IR_INS_JUMP: {
                    if(ins->jump.block == bb) {
                        caller_arg_t ca = {
                            .caller_value = ins->jump.args[arg_index],
                            .caller_block = other
                        };
                        if(!velo_btree_find(args, &ca, cmpr_caller_args)) {
                            velo_btree_ins(args, &ca, cmpr_caller_args);
                        }
                    }
                    break;
                }
                case VELO_IR_INS_BRANCH: {
                    if(ins->branch.dst_if_true == bb) {
                        caller_arg_t ca1 = {
                            .caller_value = ins->branch.if_true_args[arg_index],
                            .caller_block = other
                        };
                        if(!velo_btree_find(args, &ca1, cmpr_caller_args)) {
                            velo_btree_ins(args, &ca1, cmpr_caller_args);
                        }
                    }
                    if(ins->branch.dst_if_false == bb) {
                        caller_arg_t ca2 = {
                            .caller_value = ins->branch.if_false_args[arg_index],
                            .caller_block = other
                        };
                        if(!velo_btree_find(args, &ca2, cmpr_caller_args)) {
                            velo_btree_ins(args, &ca2, cmpr_caller_args);
                        }
                    }
                    break;
                }
                default:
                    break;
            }
        }
    }
    
    return args;
}

static void emit_arguments(FILE *f, const velo_ir_reg_t **args, size_t argc) {
    for(size_t i = 0; i < argc; i++) {
        if(i) {
            fprintf(f, ", ");
        }
        fprintf(f, "%s %%r%" PRIu64, llvm_type(args[i]->type), velo_ir_reg_id(args[i]));
    }
}

static int32_t emit_bb(FILE *f, velo_ir_bb_t *bb) {
    int32_t res = 1;
    
    fprintf(f, "\nl%"PRIu64 ":", velo_ir_bb_id(bb));
    for(size_t i = 0; i < velo_arr_len(bb->instructions); i++) {
        velo_ir_ins_t *ins = &bb->instructions[i];
        switch(ins->type) {
            case VELO_IR_INS_ALLOCI: {
                fprintf(f, "\n\t%%r%" PRIu64 " = alloca i8, i64 %" PRIu64, velo_ir_reg_id(ins->alloci.ptr), ins->alloci.size);
                break;
            }
            case VELO_IR_INS_MOV: {
                fprintf(f, "\n\t%%r%" PRIu64 " = add %s 0, %%r%" PRIu64, velo_ir_reg_id(ins->mov.dst), llvm_type(ins->mov.dst->type), velo_ir_reg_id(ins->mov.val));
                break;
            }
            case VELO_IR_INS_MOVI: {
                fprintf(f, "\n\t%%r%" PRIu64 " = add %s 0, %" PRIu64, velo_ir_reg_id(ins->movi.dst), llvm_type(ins->movi.dst->type), ins->movi.val);
                break;
            }
            case VELO_IR_INS_ADD: {
                if(ins->add.lhs->type == VELO_IR_TYPE_PTR) {
                    fprintf(f, "\n\t%%r%" PRIu64 " = getelementptr i8, ptr %%r%" PRIu64 ", %s %%r%" PRIu64, velo_ir_reg_id(ins->add.dst), velo_ir_reg_id(ins->add.lhs), llvm_type(ins->add.rhs->type), velo_ir_reg_id(ins->add.rhs));
                } else {
                    fprintf(f, "\n\t%%r%" PRIu64 " = add %s", velo_ir_reg_id(ins->add.dst), llvm_type(ins->add.dst->type));
                    fprintf(f, " %%r%" PRIu64, velo_ir_reg_id(ins->add.lhs));
                    fprintf(f, ", %%r%" PRIu64, velo_ir_reg_id(ins->add.rhs));
                }
                break;
            }
            case VELO_IR_INS_ADDI: {
                if(ins->add.lhs->type == VELO_IR_TYPE_PTR) {
                    fprintf(f, "\n\t%%r%" PRIu64 " = getelementptr i8, ptr %%r%" PRIu64 ", i64 %" PRIu64, velo_ir_reg_id(ins->addi.dst), velo_ir_reg_id(ins->addi.lhs), ins->addi.rhs);
                } else {
                    fprintf(f, "\n\t%%r%" PRIu64 " = add %s", velo_ir_reg_id(ins->addi.dst), llvm_type(ins->addi.dst->type));
                    fprintf(f, " %%r%" PRIu64, velo_ir_reg_id(ins->addi.lhs));
                    fprintf(f, ", %" PRIu64, ins->addi.rhs);
                }
                break;
            }
            case VELO_IR_INS_SUB: {
                if(ins->add.lhs->type == VELO_IR_TYPE_PTR) {
                    fprintf(f, "\n\t%%neg%" PRIu64 " = sub %s 0, %%r%" PRIu64, velo_ir_reg_id(ins->add.dst), llvm_type(ins->add.rhs->type), velo_ir_reg_id(ins->add.rhs));
                    fprintf(f, "\n\t%%r%" PRIu64 " = getelementptr i8, ptr %%r%" PRIu64 ", %s %%neg%" PRIu64, velo_ir_reg_id(ins->add.dst), velo_ir_reg_id(ins->add.lhs), llvm_type(ins->add.rhs->type), velo_ir_reg_id(ins->add.dst));
                } else {
                    fprintf(f, "\n\t%%r%" PRIu64 " = sub %s", velo_ir_reg_id(ins->sub.dst), llvm_type(ins->sub.dst->type));
                    fprintf(f, " %%r%" PRIu64, velo_ir_reg_id(ins->sub.lhs));
                    fprintf(f, ", %%r%" PRIu64, velo_ir_reg_id(ins->sub.rhs));
                }
                break;
            }
            case VELO_IR_INS_SUBI: {
                if(ins->add.lhs->type == VELO_IR_TYPE_PTR) {
                    fprintf(f, "\n\t%%r%" PRIu64 " = getelementptr i8, ptr %%r%" PRIu64 ", i64 -%" PRIu64, velo_ir_reg_id(ins->addi.dst), velo_ir_reg_id(ins->addi.lhs), ins->addi.rhs);
                } else {
                    fprintf(f, "\n\t%%r%" PRIu64 " = sub %s", velo_ir_reg_id(ins->subi.dst), llvm_type(ins->subi.dst->type));
                    fprintf(f, " %%r%" PRIu64, velo_ir_reg_id(ins->subi.lhs));
                    fprintf(f, ", %" PRIu64, ins->subi.rhs);
                }
                break;
            }
            case VELO_IR_INS_LOAD: {
                fprintf(f, "\n\t%%r%" PRIu64 " = load %s, ptr %%r%" PRIu64, velo_ir_reg_id(ins->load.dst), llvm_type(ins->load.dst->type), velo_ir_reg_id(ins->load.address));
                break;
            }
            case VELO_IR_INS_STORE: {
                fprintf(f, "\n\tstore %s %%r%" PRIu64 ", ptr %%r%" PRIu64, llvm_type(ins->store.value->type), velo_ir_reg_id(ins->store.value), velo_ir_reg_id(ins->store.address));
                break;
            }
            case VELO_IR_INS_CALL: {
                if(ins->call.ret->type != VELO_IR_TYPE_VOID) {
                    fprintf(f, "\n\t%%r%" PRIu64 " = call", velo_ir_reg_id(ins->call.ret));
                } else {
                    fprintf(f, "\n\tcall");
                }

                fprintf(f, " %s @%s(", llvm_type(ins->call.ret->type), ins->call.symbol);
                emit_arguments(f, ins->call.args, ins->call.argc);
                fprintf(f, ")");
                
                break;
            }
            case VELO_IR_INS_JUMP: {
                fprintf(f, "\n\tbr label %%l%" PRIu64, velo_ir_bb_id(ins->jump.block));
                break;
            }
            case VELO_IR_INS_BRANCH: {
                fprintf(f, "\n\t%%cnd%" PRIu64 " = icmp eq %s 0, %%r%" PRIu64, velo_ir_reg_id(ins->branch.condition), llvm_type(ins->branch.condition->type), velo_ir_reg_id(ins->branch.condition));
                fprintf(f, "\n\tbr i1 %%cnd%" PRIu64 ", label %%l%" PRIu64 ", label %%l%" PRIu64, velo_ir_reg_id(ins->branch.condition), velo_ir_bb_id(ins->branch.dst_if_true), velo_ir_bb_id(ins->branch.dst_if_false));
                break;
            }
            case VELO_IR_INS_ARG: {
                caller_arg_t *caller_args = accumulate_caller_args(bb->func, bb, ins->arg.arg_index);
                fprintf(f, "\n\t%%r%" PRIu64 " = phi %s ", velo_ir_reg_id(ins->arg.dst), llvm_type(ins->arg.dst->type));
                for(size_t i = 0; i < velo_btree_len(caller_args); i++) {
                    if(i) {
                        fprintf(f, ", ");
                    }
                    caller_arg_t *ca = &caller_args[i];
                    fprintf(f, "[ %%r%" PRIu64 ", %%l%" PRIu64 " ]", velo_ir_reg_id(ca->caller_value), velo_ir_bb_id(ca->caller_block));
                }
                velo_btree_free(caller_args);
                break;
            }
            case VELO_IR_INS_RETURN: {
                if(bb->func->return_type == VELO_IR_TYPE_VOID) {
                    fprintf(f, "\n\tret void");
                } else {
                    fprintf(f, "\n\tret %s %%r%" PRIu64, llvm_type(bb->func->return_type), velo_ir_reg_id(ins->ret.value));
                }
                break;
            }
            case VELO_IR_INS_RETURNI: {
                if(bb->func->return_type == VELO_IR_TYPE_VOID) {
                    fprintf(f, "\n\tret void");
                } else {
                    fprintf(f, "\n\tret %s %" PRIu64, llvm_type(bb->func->return_type), ins->reti.value);
                }
                break;
            }
            default:
                velo_log_err("unknown instruction type '%d'\n", ins->type);
                res = 0;
                goto done;
        }
    }
done:
    return res;
}

static int32_t emit_func(FILE *f, velo_ir_func_t *func) {

    int32_t res = 1;
    fprintf(f, "\n\ndefine %s @%s() {", llvm_type(func->return_type), func->name);

    for(size_t i = 0; i < velo_arr_len(func->blocks_indices); i++) {
        res = emit_bb(f, func->module->basic_blocks[func->blocks_indices[i]]);
        if(!res) {
            break;
        }
    }
    
    fprintf(f, "\n}");
    return res;
}

int32_t velo_target_emit_llvm_ir(FILE *f, velo_ir_module_t *ir_module, const velo_target_t *target) {
    int32_t res = 1;

    fprintf(f, "; LLVM IR Generated by velocc");
    fprintf(f, "\n; https://github.com/01rasmus/velocc");

    fprintf(f, "\n\ndeclare ptr @memset(ptr, i32, i64)");
    fprintf(f, "\ndeclare i32 @putchar(i32)");
    fprintf(f, "\ndeclare i32 @getchar()");
    
    for(size_t i = 0; i < velo_arr_len(ir_module->functions); i++) {
        res = emit_func(f, ir_module->functions[i]);
        if(!res) {
            break;
        }
    }
    fprintf(f, "\n");
    return res;
}
