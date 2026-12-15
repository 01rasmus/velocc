#include <inttypes.h>
#include <stdio.h>
#include "compiler/target/target.h"

//static void _file_header(FILE *f, const velo_target_t *target, const velo_ir_t *ir) {
//    fprintf(stdout, ".intel_syntax noprefix");
//    fprintf(stdout, "\n.section .text");
//
//    for(size_t i = 0; i < ir->function_count; i++) {
//        fprintf(stdout, "\n.global %s%s", target->symbol_prefix, ir->functions[i]->name);
//    }
//}
//
//static void _file_footer(FILE *f, const velo_target_t *target, const velo_ir_t *ir) {
//    fprintf(stdout, "\n\n.section .bss");
//    fprintf(stdout, "\n\n.section .note.GNU-stack,\"\",@progbits\n"); //make sure it has a newline at the end
//}
//
//static void _fn_header(FILE *f, const velo_target_t *target, const velo_ir_func_t *func) {
//    const char *sp = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_stack_ptr);
//    const char *fp = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_frame_ptr);
//
//    fprintf(stdout, "\n");
//    fprintf(stdout, "\n%s%s:", target->symbol_prefix, func->name);
//    fprintf(stdout, "\n\tpush %s", fp);
//    fprintf(stdout, "\n\tmov %s, %s", fp, sp);
//}
//
//static void _add_reg(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src, velo_phys_reg_t rhs) {
//    const char *d = velo_phys_reg_str(target, type, dst);
//    const char *s = velo_phys_reg_str(target, type, src);
//    const char *r = velo_phys_reg_str(target, type, rhs);
//
//    if(dst != src) {
//        fprintf(f, "\n\tmov %s, %s", d, s);
//    }
//    fprintf(f, "\n\tadd %s, %s", d, r);
//}
//
//static void _add_imm(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src, uint64_t rhs) {
//    const char *d = velo_phys_reg_str(target, type, dst);
//    const char *s = velo_phys_reg_str(target, type, src);
//
//    if(dst != src) {
//        fprintf(f, "\n\tmov %s, %s", d, s);
//    }
//    fprintf(f, "\n\tadd %s, %" PRIu64, d, rhs);
//}
//
//static void _sub_reg(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src, velo_phys_reg_t rhs) {
//    const char *d = velo_phys_reg_str(target, type, dst);
//    const char *s = velo_phys_reg_str(target, type, src);
//    const char *r = velo_phys_reg_str(target, type, rhs);
//
//    if(dst != src) {
//        fprintf(f, "\n\tmov %s, %s", d, s);
//    }
//    fprintf(f, "\n\tsub %s, %s", d, r);
//}
//
//static void _sub_imm(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src, uint64_t rhs) {
//    const char *d = velo_phys_reg_str(target, type, dst);
//    const char *s = velo_phys_reg_str(target, type, src);
//
//    if(dst != src) {
//        fprintf(f, "\n\tmov %s, %s", d, s);
//    }
//    fprintf(f, "\n\tsub %s, %" PRIu64, d, rhs);
//}
//
//static void _mov_reg(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src) {
//    const char *d = velo_phys_reg_str(target, type, dst);
//    const char *s = velo_phys_reg_str(target, type, src);
//    fprintf(f, "\n\tmov %s, %s", d, s);
//}
//
//static void _mov_imm(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, uint64_t value) {
//    const char *d = velo_phys_reg_str(target, type, dst);
//    fprintf(f, "\n\tmov %s, %" PRIu64, d, value);
//}
//
//static void _load(FILE *f, const velo_target_t *target, velo_ir_type_t dst_type, velo_phys_reg_t dst, velo_phys_reg_t src_addr) {
//    const char *d = velo_phys_reg_str(target, dst_type, dst);
//    const char *s = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, src_addr);
//    fprintf(f, "\n\tmov %s, byte ptr [%s]", d, s);
//}
//
//static void _store(FILE *f, const velo_target_t *target, velo_ir_type_t src_type, velo_phys_reg_t src, velo_phys_reg_t dst_addr) {
//    const char *d = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, dst_addr);
//    const char *s = velo_phys_reg_str(target, src_type, src);
//    fprintf(f, "\n\tmov byte ptr [%s], %s", d, s);
//}
//
//static void _push_reg(FILE *f, const velo_target_t *target, velo_ir_type_t reg_type, velo_phys_reg_t reg) {
//    const char *r = velo_phys_reg_str(target, reg_type, reg);
//    fprintf(f, "\n\tpush %s", r);
//}
//
//static void _pop_reg(FILE *f, const velo_target_t *target, velo_ir_type_t reg_type, velo_phys_reg_t reg) {
//    const char *r = velo_phys_reg_str(target, reg_type, reg);
//    fprintf(f, "\n\tpop %s", r);
//}
//
//static void _alloca_reg(FILE *f, const velo_target_t *target, velo_ir_type_t size_type, velo_phys_reg_t ptr_dst, velo_phys_reg_t size) {
//    const char *sp = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_stack_ptr);
//    const char *s = velo_phys_reg_str(target, size_type, size);
//    const char *d = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, ptr_dst);
//    fprintf(f, "\n\tsub %s, %s", sp, s);
//    fprintf(f, "\n\tmov %s, %s", d, sp);
//}
//
//static void _alloca_imm(FILE *f, const velo_target_t *target, velo_phys_reg_t ptr_dst, uint64_t size) {
//    const char *sp = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_stack_ptr);
//    const char *d = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, ptr_dst);
//    fprintf(f, "\n\tsub %s, %" PRIu64, sp, size);
//    fprintf(f, "\n\tmov %s, %s", d, sp);
//}
//
//static void _label(FILE *f, const char *fn_name, velo_ir_label_t label) {
//    fprintf(f, "\n.label_%s_%" PRIu64 ":", fn_name, label);
//}
//
//static void _jump(FILE *f, const char *fn_name, velo_ir_label_t label) {
//    fprintf(f, "\n\tjmp .label_%s_%" PRIu64, fn_name, label);
//}
//
//static void _jump_if_reg(FILE *f, const velo_target_t *target, const char *fn_name, velo_ir_label_t label, velo_ir_ins_jump_type_t jump_type, velo_ir_type_t cnd_type, velo_phys_reg_t cnd) {
//    const char *c = velo_phys_reg_str(target, cnd_type, cnd);
//    fprintf(f, "\n\tcmp %s, 0", c);
//
//    switch(jump_type) {
//        case VELO_IR_INS_JUMP_ZERO: {
//            fprintf(f, "\n\tje .label_%s_%" PRIu64, fn_name, label);
//            break;
//        }
//        default:
//        case VELO_IR_INS_JUMP_ALWAYS: {
//            _jump(f, fn_name, label);
//            break;
//        }
//    }
//}
//
//static void _jump_if_imm(FILE *f, const char *fn_name, velo_ir_label_t label, velo_ir_ins_jump_type_t jump_type, uint64_t cnd) {
//    switch(jump_type) {
//        case VELO_IR_INS_JUMP_ZERO: {
//            if(cnd == 0) {
//                _jump(f, fn_name, label);
//            }
//            break;
//        }
//        default:
//        case VELO_IR_INS_JUMP_ALWAYS: {
//            _jump(f, fn_name, label);
//            break;
//        }
//    }
//}
//
//static void _call(FILE *f, const velo_target_t *target, const char *symbol) {
//    fprintf(f, "\n\tcall %s%s", target->symbol_prefix, symbol);
//}
//
//static void _ret(FILE *f, const velo_target_t *target) {
//    fprintf(f, "\n\tmov eax, 0");
//    fprintf(f, "\n\tleave");
//    fprintf(f, "\n\tret");
//}
//
//const velo_target_emitter_callbacks_t velo_x86_64_assembly_emitter = {
//    .file_header = _file_header,
//    .file_footer = _file_footer,
//    .fn_header = _fn_header,
//    .add_reg = _add_reg,
//    .add_imm = _add_imm,
//    .sub_reg = _sub_reg,
//    .sub_imm = _sub_imm,
//    .mov_reg = _mov_reg,
//    .mov_imm = _mov_imm,
//    .load = _load,
//    .store = _store,
//    .label = _label,
//    .push_reg = _push_reg,
//    .pop_reg = _pop_reg,
//    .jump = _jump,
//    .jump_if_reg = _jump_if_reg,
//    .jump_if_imm = _jump_if_imm,
//    .call = _call,
//    .ret = _ret,
//    .alloca_reg = _alloca_reg,
//    .alloca_imm = _alloca_imm,
//};
