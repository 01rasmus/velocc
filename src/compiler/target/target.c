#include <inttypes.h>
#include <string.h>
#include "common/diagnostics/log.h"
#include "compiler/ir/module.h"
#include "compiler/ir/func.h"
#include "compiler/ir/ins.h"
#include "compiler/ir/bb.h"
#include "aarch64/targets.h"
#include "compiler/ir/reg.h"
#include "x86_64/targets.h"
#include "target.h"

static int32_t emit_function(FILE *f, const velo_target_emitter_callbacks_t *cb, velo_ir_func_t *fn, const velo_target_t *target) {

    cb->fn_header(f, target, fn);

    //push callee saved registers
    uint64_t callee_count = 0;
    const char *callee_registers[256];
    for(size_t i = 0; i < target->register_count; i++) {
        if(target->registers[i].saver == VELO_REG_SAVER_CALLEE) {
            callee_registers[callee_count++] = target->registers[i].int64;
        }
    }
    uint64_t callee_saved_size = cb->push_regs(f, target, callee_registers, callee_count);

    for(velo_ir_bb_t *bb = fn->bb_first; bb; bb = bb->next) {

        cb->label(f, fn->name, bb->index);
        for(velo_ir_ins_t *ins = bb->ins_first; ins; ins = ins->next) {
            switch(ins->type) {
                case VELO_IR_INS_ALLOCI: {
                    cb->alloci(f, target, ins->alloci.ptr, ins->alloci.size);
                    break;
                }
                case VELO_IR_INS_ARG: {
                    cb->block_arg(f, target, ins->arg.dst, ins->arg.arg_index);
                    break;
                }
                case VELO_IR_INS_MOV: {
                    if(velo_ir_reg_cmpr(target, ins->mov.dst, ins->mov.val) != 0) {
                        cb->mov(f, target, ins->mov.dst, ins->mov.val);
                    }
                    break;
                }
                case VELO_IR_INS_MOVI: {
                    cb->movi(f, target, ins->movi.dst, ins->movi.val);
                    break;
                }
                case VELO_IR_INS_ADD: {
                    cb->add(f, target, ins->add.dst, ins->add.lhs, ins->add.rhs);
                    break;
                }
                case VELO_IR_INS_ADDI: {
                    cb->addi(f, target, ins->addi.dst, ins->addi.lhs, ins->addi.rhs);
                    break;
                }
                case VELO_IR_INS_SUB: {
                    cb->sub(f, target, ins->sub.dst, ins->sub.lhs, ins->sub.rhs);
                    break;
                }
                case VELO_IR_INS_SUBI: {
                    cb->subi(f, target, ins->subi.dst, ins->subi.lhs, ins->subi.rhs);
                    break;
                }
                case VELO_IR_INS_LOAD: {
                    cb->load(f, target, ins->load.dst, ins->load.address);
                    break;
                }
                case VELO_IR_INS_STORE: {
                    cb->store(f, target, ins->store.value, ins->store.address);
                    break;
                }
                case VELO_IR_INS_CALL: {

                    uint64_t regc = 0;
                    const char *regs[256];
                    
                    //push caller saved registers on the stack
                    for(size_t i = 0; i < target->register_count; i++) {
                        if(target->registers[i].saver == VELO_REG_SAVER_CALLER) {
                            regs[regc++] = target->registers[i].int64;
                        }
                    }
                    uint64_t saved_size = cb->push_regs(f, target, regs, regc);

                    //make the call
                    cb->call(f, target, ins->call.symbol, ins->call.args, ins->call.argc);

                    //pop them back
                    regc = 0;
                    for(int64_t i = (int64_t)target->register_count - 1; i >= 0; i--) {
                        if(target->registers[i].saver == VELO_REG_SAVER_CALLER) {
                            regs[regc++] = target->registers[i].int64;
                        }
                    }
                    cb->pop_regs(f, target, regs, regc);
                    break;
                }
                case VELO_IR_INS_JUMP: {
                    cb->jump(f, target, fn->name, ins->jump.block, ins->jump.args, ins->jump.argc);
                    break;
                }
                case VELO_IR_INS_BRANCH: {
                    cb->branch(f, target, fn->name, ins->branch.dst_if_true, ins->branch.dst_if_false, ins->branch.cnd_type, ins->branch.condition, ins->branch.if_true_args, ins->branch.if_true_argc, ins->branch.if_false_args, ins->branch.if_false_argc);
                    break;
                }
                case VELO_IR_INS_RETURN: {

                    //put back stack
                    velo_ir_reg_t sp = { .type = VELO_IR_TYPE_PTR, .phys_reg = target->register_stack_ptr };
                    velo_ir_reg_t fp = { .type = VELO_IR_TYPE_PTR, .phys_reg = target->register_frame_ptr };
                    cb->subi(f, target, &sp, &fp, callee_saved_size);
                    
                    //accumulate and pop registers
                    uint64_t regc = 0;
                    const char *regs[256];
                    for(int64_t i = (int64_t)target->register_count - 1; i >= 0; i--) {
                        if(target->registers[i].saver == VELO_REG_SAVER_CALLEE) {
                            regs[regc++] = target->registers[i].int64;
                        }
                    }
                    cb->pop_regs(f, target, regs, regc);

                    //return
                    cb->ret(f, target, ins->ret.value);
                    break;
                }
                case VELO_IR_INS_RETURNI: {
                    
                    //put back stack
                    velo_ir_reg_t sp = { .type = VELO_IR_TYPE_PTR, .phys_reg = target->register_stack_ptr };
                    velo_ir_reg_t fp = { .type = VELO_IR_TYPE_PTR, .phys_reg = target->register_frame_ptr };
                    cb->subi(f, target, &sp, &fp, callee_saved_size);

                    //accumulate and pop registers
                    uint64_t regc = 0;
                    const char *regs[256];
                    for(int64_t i = (int64_t)target->register_count - 1; i >= 0; i--) {
                        if(target->registers[i].saver == VELO_REG_SAVER_CALLEE) {
                            regs[regc++] = target->registers[i].int64;
                        }
                    }
                    cb->pop_regs(f, target, regs, regc);

                    //return
                    cb->reti(f, target, fn, ins->reti.value);
                    break;
                }
                default: {
                    velo_log_err(VELO_DIAG_CODE_UNKNOWN_IR_INSTRUCTION, "unknown IR instruction '%d'", ins->type);
                    goto err;
                }
            }
        }
    }

    return 1;
err:
    return 0;
}

