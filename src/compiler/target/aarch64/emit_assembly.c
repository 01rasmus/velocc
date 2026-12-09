#include <inttypes.h>
#include "compiler/target/resolver.h"
#include "compiler/ir/ins.h"
#include "compiler/ir/ir.h"
#include "emit_assembly.h"
#include "common/log.h"

#define reserve \
    if(!velo_reg_resolver_reserve(resolver, f, reservations, reserve_count)) { \
        velo_log_err("failed to reserve physical registers\n"); \
        goto err; \
    }

static inline const char *srdldr_suffix(velo_ir_type_t type) {
    switch(type) {
        case VELO_IR_TYPE_U8:
        case VELO_IR_TYPE_I8:
            return "b";
        case VELO_IR_TYPE_U16:
        case VELO_IR_TYPE_I16:
            return "h";
        case VELO_IR_TYPE_U32:
        case VELO_IR_TYPE_U64:
        case VELO_IR_TYPE_I32:
        case VELO_IR_TYPE_I64:
        case VELO_IR_TYPE_F32:
        case VELO_IR_TYPE_F64:
        case VELO_IR_TYPE_PTR:
        case VELO_IR_TYPE_VOID:
            return "";
    }
}

static int32_t emit_function(FILE *f, velo_ir_func_t *fn, const velo_target_t *target) {
    velo_reg_resolver_t * resolver = velo_reg_resolver_new(target);
    if(!resolver) {
        velo_log_err("failed to allocate resolver for function '%s'\n", fn->name);
        goto err;
    }

    const char *stack_ptr = target->registers[target->register_stack_ptr].int64;
    const char *frame_ptr = target->registers[target->register_frame_ptr].int64;
    const char *link_reg = target->registers[target->register_link_ptr].int64;

    fprintf(f, "\n\n%s:", fn->name);
    fprintf(f, "\n\tstp %s, %s, [%s, #-16]!", frame_ptr, link_reg, stack_ptr);
    fprintf(f, "\n\tmov %s, %s", frame_ptr, stack_ptr);

    velo_reg_reserve_t reservations[256];
    for(size_t i = 0; i < fn->instruction_count; i++) {
        velo_ir_ins_t *ins = &fn->instructions[i];

        uint8_t reserve_count = 0;
        switch(ins->instruction) {
            case VELO_IR_INS_ADD: {

                //reserve
                reservations[reserve_count++] = velo_reserve_virt(ins->arithmetics.dst);
                reservations[reserve_count++] = velo_reserve_virt(ins->arithmetics.lhs);
                if(ins->arithmetics.rhs.type == VELO_IR_OPERAND_REG) {
                    reservations[reserve_count++] = velo_reserve_virt(ins->arithmetics.rhs.reg);
                }
                reserve;

                const char *dst = velo_reg_resolver_resolve_virt(resolver, ins->type, ins->arithmetics.dst);
                const char *lhs = velo_reg_resolver_resolve_virt(resolver, ins->type, ins->arithmetics.lhs);

                if(ins->arithmetics.rhs.type == VELO_IR_OPERAND_IMM) {
                    fprintf(f, "\n\tadd %s, %s, #%" PRIu64, dst, lhs, ins->arithmetics.rhs.imm);
                } else {
                    const char *rhs = velo_reg_resolver_resolve_virt(resolver, ins->type, ins->arithmetics.rhs.reg);
                    fprintf(f, "\n\tadd %s, %s, %s", dst, lhs, rhs);
                }
                break;
            }

            case VELO_IR_INS_SUB: {

                //reserve
                reservations[reserve_count++] = velo_reserve_virt(ins->arithmetics.dst);
                reservations[reserve_count++] = velo_reserve_virt(ins->arithmetics.lhs);
                if(ins->arithmetics.rhs.type == VELO_IR_OPERAND_REG) {
                    reservations[reserve_count++] = velo_reserve_virt(ins->arithmetics.rhs.reg);
                }
                reserve;

                const char *dst = velo_reg_resolver_resolve_virt(resolver, ins->type, ins->arithmetics.dst);
                const char *lhs = velo_reg_resolver_resolve_virt(resolver, ins->type, ins->arithmetics.lhs);

                if(ins->arithmetics.rhs.type == VELO_IR_OPERAND_IMM) {
                    fprintf(f, "\n\tsub %s, %s, #%" PRIu64, dst, lhs, ins->arithmetics.rhs.imm);
                } else {
                    const char *rhs = velo_reg_resolver_resolve_virt(resolver, ins->type, ins->arithmetics.rhs.reg);
                    fprintf(f, "\n\tsub %s, %s, %s", dst, lhs, rhs);
                }
                break;
            }

            case VELO_IR_INS_LOAD: {
                reservations[reserve_count++] = velo_reserve_virt(ins->load.dst);
                reservations[reserve_count++] = velo_reserve_virt(ins->load.addr);
                reserve;

                const char *dst = velo_reg_resolver_resolve_virt(resolver, ins->type, ins->load.dst);
                const char *addr = velo_reg_resolver_resolve_virt(resolver, VELO_IR_TYPE_PTR, ins->load.addr);
                fprintf(f, "\n\tldr%s %s, [%s]", srdldr_suffix(ins->type), dst, addr);
                break;
            }

            case VELO_IR_INS_STORE: {
                reservations[reserve_count++] = velo_reserve_virt(ins->store.src);
                reservations[reserve_count++] = velo_reserve_virt(ins->store.addr);
                reserve;

                const char *src = velo_reg_resolver_resolve_virt(resolver, ins->type, ins->store.src);
                const char *addr = velo_reg_resolver_resolve_virt(resolver, VELO_IR_TYPE_PTR, ins->store.addr);
                fprintf(f, "\n\tstr%s %s, [%s]", srdldr_suffix(ins->type), src, addr);
                break;
            }

            case VELO_IR_INS_ALLOCA: {

                reservations[reserve_count++] = velo_reserve_virt(ins->alloca.dst);
                if(ins->alloca.size.type == VELO_IR_OPERAND_REG) {
                    reservations[reserve_count++] = velo_reserve_virt(ins->alloca.size.reg);
                } else {
                    reservations[reserve_count++] = velo_reserve_phys(target->register_int_args_lower);
                }
                reserve;

                const char *dst = velo_reg_resolver_resolve_virt(resolver, VELO_IR_TYPE_PTR, ins->alloca.dst);
                if(ins->alloca.size.type == VELO_IR_OPERAND_REG) {
                    const char *size = velo_reg_resolver_resolve_virt(resolver, VELO_IR_TYPE_PTR, ins->alloca.size.reg);
                    fprintf(f, "\n\tsub %s, %s, %s", stack_ptr, stack_ptr, size);
                } else {
                    const char *tmp = velo_reg_resolver_resolve_phys(resolver, VELO_IR_TYPE_U64, target->register_int_args_lower);
                    fprintf(f, "\n\tmov %s, #%" PRIu64, tmp, ins->alloca.size.imm);
                    fprintf(f, "\n\tsub %s, %s, %s", stack_ptr, stack_ptr, tmp);
                }
                fprintf(f, "\n\tmov %s, %s", dst, stack_ptr);

                break;
            }

            case VELO_IR_INS_LABEL: {
                fprintf(f, "\nlabel_%s_%" PRIu64 ":", fn->name, ins->label);
                break;
            }

            case VELO_IR_INS_JUMP: {

                if(ins->type != VELO_IR_INS_JUMP_ALWAYS && ins->jump.condition.type == VELO_IR_OPERAND_REG) {
                    reservations[reserve_count++] = velo_reserve_virt(ins->jump.condition.reg);
                }

                if(ins->jump.type == VELO_IR_INS_JUMP_ALWAYS) {
                    fprintf(f, "\n\tb label_%s_%" PRIu64, fn->name, ins->jump.dst);
                } else {
                    if(ins->jump.condition.type == VELO_IR_OPERAND_REG) {
                        const char *cnd = velo_reg_resolver_resolve_virt(resolver, ins->type, ins->jump.condition.reg);
                        fprintf(f, "\n\tcbz %s, label_%s_%" PRIu64, cnd, fn->name, ins->jump.dst);
                    } else {
                        fprintf(f, "\n\tcbz #%" PRIu64 ", label_%s_%" PRIu64, ins->jump.condition.imm, fn->name, ins->jump.dst);
                    }
                }
                break;
            }

            case VELO_IR_INS_CALL: {

                if(ins->type != VELO_IR_TYPE_VOID) {
                    reservations[reserve_count++] = velo_reserve_virt(ins->call.dst);
                    reservations[reserve_count++] = velo_reserve_phys(target->register_int_ret);
                }
                for(size_t j = 0; j < ins->call.arg_count; j++) {
                    reservations[reserve_count++] = velo_reserve_phys(j);
                    if(ins->call.args[j].value.type == VELO_IR_OPERAND_REG) {
                        reservations[reserve_count++] = velo_reserve_virt(ins->call.args[j].value.reg);
                    }
                }
                reserve;

                for(size_t j = 0; j < ins->call.arg_count; j++) {
                    const char *arg_dst = velo_reg_resolver_resolve_phys(resolver, ins->call.args[j].type, j);
                    if(ins->call.args[j].value.type == VELO_IR_OPERAND_REG) {
                        const char *arg_src = velo_reg_resolver_resolve_virt(resolver, ins->call.args[j].type, ins->call.args[j].value.reg);
                        fprintf(f, "\n\tmov %s, %s", arg_dst, arg_src);
                    } else {
                        fprintf(f, "\n\tmov %s, #%"PRIu64, arg_dst, ins->call.args[j].value.imm);
                    }
                }

                //store registers
                for(size_t ns = 0; ns < target->register_count; ns++) {
                    if(resolver->phys_to_virt[ns] != VELO_REG_NULL && target->registers[ns].needs_store) {
                        fprintf(f, "\n\tstr %s, [%s, #-16]!", target->registers[ns].int64, stack_ptr);
                    }
                }

                fprintf(f, "\n\tbl %s", ins->call.symbol);

                //restore registers
                for(int64_t ns = (int64_t)target->register_count - 1; ns >= 0; ns--) {
                    if(resolver->phys_to_virt[ns] != VELO_REG_NULL && target->registers[ns].needs_store) {
                        fprintf(f, "\n\tldr %s, [%s], #16", target->registers[ns].int64, stack_ptr);
                    }
                }

                if(ins->type != VELO_IR_TYPE_VOID) {
                    const char *dst = velo_reg_resolver_resolve_virt(resolver, ins->type, ins->call.dst);
                    const char *ret = velo_reg_resolver_resolve_phys(resolver, ins->type, target->register_int_ret);
                    fprintf(f, "\n\tmov %s, %s", dst, ret);
                }

                break;
            }

            case VELO_IR_INS_RET: {
                fprintf(f, "\n\tmov %s, %s", stack_ptr, frame_ptr);
                fprintf(f, "\n\tldp %s, %s, [%s], #16", frame_ptr, link_reg, stack_ptr);
                fprintf(f, "\n\tret");
                break;
            }
        }
    }

    velo_reg_resolver_free(resolver);
    return 1;
err:
    velo_reg_resolver_free(resolver);
    return 0;
}

int32_t velo_target_aarch64_emit_assembly(FILE *f, velo_ir_t *ir, const velo_target_t *target) {

    //header
    fprintf(stdout, ".text\n");

    //print globals for functions
    for(size_t i = 0; i < ir->function_count; i++) {
        fprintf(stdout, "\n.global %s", ir->functions[i]->name);
    }

    //print each function
    for(size_t i = 0; i < ir->function_count; i++) {
        if(!emit_function(f, ir->functions[i], target)) {
            goto err;
        }
    }
    
    //footer
    fprintf(stdout, "\n");
    return 1;
err:
    velo_log_err("was not able to emit assembly to the target '%s'\n", target->triple_identifier);
    return 0;
}