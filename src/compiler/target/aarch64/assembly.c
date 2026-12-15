#include <inttypes.h>
#include <stdio.h>

//static inline const char *srdldr_suffix(velo_ir_type_t type) {
//    switch(type) {
//        case VELO_IR_TYPE_U8:
//        case VELO_IR_TYPE_I8:
//            return "b";
//        case VELO_IR_TYPE_U16:
//        case VELO_IR_TYPE_I16:
//            return "h";
//        case VELO_IR_TYPE_U32:
//        case VELO_IR_TYPE_U64:
//        case VELO_IR_TYPE_I32:
//        case VELO_IR_TYPE_I64:
//        case VELO_IR_TYPE_F32:
//        case VELO_IR_TYPE_F64:
//        case VELO_IR_TYPE_PTR:
//        case VELO_IR_TYPE_VOID:
//            break;
//    }
//    return "";
//}
//
//static void _file_header(FILE *f, const velo_target_t *target, const velo_ir_t *ir) {
//    fprintf(f, ".text");
//
//    for(size_t i = 0; i < ir->function_count; i++) {
//        fprintf(f, "\n.global %s%s", target->symbol_prefix, ir->functions[i]->name);
//    }
//}
//
//static void _file_footer(FILE *f, const velo_target_t *target, const velo_ir_t *ir) {
//    fprintf(f, "\n");
//}
//
//static void _fn_header(FILE *f, const velo_target_t *target, const velo_ir_func_t *func) {
//    const char *sp = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_stack_ptr);
//    const char *fp = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_frame_ptr);
//    const char *lr = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_link_ptr);
//
//    fprintf(stdout, "\n");
//    fprintf(stdout, "\n%s%s:", target->symbol_prefix, func->name);
//    fprintf(f, "\n\tstp %s, %s, [%s, #-16]!", fp, lr, sp);
//    fprintf(f, "\n\tmov %s, %s", fp, sp);
//}
//
//static void _add_reg(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src, velo_phys_reg_t rhs) {
//    const char *d = velo_phys_reg_str(target, type, dst);
//    const char *s = velo_phys_reg_str(target, type, src);
//    const char *r = velo_phys_reg_str(target, type, rhs);
//    fprintf(f, "\n\tadd %s, %s, %s", d, s, r);
//}
//
//static void _add_imm(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src, uint64_t rhs) {
//    const char *d = velo_phys_reg_str(target, type, dst);
//    const char *s = velo_phys_reg_str(target, type, src);
//    fprintf(f, "\n\tadd %s, %s, #%" PRIu64, d, s, rhs);
//}
//
//static void _sub_reg(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src, velo_phys_reg_t rhs) {
//    const char *d = velo_phys_reg_str(target, type, dst);
//    const char *s = velo_phys_reg_str(target, type, src);
//    const char *r = velo_phys_reg_str(target, type, rhs);
//    fprintf(f, "\n\tsub %s, %s, %s", d, s, r);
//}
//
//static void _sub_imm(FILE *f, const velo_target_t *target, velo_ir_type_t type, velo_phys_reg_t dst, velo_phys_reg_t src, uint64_t rhs) {
//    const char *d = velo_phys_reg_str(target, type, dst);
//    const char *s = velo_phys_reg_str(target, type, src);
//    fprintf(f, "\n\tsub %s, %s, #%" PRIu64, d, s, rhs);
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
//    fprintf(f, "\n\tldr%s %s, [%s]", srdldr_suffix(dst_type), d, s);
//}
//
//static void _store(FILE *f, const velo_target_t *target, velo_ir_type_t src_type, velo_phys_reg_t src, velo_phys_reg_t dst_addr) {
//    const char *d = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, dst_addr);
//    const char *s = velo_phys_reg_str(target, src_type, src);
//    fprintf(f, "\n\tstr%s %s, [%s]", srdldr_suffix(src_type), s, d);
//}
//
//static void _push_reg(FILE *f, const velo_target_t *target, velo_ir_type_t reg_type, velo_phys_reg_t reg) {
//    const char *s = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_stack_ptr);
//    const char *r = velo_phys_reg_str(target, reg_type, reg);
//    fprintf(f, "\n\tstr %s, [%s, #-16]!", r, s);
//}
//
//static void _pop_reg(FILE *f, const velo_target_t *target, velo_ir_type_t reg_type, velo_phys_reg_t reg) {
//    const char *s = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_stack_ptr);
//    const char *r = velo_phys_reg_str(target, reg_type, reg);
//    fprintf(f, "\n\tldr %s, [%s], #16", r, s);
//}
//
//static void _alloca_reg(FILE *f, const velo_target_t *target, velo_ir_type_t size_type, velo_phys_reg_t ptr_dst, velo_phys_reg_t size) {
//    const char *sp = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_stack_ptr);
//    const char *s = velo_phys_reg_str(target, size_type, size);
//    const char *d = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, ptr_dst);
//    fprintf(f, "\n\tsub %s, %s, %s", sp, sp, s);
//    fprintf(f, "\n\tmov %s, %s", d, sp);
//}
//
//static void _alloca_imm(FILE *f, const velo_target_t *target, velo_phys_reg_t ptr_dst, uint64_t size) {
//    const char *sp = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_stack_ptr);
//    const char *d = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, ptr_dst);
//    fprintf(f, "\n\tsub %s, %s, #%" PRIu64, sp, sp, size);
//    fprintf(f, "\n\tmov %s, %s", d, sp);
//}
//
//static void _label(FILE *f, const char *fn_name, velo_ir_label_t label) {
//    fprintf(f, "\nlabel_%s_%" PRIu64 ":", fn_name, label);
//}
//
//static void _jump(FILE *f, const char *fn_name, velo_ir_label_t label) {
//    fprintf(f, "\n\tb label_%s_%" PRIu64, fn_name, label);
//}
//
//static void _jump_if_reg(FILE *f, const velo_target_t *target, const char *fn_name, velo_ir_label_t label, velo_ir_ins_jump_type_t jump_type, velo_ir_type_t cnd_type, velo_phys_reg_t cnd) {
//    const char *c = velo_phys_reg_str(target, cnd_type, cnd);
//
//    switch(jump_type) {
//        case VELO_IR_INS_JUMP_ZERO: {
//            fprintf(f, "\n\tcbz %s, label_%s_%" PRIu64, c, fn_name, label);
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
//    fprintf(f, "\n\tbl %s%s", target->symbol_prefix, symbol);
//}
//
//static void _ret(FILE *f, const velo_target_t *target) {
//    const char *sp = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_stack_ptr);
//    const char *fp = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_frame_ptr);
//    const char *lr = velo_phys_reg_str(target, VELO_IR_TYPE_PTR, target->register_link_ptr);
//    fprintf(f, "\n\tmov %s, %s", sp, fp);
//    fprintf(f, "\n\tldp %s, %s, [%s], #16", fp, lr, sp);
//    fprintf(f, "\n\tret");
//}
//
//const velo_target_emitter_callbacks_t velo_aarch64_assembly_emitter = {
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
