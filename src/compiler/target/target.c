#include <inttypes.h>
#include <string.h>
#include "aarch64/targets.h"
#include "x86_64/targets.h"
#include "target.h"

//#define reserve \
//    if(!velo_reg_resolver_reserve(resolver, fn->instructions, (uint64_t)i, reservations, reserve_count)) { \
//        velo_log_err("failed to reserve physical registers (%zu)\n", __LINE__); \
//        goto err; \
//    }
//
//static int32_t emit_function(FILE *f, const velo_target_emitter_callbacks_t *cb, velo_ir_func_t *fn, const velo_target_t *target) {
//    velo_reg_resolver_t * resolver = velo_reg_resolver_new(target);
//    if(!resolver) {
//        velo_log_err("failed to allocate resolver for function '%s'\n", fn->name);
//        goto err;
//    }
//
//    cb->fn_header(f, target, fn);
//
//    velo_reg_reserve_t reservations[256];
//    for(size_t i = 0; i < fn->instruction_count; i++) {
//        velo_ir_ins_t *ins = &fn->instructions[i];
//
//        uint8_t reserve_count = 0;
//        switch(ins->instruction) {
//            case VELO_IR_INS_ADD: {
//
//                reservations[reserve_count++] = velo_reserve_virt(ins->reg);
//                reservations[reserve_count++] = velo_reserve_virt(ins->arithmetics.lhs);
//                if(ins->arithmetics.rhs.type == VELO_IR_OPERAND_REG) {
//                    reservations[reserve_count++] = velo_reserve_virt(ins->arithmetics.rhs.reg);
//                }
//                reserve;
//
//                velo_phys_reg_t dst = velo_reg_resolver_resolve_virt(resolver, ins->reg);
//                velo_phys_reg_t lhs = velo_reg_resolver_resolve_virt(resolver, ins->arithmetics.lhs);
//                if(ins->arithmetics.rhs.type == VELO_IR_OPERAND_IMM) {
//                    cb->add_imm(f, target, ins->type, dst, lhs, ins->arithmetics.rhs.imm);
//                } else {
//                    velo_phys_reg_t rhs = velo_reg_resolver_resolve_virt(resolver, ins->arithmetics.rhs.reg);
//                    cb->add_reg(f, target, ins->type, dst, lhs, rhs);
//                }
//                break;
//            }
//
//            case VELO_IR_INS_SUB: {
//
//                //reserve
//                reservations[reserve_count++] = velo_reserve_virt(ins->reg);
//                reservations[reserve_count++] = velo_reserve_virt(ins->arithmetics.lhs);
//                if(ins->arithmetics.rhs.type == VELO_IR_OPERAND_REG) {
//                    reservations[reserve_count++] = velo_reserve_virt(ins->arithmetics.rhs.reg);
//                }
//                reserve;
//
//                velo_phys_reg_t dst = velo_reg_resolver_resolve_virt(resolver, ins->reg);
//                velo_phys_reg_t lhs = velo_reg_resolver_resolve_virt(resolver, ins->arithmetics.lhs);
//
//                if(ins->arithmetics.rhs.type == VELO_IR_OPERAND_IMM) {
//                    cb->sub_imm(f, target, ins->type, dst, lhs, ins->arithmetics.rhs.imm);
//                } else {
//                    velo_phys_reg_t rhs = velo_reg_resolver_resolve_virt(resolver, ins->arithmetics.rhs.reg);
//                    cb->sub_reg(f, target, ins->type, dst, lhs, rhs);
//                }
//                break;
//            }
//
//            case VELO_IR_INS_LOAD: {
//                reservations[reserve_count++] = velo_reserve_virt(ins->reg);
//                reservations[reserve_count++] = velo_reserve_virt(ins->load.addr);
//                reserve;
//
//                velo_phys_reg_t dst = velo_reg_resolver_resolve_virt(resolver, ins->reg);
//                velo_phys_reg_t addr = velo_reg_resolver_resolve_virt(resolver, ins->load.addr);
//                cb->load(f, target, ins->type, dst, addr);
//                break;
//            }
//
//            case VELO_IR_INS_STORE: {
//                reservations[reserve_count++] = velo_reserve_virt(ins->store.src);
//                reservations[reserve_count++] = velo_reserve_virt(ins->store.addr);
//                reserve;
//
//                velo_phys_reg_t src = velo_reg_resolver_resolve_virt(resolver, ins->store.src);
//                velo_phys_reg_t addr = velo_reg_resolver_resolve_virt(resolver, ins->store.addr);
//                cb->store(f, target, ins->type, src, addr);
//                break;
//            }
//
//            case VELO_IR_INS_ALLOCA: {
//
//                reservations[reserve_count++] = velo_reserve_virt(ins->reg);
//                if(ins->alloca.size.type == VELO_IR_OPERAND_REG) {
//                    reservations[reserve_count++] = velo_reserve_virt(ins->alloca.size.reg);
//                }
//                reserve;
//
//                velo_phys_reg_t dst = velo_reg_resolver_resolve_virt(resolver, ins->reg);
//                if(ins->alloca.size.type == VELO_IR_OPERAND_REG) {
//                    velo_phys_reg_t size = velo_reg_resolver_resolve_virt(resolver, ins->alloca.size.reg);
//                    cb->alloca_reg(f, target, ins->type, dst, size);
//                } else {
//                    cb->alloca_imm(f, target, dst, ins->alloca.size.imm);
//                }
//                break;
//            }
//
//            case VELO_IR_INS_LABEL: {
//                cb->label(f, fn->name, ins->label.label);
//                break;
//            }
//
//            case VELO_IR_INS_JUMP: {
//
//                //find label and emit movs for the args
//                velo_ir_ins_t *label = NULL;
//                for(size_t l = 0; l < fn->instruction_count; l++) {
//                    if(fn->instructions[l].instruction == VELO_IR_INS_LABEL && fn->instructions[l].label.label == ins->jump.dst) {
//                        label = &fn->instructions[l];
//                        break;
//                    }
//                }
//
//                if(ins->type != VELO_IR_INS_JUMP_ALWAYS && ins->jump.condition.type == VELO_IR_OPERAND_REG) {
//                    reservations[reserve_count++] = velo_reserve_virt(ins->jump.condition.reg);
//                }
//                for(size_t a = 0; a < ins->jump.arg_count; a++) {
//                    reservations[reserve_count++] = velo_reserve_virt(ins->jump.args[a]);
//                    reservations[reserve_count++] = velo_reserve_virt(label->reg + a);
//                }
//                reserve;
//
//                for(size_t a = 0; a < ins->jump.arg_count; a++) {
//                    velo_ir_reg_t reg = velo_reg_resolver_resolve_virt(resolver, ins->jump.args[a]);
//                    velo_ir_reg_t dst = velo_reg_resolver_resolve_virt(resolver, label->reg + a);
//                    cb->mov_reg(f, target, label->label.args[a], dst, reg);
//                }
//
//                if(ins->jump.type == VELO_IR_INS_JUMP_ALWAYS) {
//                    cb->jump(f, fn->name, ins->jump.dst);
//                } else {
//                    if(ins->jump.condition.type == VELO_IR_OPERAND_REG) {
//                        velo_phys_reg_t cnd = velo_reg_resolver_resolve_virt(resolver, ins->jump.condition.reg);
//                        cb->jump_if_reg(f, target, fn->name, ins->jump.dst, ins->jump.type, ins->type, cnd);
//                    } else {
//                        cb->jump_if_imm(f, fn->name, ins->jump.dst, ins->jump.type, ins->jump.condition.imm);
//                    }
//                }
//                break;
//            }
//
//            case VELO_IR_INS_CALL: {
//
//                if(ins->type != VELO_IR_TYPE_VOID) {
//                    reservations[reserve_count++] = velo_reserve_virt(ins->reg);
//                    reservations[reserve_count++] = velo_reserve_phys(target->register_int_ret);
//                }
//                for(size_t j = 0; j < ins->call.arg_count; j++) {
//                    reservations[reserve_count++] = velo_reserve_phys(j);
//                    if(ins->call.args[j].value.type == VELO_IR_OPERAND_REG) {
//                        reservations[reserve_count++] = velo_reserve_virt(ins->call.args[j].value.reg);
//                    }
//                }
//                reserve;
//
//                for(size_t j = 0; j < ins->call.arg_count; j++) {
//                    velo_phys_reg_t arg_dst = velo_reg_resolver_resolve_phys(resolver, j);
//                    if(ins->call.args[j].value.type == VELO_IR_OPERAND_REG) {
//                        velo_phys_reg_t arg_src = velo_reg_resolver_resolve_virt(resolver, ins->call.args[j].value.reg);
//                        cb->mov_reg(f, target, ins->call.args[j].type, arg_dst, arg_src);
//                    } else {
//                        cb->mov_imm(f, target, ins->call.args[j].type, arg_dst, ins->call.args[j].value.imm);
//                    }
//                }
//
//                //store registers
//                for(int64_t ns = 0; ns < (int64_t)target->register_count; ns++) {
//                    if(resolver->phys_to_virt[ns] != VELO_REG_NULL && target->registers[ns].needs_store) {
//                        cb->push_reg(f, target, VELO_IR_TYPE_PTR, ns);
//                    }
//                }
//
//                cb->call(f, target, ins->call.symbol);
//
//                //restore registers
//                for(int64_t ns = (int64_t)target->register_count - 1; ns >= 0; ns--) {
//                    if(resolver->phys_to_virt[ns] != VELO_REG_NULL && target->registers[ns].needs_store) {
//                        cb->pop_reg(f, target, VELO_IR_TYPE_PTR, ns);
//                    }
//                }
//
//                if(ins->type != VELO_IR_TYPE_VOID) {
//                    velo_phys_reg_t d = velo_reg_resolver_resolve_virt(resolver, ins->reg);
//                    velo_phys_reg_t r = velo_reg_resolver_resolve_phys(resolver, target->register_int_ret);
//                    cb->mov_reg(f, target, ins->type, d, r);
//                }
//
//                break;
//            }
//
//            case VELO_IR_INS_RET: {
//                cb->ret(f, target);
//                break;
//            }
//        }
//    }
//
//    velo_reg_resolver_free(resolver);
//    return 1;
//err:
//    velo_reg_resolver_free(resolver);
//    return 0;
//}
//
//int32_t velo_target_emit_assembly(FILE *f, velo_ir_t *ir, const velo_target_t *target) {
//
//    const velo_target_emitter_callbacks_t *cb = target->assembly_emit_callbacks;
//    if(!cb) {
//        velo_log_err("the target had no emission callbacks\n");
//        goto err;
//    }
//
//    //header
//    cb->file_header(f, target, ir);
//
//    //print each function
//    for(size_t i = 0; i < ir->function_count; i++) {
//        if(!emit_function(f, cb, ir->functions[i], target)) {
//            goto err;
//        }
//    }
//
//    //footer
//    cb->file_footer(f, target, ir);
//    return 1;
//err:
//    velo_log_err("was not able to emit assembly to the target '%s'\n", target->triple_identifier);
//    return 0;
//}

//const char *velo_phys_reg_str(const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t reg) {
//    const velo_register_t *reg_def = &target->registers[reg];
//    if(!reg_def) {
//        return NULL;
//    }
//
//    switch(type) {
//        case VELO_IR_TYPE_U8:
//        case VELO_IR_TYPE_I8:
//            return reg_def->int8;
//        case VELO_IR_TYPE_U16:
//        case VELO_IR_TYPE_I16:
//            return reg_def->int16;
//        case VELO_IR_TYPE_U32:
//        case VELO_IR_TYPE_I32:
//            return reg_def->int32;
//        case VELO_IR_TYPE_U64:
//        case VELO_IR_TYPE_I64:
//        case VELO_IR_TYPE_PTR:
//            return reg_def->int64;
//        case VELO_IR_TYPE_F32:
//            return reg_def->f32;
//        case VELO_IR_TYPE_F64:
//            return reg_def->f64;
//        case VELO_IR_TYPE_VOID:
//        default:
//            return NULL;
//    }
//}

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

const velo_target_t *velo_triplets[VELO_TRIPLE_COUNT] = {
    &velo_x86_64_linux_gnu,
    &velo_aarch64_linux_gnu,
    &velo_aarch64_apple_darwin,
};
