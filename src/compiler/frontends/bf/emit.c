#include "compiler/ir/ins.h"
#include "compiler/ir/ir.h"
#include "compiler/ir/print.h"
#include "common/arr.h"
#include "common/log.h"
#include "emit.h"

typedef struct velo_bf_brackets_t {
    velo_ir_label_t start;
    velo_ir_label_t end;
} velo_bf_brackets_t;

#define ADD(INS) \
    if(!velo_ir_func_push_ins(func, (INS))) { \
        velo_log_err("failed to push instruction to function\n"); \
        goto err; \
    }

velo_ir_t *velo_bf_emit_ir(velo_bf_token_t *tokens, const char *entry_name, uint64_t tape_len) {
    velo_bf_brackets_t *brackets = NULL;
    velo_ir_func_t *func = NULL;
    velo_ir_t *ir = NULL;

    ir = velo_ir_new();
    if(!ir) {
        velo_log_err("failed to allocate ir\n");
        goto err;
    }

    //create function
    func = velo_ir_func_new(entry_name);
    if(!func) {
        velo_log_err("failed to allocate function\n");
        goto err;
    }

    velo_ir_label_t current_label = 0;
    velo_ir_reg_t tape_register = 0;
    velo_ir_reg_t temp_register = 1;
    velo_ir_reg_t noop_register = 2;
    ADD(velo_ir_ins_alloca(tape_register, velo_ir_ins_operand_imm(tape_len)));

    //memset
    const velo_ir_ins_arg_t arguments[3] = {
        velo_ir_ins_arg(VELO_IR_TYPE_PTR, velo_ir_ins_operand_reg(tape_register)),
        velo_ir_ins_arg(VELO_IR_TYPE_I32, velo_ir_ins_operand_imm(0)),
        velo_ir_ins_arg(VELO_IR_TYPE_U64, velo_ir_ins_operand_imm(tape_len))
    };
    ADD(velo_ir_ins_call(VELO_IR_TYPE_PTR, tape_register, arguments, 3, "memset"));

    for(size_t i = 0; i < velo_arr_len(tokens); i++) {
        velo_bf_token_t *tok = &tokens[i];

        switch(tok->type) {
            case VELO_BF_TOK_ARR_RIGHT: {
                ADD(velo_ir_ins_add(VELO_IR_TYPE_PTR, tape_register, velo_ir_ins_operand_reg(tape_register), velo_ir_ins_operand_imm(1)));
                break;
            }
            case VELO_BF_TOK_ARR_LEFT: {
                ADD(velo_ir_ins_sub(VELO_IR_TYPE_PTR, tape_register, velo_ir_ins_operand_reg(tape_register), velo_ir_ins_operand_imm(1)));
                break;
            }
            case VELO_BF_TOK_PLUS: {
                ADD(velo_ir_ins_load(VELO_IR_TYPE_U8, temp_register, velo_ir_ins_operand_reg(tape_register)));
                ADD(velo_ir_ins_add(VELO_IR_TYPE_U8, temp_register, velo_ir_ins_operand_reg(temp_register), velo_ir_ins_operand_imm(1)));
                ADD(velo_ir_ins_store(VELO_IR_TYPE_U8, velo_ir_ins_operand_reg(tape_register), velo_ir_ins_operand_reg(temp_register)));
                break;
            }
            case VELO_BF_TOK_MINUS: {
                ADD(velo_ir_ins_load(VELO_IR_TYPE_U8, temp_register, velo_ir_ins_operand_reg(tape_register)));
                ADD(velo_ir_ins_sub(VELO_IR_TYPE_U8, temp_register, velo_ir_ins_operand_reg(temp_register), velo_ir_ins_operand_imm(1)));
                ADD(velo_ir_ins_store(VELO_IR_TYPE_U8, velo_ir_ins_operand_reg(tape_register), velo_ir_ins_operand_reg(temp_register)));
                break;
            }
            case VELO_BF_TOK_DOT: {

                const velo_ir_ins_arg_t arguments[1] = {
                    velo_ir_ins_arg(VELO_IR_TYPE_I32, velo_ir_ins_operand_reg(temp_register))
                };
                
                ADD(velo_ir_ins_load(VELO_IR_TYPE_U8, temp_register, velo_ir_ins_operand_reg(tape_register)));
                ADD(velo_ir_ins_call(VELO_IR_TYPE_I32, noop_register, arguments, 1, "putchar"));
                break;
            }
            case VELO_BF_TOK_COMMA: {
                ADD(velo_ir_ins_call(VELO_IR_TYPE_U8, temp_register, NULL, 0, "getchar"));
                break;
            }
            case VELO_BF_TOK_BRACKET_OPEN: {
                velo_bf_brackets_t b;
                b.start = current_label++;
                b.end = current_label++;
                if(!velo_arr_push(brackets, b)) {
                    velo_log_err("unable to allocate memory for bf brackets\n");
                    goto err;
                }

                ADD(velo_ir_ins_label(b.start));
                ADD(velo_ir_ins_load(VELO_IR_TYPE_U8, temp_register, velo_ir_ins_operand_reg(tape_register)));
                ADD(velo_ir_ins_jump(VELO_IR_TYPE_U8, b.end, velo_ir_ins_operand_reg(temp_register), VELO_IR_INS_JUMP_ZERO));
                break;
            }
            case VELO_BF_TOK_BRACKET_CLOSE: {
                velo_bf_brackets_t b = velo_arr_pop(brackets);
                ADD(velo_ir_ins_jump(VELO_IR_TYPE_U8, b.start, velo_ir_ins_operand_imm(0), VELO_IR_INS_JUMP_ALWAYS));
                ADD(velo_ir_ins_label(b.end));
                break;
            }
            case VELO_BF_TOK_EOF:
            default: {
                ADD(velo_ir_ins_ret_void());
                break;
            }
        }
    }

    if(!velo_ir_add_func(ir, func)) {
        velo_log_err("failed to add function to ir\n");
        goto err;
    } else {
        func = NULL;
    }

    velo_ir_print(ir);

    velo_arr_free(brackets);
    return ir;
err:
    velo_ir_func_free(func);
    velo_ir_free(ir);
    velo_arr_free(brackets);
    return NULL;
}