int32_t velo_target_emit_assembly(FILE *f, velo_ir_module_t *module, const velo_target_t *target) {

    const velo_target_emitter_callbacks_t *cb = target->assembly_emit_callbacks;
    if(!cb) {
        velo_log_err(VELO_DIAG_CODE_MALFORMED_TARGET_TRIPLE, "the target had no emission callbacks");
        goto err;
    }

    //header
    cb->file_header(f, target, module);

    //print each function
    for(velo_ir_func_t *func = module->fn_first; func; func = func->next) {
        if(!emit_function(f, cb, func, target)) {
            goto err;
        }
    }

    //footer
    cb->file_footer(f, target, module);
    return 1;
err:
    velo_log_err(VELO_DIAG_CODE_ASSEMBLY_EMISSION_FAILED, "was not able to emit assembly to the target '%s'", target->triple_identifier);
    return 0;
}

const char *velo_ir_reg_str(const velo_target_t *target, const velo_ir_reg_t *reg) {
    return velo_phys_reg_str(target, reg->type, reg->phys_reg);
}

const char *velo_phys_reg_str(const velo_target_t *target, velo_ir_type_t type, uint64_t index) {
    const velo_register_t *reg_def = &target->registers[index];
    if(!reg_def) {
        return NULL;
    }

    switch(type) {
        case VELO_IR_TYPE_U8:
        case VELO_IR_TYPE_I8:
            return reg_def->int8;
        case VELO_IR_TYPE_U16:
        case VELO_IR_TYPE_I16:
            return reg_def->int16;
        case VELO_IR_TYPE_U32:
        case VELO_IR_TYPE_I32:
            return reg_def->int32;
        case VELO_IR_TYPE_U64:
        case VELO_IR_TYPE_I64:
        case VELO_IR_TYPE_PTR:
            return reg_def->int64;
        case VELO_IR_TYPE_F32:
            return reg_def->f32;
        case VELO_IR_TYPE_F64:
            return reg_def->f64;
        case VELO_IR_TYPE_VOID:
        default:
            return NULL;
    }
}

int velo_ir_reg_cmpr(const velo_target_t *target, const velo_ir_reg_t *a, const velo_ir_reg_t *b) {
    const char *phys_a = velo_ir_reg_str(target, a);
    const char *phys_b = velo_ir_reg_str(target, b);
    return strcmp(phys_a, phys_b);
}

const velo_target_t *velo_target_find(const char *triple_identifier) {
    for(size_t i = 0; i < VELO_TRIPLE_COUNT; i++) {
        if(strcmp(triple_identifier, velo_triplets[i]->triple_identifier) == 0) {
            return velo_triplets[i];
        }
    }

    //did not find a triple
    return NULL;
}

const velo_target_t *velo_target_host() {
    return velo_target_find(VELO_HOST_TRIPLE);
}

int32_t velo_target_print_target_triples() {
    if(fprintf(stdout, "available target triples:") < 0) {
        return -1;
    }

    for(size_t i = 0; i < VELO_TRIPLE_COUNT; i++) {
        if(fprintf(stdout, "\n\t%s", velo_triplets[i]->triple_identifier) < 0) {
            return -1;
        }
    }
    
    return fprintf(stdout, "\n");
}

int32_t velo_target_print_host_target_triple() {
    const velo_target_t *host = velo_target_host();
    if(!host) {
        return -1;
    }
    return fprintf(stdout, "%s", host->triple_identifier);
}

const velo_target_t *velo_triplets[VELO_TRIPLE_COUNT] = {
    &velo_x86_64_linux_gnu,
    &velo_aarch64_linux_gnu,
    &velo_aarch64_apple_darwin,
};
