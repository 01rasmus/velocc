#include "common/arena.h"
#include "module.h"
#include "func.h"
#include "ins.h"
#include "bb.h"

velo_ir_ins_t *velo_ir_ins_new(const velo_ir_bb_t *bb) {
    return velo_aa_calloc(bb->func->module->allocator, 1, sizeof(velo_ir_ins_t));
}

velo_ir_reg_t **velo_ir_ins_copy_args(velo_arena_allocator_t *allocator, velo_ir_reg_t **args, size_t count) {
    velo_ir_reg_t **args_cpy = velo_aa_alloc(allocator, count * sizeof(*args));
    if(!args_cpy) {
        return NULL;
    }
    for(size_t i = 0; i < count; i++) {
        args_cpy[i] = args[i];
    }
    return args_cpy;
err:
    return NULL;
}

void velo_ir_ins_enumerate_registers(velo_ir_ins_t *ins, velo_ir_ins_on_reg_callback_t on_regs, void *user) {
    switch(ins->type) {
        case VELO_IR_INS_ALLOCI: {
            on_regs(ins, ins->alloci.ptr, NULL, 0, user);
            break;
        }
        case VELO_IR_INS_ARG: {
            on_regs(ins, ins->arg.dst, NULL, 0, user);
            break;
        }
        case VELO_IR_INS_MOV: {
            on_regs(ins, ins->mov.dst, &ins->mov.val, 1, user);
            break;
        }
        case VELO_IR_INS_MOVI: {
            on_regs(ins, ins->movi.dst, NULL, 0, user);
            break;
        }
        case VELO_IR_INS_ADD: {
            velo_ir_reg_t *regs[2] = {
                ins->add.lhs,
                ins->add.rhs
            };
            on_regs(ins, ins->add.dst, regs, 2, user);
            break;
        }
        case VELO_IR_INS_ADDI: {
            on_regs(ins, ins->addi.dst, &ins->addi.lhs, 1, user);
            break;
        }
        case VELO_IR_INS_SUB: {
            velo_ir_reg_t *regs[2] = {
                ins->sub.lhs,
                ins->sub.rhs
            };
            on_regs(ins, ins->sub.dst, regs, 2, user);
            break;
        }
        case VELO_IR_INS_SUBI: {
            on_regs(ins, ins->subi.dst, &ins->subi.lhs, 1, user);
            break;
        }
        case VELO_IR_INS_LOAD: {
            on_regs(ins, ins->load.dst, &ins->load.address, 1, user);
            break;
        }
        case VELO_IR_INS_STORE: {
            velo_ir_reg_t *regs[2] = {
                ins->store.address,
                ins->store.value
            };
            on_regs(ins, NULL, regs, 2, user);
            break;
        }
        case VELO_IR_INS_CALL: {
            on_regs(ins, ins->call.ret, ins->call.args, ins->call.argc, user);
            break;
        }
        case VELO_IR_INS_JUMP: {
            on_regs(ins, NULL, ins->jump.args, ins->jump.argc, user);
            break;
        }
        case VELO_IR_INS_BRANCH: {
            on_regs(ins, NULL, ins->branch.if_true_args, ins->branch.if_true_argc, user);
            on_regs(ins, NULL, ins->branch.if_false_args, ins->branch.if_false_argc, user);
            break;
        }
        case VELO_IR_INS_RETURN: {
            on_regs(ins, NULL, &ins->ret.value, 1, user);
            break;
        }
        case VELO_IR_INS_RETURNI: {
            break;
        }
        default:
            break;
    }
}
