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

static int32_t emit_function(FILE *f, velo_ir_func_t *fn, const velo_target_t *target) {
    velo_reg_resolver_t * resolver = velo_reg_resolver_new(target);
    if(!resolver) {
        velo_log_err("failed to allocate resolver for function '%s'\n", fn->name);
        goto err;
    }

    const char *stack_ptr = target->registers[target->register_stack_ptr].int64;
    const char *frame_ptr = target->registers[target->register_frame_ptr].int64;

    fprintf(f, "\n\n%s:", fn->name);
    fprintf(f, "\n\tpush %s", frame_ptr);
    fprintf(f, "\n\tmov %s, %s", frame_ptr, stack_ptr);

    velo_reg_reserve_t reservations[256];
    for(size_t i = 0; i < fn->instruction_count; i++) {
        velo_ir_ins_t *ins = &fn->instructions[i];

        uint8_t reserve_count = 0;
        switch(ins->instruction) {
            case VELO_IR_INS_ADD: {
                
                break;
            }
            case VELO_IR_INS_SUB: {

                break;
            }
            case VELO_IR_INS_LOAD: {

                break;
            }
            case VELO_IR_INS_STORE: {

                break;
            }
            case VELO_IR_INS_ALLOCA: {
                reservations[reserve_count++] = velo_reserve_virt(ins->alloca.dst);
                reserve;

                const char *dst = velo_reg_resolver_resolve_virt(resolver, VELO_IR_TYPE_PTR, ins->alloca.dst);
                fprintf(f, "\n\tsub %s, %"PRIu64, stack_ptr, ins->alloca.size.imm);
                fprintf(f, "\n\tlea %s, [%s - %" PRIu64 "]", dst, frame_ptr, ins->alloca.size.imm);
                break;
            }
            case VELO_IR_INS_LABEL: {
                fprintf(f, "\nlabel_%s_%" PRIu64 ":", fn->name, ins->label);
                break;
            }
            case VELO_IR_INS_JUMP: {

                break;
            }
            case VELO_IR_INS_CALL: {
                
                //reserve
                reservations[reserve_count++] = velo_reserve_virt(ins->call.dst);
                reservations[reserve_count++] = velo_reserve_phys(target->register_int_ret);
                for(size_t j = 0; j < ins->call.arg_count; j++) {
                    reservations[reserve_count++] = velo_reserve_phys(j);
                    if(ins->call.args[j].value.type == VELO_IR_OPERAND_REG) {
                        reservations[reserve_count++] = velo_reserve_virt(ins->call.args[j].value.reg);
                    }
                }
                reserve;

                //resolve
                const char *dst = velo_reg_resolver_resolve_virt(resolver, ins->type, ins->arithmetics.dst);
                const char *ret = velo_reg_resolver_resolve_phys(resolver, VELO_IR_TYPE_PTR, target->register_int_ret);
                for(size_t j = 0; j < ins->call.arg_count; j++) {
                    const char *arg_dst = velo_reg_resolver_resolve_phys(resolver, ins->call.args[j].type, j);
                    if(ins->call.args[j].value.type == VELO_IR_OPERAND_REG) {
                        const char *arg_src = velo_reg_resolver_resolve_virt(resolver, VELO_IR_TYPE_PTR, ins->call.args[j].value.reg);
                        fprintf(f, "\n\tmov %s, %s", arg_dst, arg_src);
                    } else {
                        fprintf(f, "\n\tmov %s, %"PRIu64, arg_dst, ins->call.args[j].value.imm);
                    }
                }

                fprintf(f, "\n\tcall %s", ins->call.symbol);
                fprintf(f, "\n\tmov %s, %s", dst, ret);
                break;
            }
            case VELO_IR_INS_RET: {
                fprintf(f, "\n\tmov %s, %s", stack_ptr, frame_ptr);
                fprintf(f, "\n\tpop %s", frame_ptr);
                fprintf(f, "\n\tmov eax, 0");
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

int32_t velo_target_x86_64_emit_assembly(FILE *f, velo_ir_t *ir, const velo_target_t *target) {

    //header
    fprintf(stdout, ".intel_syntax noprefix");
    fprintf(stdout, "\n.section .text");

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
    fprintf(stdout, "\n.section .bss");
    fprintf(stdout, "\n\n.section .note.GNU-stack,\"\",@progbits\n"); //make sure it has a newline at the end

    return 1;
err:
    velo_log_err("was not able to emit assembly to the target '%s'\n", target->triple_identifier);
    return 0;
}