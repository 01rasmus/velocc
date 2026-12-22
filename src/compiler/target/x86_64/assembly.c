#include <inttypes.h>
#include <stdio.h>
#include "compiler/ir/ins.h"
#include "compiler/target/target.h"
#include "compiler/ir/module.h"
#include "compiler/ir/func.h"
#include "compiler/ir/bb.h"

static void _file_header(FILE *f, const velo_target_t *target, const velo_ir_module_t *module) {
    fprintf(stdout, ".intel_syntax noprefix");
    fprintf(stdout, "\n.section .text");

    for(velo_ir_func_t *func = module->fn_first; func; func = func->next) {
        fprintf(stdout, "\n.global %s%s", target->symbol_prefix, func->name);
    }
}

static void _file_footer(FILE *f, const velo_target_t *target, const velo_ir_module_t *module) {
    fprintf(stdout, "\n\n.section .bss");
    fprintf(stdout, "\n\n.section .note.GNU-stack,\"\",@progbits\n"); //make sure it has a newline at the end
}

static void _fn_header(FILE *f, const velo_target_t *target, const velo_ir_func_t *func) {
    const char *sp = target->registers[target->register_stack_ptr].int64;
    const char *fp = target->registers[target->register_frame_ptr].int64;
    
    fprintf(stdout, "\n");
    fprintf(stdout, "\n%s%s:", target->symbol_prefix, func->name);
    fprintf(stdout, "\n\tpush %s", fp);
    fprintf(stdout, "\n\tmov %s, %s", fp, sp);
}

static void _add_reg(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, const velo_ir_reg_t *src, const velo_ir_reg_t *rhs) {
    const char *d = velo_ir_reg_str(target, dst);
    const char *s = velo_ir_reg_str(target, src);
    const char *r = velo_ir_reg_str(target, rhs);

    if(velo_ir_reg_cmpr(target, dst, src) != 0) {
        fprintf(f, "\n\tmov %s, %s", d, s);
    }
    fprintf(f, "\n\tadd %s, %s", d, r);
}

static void _add_imm(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, const velo_ir_reg_t *src, uint64_t rhs) {
    const char *d = velo_ir_reg_str(target, dst);
    const char *s = velo_ir_reg_str(target, src);

    if(velo_ir_reg_cmpr(target, dst, src) != 0) {
        fprintf(f, "\n\tmov %s, %s", d, s);
    }
    fprintf(f, "\n\tadd %s, %" PRIu64, d, rhs);
}

static void _sub_reg(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, const velo_ir_reg_t *src, const velo_ir_reg_t *rhs) {
    const char *d = velo_ir_reg_str(target, dst);
    const char *s = velo_ir_reg_str(target, src);
    const char *r = velo_ir_reg_str(target, rhs);

    if(velo_ir_reg_cmpr(target, dst, src) != 0) {
        fprintf(f, "\n\tmov %s, %s", d, s);
    }
    fprintf(f, "\n\tsub %s, %s", d, r);
}

static void _sub_imm(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, const velo_ir_reg_t *src, uint64_t rhs) {
    const char *d = velo_ir_reg_str(target, dst);
    const char *s = velo_ir_reg_str(target, src);

    if(velo_ir_reg_cmpr(target, dst, src) != 0) {
        fprintf(f, "\n\tmov %s, %s", d, s);
    }
    fprintf(f, "\n\tsub %s, %" PRIu64, d, rhs);
}

static void _mov_reg(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, const velo_ir_reg_t *src) {
    const char *d = velo_ir_reg_str(target, dst);
    const char *s = velo_ir_reg_str(target, src);
    fprintf(f, "\n\tmov %s, %s", d, s);
}

static void _mov_imm(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, uint64_t value) {
    const char *d = velo_ir_reg_str(target, dst);
    fprintf(f, "\n\tmov %s, %" PRIu64, d, value);
}

static void _load(FILE *f, const velo_target_t *target, const velo_ir_reg_t *dst, const velo_ir_reg_t *src_addr) {
    const char *d = velo_ir_reg_str(target, dst);
    const char *s = velo_ir_reg_str(target, src_addr);
    fprintf(f, "\n\tmov %s, byte ptr [%s]", d, s);
}

static void _store(FILE *f, const velo_target_t *target, const velo_ir_reg_t *src, const velo_ir_reg_t *dst_addr) {
    const char *d = velo_ir_reg_str(target, dst_addr);
    const char *s = velo_ir_reg_str(target, src);
    fprintf(f, "\n\tmov byte ptr [%s], %s", d, s);
}

static uint64_t _push_regs(FILE *f, const velo_target_t *target, const char **regs, size_t regc) {
    uint64_t pushed = 0;
    for(size_t i = 0; i < regc; i++) {
        fprintf(f, "\n\tpush %s", regs[i]);
        pushed += 8;
    }
    return pushed;
}

static void _pop_regs(FILE *f, const velo_target_t *target, const char **regs, size_t regc) {
    for(size_t i = 0; i < regc; i++) {
        fprintf(f, "\n\tpop %s", regs[i]);
    }
}

static void _alloca_reg(FILE *f, const velo_target_t *target, const velo_ir_reg_t *ptr_dst, const velo_ir_reg_t *size) {
    const char *sp = target->registers[target->register_stack_ptr].int64;
    const char *s = velo_ir_reg_str(target, size);
    const char *d = velo_ir_reg_str(target, ptr_dst);
    fprintf(f, "\n\tsub %s, %s", sp, s);
    fprintf(f, "\n\tmov %s, %s", d, sp);
}

static void _alloca_imm(FILE *f, const velo_target_t *target, const velo_ir_reg_t *ptr_dst, uint64_t size) {
    const char *sp = target->registers[target->register_stack_ptr].int64;
    const char *d = velo_ir_reg_str(target, ptr_dst);
    fprintf(f, "\n\tsub %s, %" PRIu64, sp, size);
    fprintf(f, "\n\tmov %s, %s", d, sp);
}

static void _block_arg(FILE *f, const velo_target_t *target, const velo_ir_reg_t *reg, uint64_t arg_index) {
    fprintf(f, "\n\t# block argument #%" PRIu64 " (%s)", arg_index, velo_ir_reg_str(target, reg));
}

static void _label(FILE *f, const char *fn_name, uint64_t label) {
    fprintf(f, "\n.label_%s_%" PRIu64 ":", fn_name, label);
}

static void _jump(FILE *f, const velo_target_t *target, const char *fn_name, const velo_ir_bb_t *destination, velo_ir_reg_t **args, size_t argc) {

    for(velo_ir_ins_t *ins = destination->ins_first; ins; ins = ins->next) {
        if(ins->type == VELO_IR_INS_ARG && velo_ir_reg_cmpr(target, ins->arg.dst, args[ins->arg.arg_index]) != 0) {
            fprintf(f, "\n\tmov %s, %s", velo_ir_reg_str(target, ins->arg.dst), velo_ir_reg_str(target, args[ins->arg.arg_index]));
        }
    }
    
    fprintf(f, "\n\tjmp .label_%s_%" PRIu64, fn_name, destination->index);
}

static void _branch(FILE *f, const velo_target_t *target, const char *fn_name,const velo_ir_bb_t *dst_if_true, const velo_ir_bb_t *dst_if_false, velo_ir_condition_t jump_type, const velo_ir_reg_t *cnd, velo_ir_reg_t **args_if_true, size_t argc_if_true, velo_ir_reg_t **args_if_false, size_t argc_if_false) {
    const char *c = velo_ir_reg_str(target, cnd);
    fprintf(f, "\n\tcmp %s, 0", c);

    switch(jump_type) {
        case VELO_IR_CND_IS_ZERO: {
            fprintf(f, "\n\tje .label_tmp_%s_%" PRIu64, fn_name, dst_if_true->index);

            //handle false case
            _jump(f, target, fn_name, dst_if_false, args_if_false, argc_if_false);
            
            //handle true case
            fprintf(f, "\n.label_tmp_%s_%" PRIu64 ":", fn_name, dst_if_true->index);
            _jump(f, target, fn_name, dst_if_true, args_if_true, argc_if_true);
            break;
        }
        default: {
            _jump(f, target, fn_name, dst_if_true, args_if_true, argc_if_true);
            break;
        }
    }
}

static void _call(FILE *f, const velo_target_t *target, const char *symbol, velo_ir_reg_t **args, size_t argc) {
    for(size_t i = 0; i < argc; i++) {
        const char *reg = velo_phys_reg_str(target, args[i]->type, target->register_int_args_lower + i);
        fprintf(f, "\n\tmov %s, %s", reg, velo_ir_reg_str(target, args[i]));
    }
    fprintf(f, "\n\tcall %s%s", target->symbol_prefix, symbol);
}

static void _ret(FILE *f, const velo_target_t *target, const velo_ir_reg_t *value) {
    fprintf(f, "\n\tmov eax, %s", velo_ir_reg_str(target, value));
    fprintf(f, "\n\tleave");
    fprintf(f, "\n\tret");
}

const velo_target_emitter_callbacks_t velo_x86_64_assembly_emitter = {
    .file_header = _file_header,
    .file_footer = _file_footer,
    .fn_header = _fn_header,
    .add = _add_reg,
    .addi = _add_imm,
    .sub = _sub_reg,
    .subi = _sub_imm,
    .mov = _mov_reg,
    .movi = _mov_imm,
    .load = _load,
    .store = _store,
    .block_arg = _block_arg,
    .label = _label,
    .push_regs = _push_regs,
    .pop_regs = _pop_regs,
    .jump = _jump,
    .branch = _branch,
    .call = _call,
    .ret = _ret,
    .alloc = _alloca_reg,
    .alloci = _alloca_imm,
};
