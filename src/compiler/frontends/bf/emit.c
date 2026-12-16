#include "compiler/ir/bb.h"
#include "compiler/ir/module.h"
#include "compiler/ir/func.h"
#include "common/arr.h"
#include "common/log.h"
#include "compiler/ir/reg.h"
#include <assert.h>
#include "emit.h"

typedef struct velo_bf_block_t {
    velo_ir_bb_t *start;
    velo_ir_bb_t *end;
} velo_bf_block_t;

#define ASSERT_REG(REG) \
    if((REG) == NULL) { \
        velo_log_err("null register at '%s:%i'\n", __FILE__, __LINE__); \
        goto err; \
    }

#define ASSERT_BB(BB) \
    if((BB) == NULL) { \
        velo_log_err("null basic block at '%s:%i'\n", __FILE__, __LINE__); \
        goto err; \
    }
    
#define ASSERT_INS_RES(RESULT) \
    if((RESULT) == 0) { \
        velo_log_err("instruction emission failed at '%s:%i'\n", __FILE__, __LINE__); \
        goto err; \
    }

#define ASSERT(COND) \
    if(!(COND)) { \
        velo_log_err("assertion failed at '%s:%i': '%s'\n", __FILE__, __LINE__, #COND); \
        goto err; \
    }
    
velo_ir_module_t *velo_bf_emit_ir(velo_bf_token_t *tokens, const char *entry_name, uint64_t tape_len) {
    
    velo_bf_block_t *blocks = NULL;
    velo_ir_module_t *mod = velo_ir_module_new();
    if(!mod) {
        velo_log_err("failed to allocate ir module\n");
        goto err;
    }

    //create function
    velo_ir_type_t return_type = VELO_IR_TYPE_I32;
    velo_ir_func_t *func = velo_ir_func_new(mod, entry_name, return_type);
    if(!func) {
        velo_log_err("failed to allocate function\n");
        goto err;
    }

    //create root block
    velo_ir_bb_t *current_bb = velo_ir_bb_new(func);
    ASSERT_BB(current_bb);
    const velo_ir_reg_t *tape_reg = velo_ir_bb_emit_alloci(current_bb, tape_len);
    ASSERT_REG(tape_reg);

    const velo_ir_reg_t *val = velo_ir_bb_emit_movi(current_bb, VELO_IR_TYPE_I32, 0);
    const velo_ir_reg_t *len = velo_ir_bb_emit_movi(current_bb, VELO_IR_TYPE_U64, tape_len);
    ASSERT_REG(val);
    ASSERT_REG(len);
    tape_reg = velo_ir_bb_emit_call(current_bb, VELO_IR_TYPE_PTR, "memset", (const velo_ir_reg_t *[]){ tape_reg, val, len }, 3);
    ASSERT_REG(tape_reg);
    
    for(size_t i = 0; i < velo_arr_len(tokens); i++) {
        velo_bf_token_t *tok = &tokens[i];

        switch(tok->type) {
            case VELO_BF_TOK_ARR_RIGHT: {
                tape_reg = velo_ir_bb_emit_addi(current_bb, tape_reg, 1);
                ASSERT_REG(tape_reg);
                break;
            }
            case VELO_BF_TOK_ARR_LEFT: {
                tape_reg = velo_ir_bb_emit_subi(current_bb, tape_reg, 1);
                ASSERT_REG(tape_reg);
                break;
            }
            case VELO_BF_TOK_PLUS: {
                const velo_ir_reg_t *load = velo_ir_bb_emit_load(current_bb, VELO_IR_TYPE_U8, tape_reg);
                ASSERT_REG(load);
                const velo_ir_reg_t *add = velo_ir_bb_emit_addi(current_bb, load, 1);
                ASSERT_REG(add);
                ASSERT_INS_RES(velo_ir_bb_emit_store(current_bb, tape_reg, add));
                break;
            }
            case VELO_BF_TOK_MINUS: {
                const velo_ir_reg_t *load = velo_ir_bb_emit_load(current_bb, VELO_IR_TYPE_U8, tape_reg);
                ASSERT_REG(load);
                const velo_ir_reg_t *sub = velo_ir_bb_emit_subi(current_bb, load, 1);
                ASSERT_REG(sub);
                ASSERT_INS_RES(velo_ir_bb_emit_store(current_bb, tape_reg, sub));
                break;
            }
            case VELO_BF_TOK_DOT: {
                const velo_ir_reg_t *val = velo_ir_bb_emit_load(current_bb, VELO_IR_TYPE_U8, tape_reg);
                ASSERT_REG(val);
                const velo_ir_reg_t *ret = velo_ir_bb_emit_call(current_bb, VELO_IR_TYPE_VOID, "putchar", &val, 1);
                ASSERT_REG(ret);
                break;
            }
            case VELO_BF_TOK_COMMA: {
                const velo_ir_reg_t *ret = velo_ir_bb_emit_call(current_bb, VELO_IR_TYPE_U8, "getchar", NULL, 0);
                ASSERT_REG(ret);
                ASSERT_INS_RES(velo_ir_bb_emit_store(current_bb, tape_reg, ret));
                break;
            }
            case VELO_BF_TOK_BRACKET_OPEN: {

                velo_ir_bb_t *start = velo_ir_bb_new(func);
                velo_ir_bb_t *body = velo_ir_bb_new(func);
                velo_ir_bb_t *end = velo_ir_bb_new(func);
                ASSERT_BB(start);
                ASSERT_BB(body);
                ASSERT_BB(end);

                //jump to the new block 'start'
                ASSERT_INS_RES(velo_ir_bb_emit_jump(current_bb, start, &tape_reg, 1));

                //start block
                const velo_ir_reg_t *tptr = velo_ir_bb_emit_arg(start, VELO_IR_TYPE_PTR);
                ASSERT_REG(tptr);
                const velo_ir_reg_t *cnd = velo_ir_bb_emit_load(start, VELO_IR_TYPE_U8, tptr);
                ASSERT_REG(cnd);
                ASSERT_INS_RES(velo_ir_bb_emit_branch(start, VELO_IR_CND_IS_ZERO, cnd, end, body, &tptr, 1, &tptr, 1));

                //body block
                current_bb = body;
                tape_reg = velo_ir_bb_emit_arg(current_bb, VELO_IR_TYPE_PTR);
                ASSERT_REG(tape_reg);
                
                velo_bf_block_t block = {
                    .start = start,
                    .end = end,
                };
                if(!velo_arr_push(blocks, block)) {
                    velo_log_err("unable to allocate memory for bf block\n");
                    goto err;
                }
                break;
            }
            case VELO_BF_TOK_BRACKET_CLOSE: {
                velo_bf_block_t block = velo_arr_pop(blocks);
                ASSERT_INS_RES(velo_ir_bb_emit_jump(current_bb, block.start, &tape_reg, 1));
                current_bb = block.end;
                tape_reg = velo_ir_bb_emit_arg(current_bb, VELO_IR_TYPE_PTR);
                ASSERT_REG(tape_reg);
                break;
            }
            case VELO_BF_TOK_EOF:
            default: {
                ASSERT(return_type == VELO_IR_TYPE_I32);
                ASSERT_INS_RES(velo_ir_bb_emit_returni(current_bb, 0));
                break;
            }
        }
    }

    velo_arr_free(blocks);
    return mod;
err:
    velo_ir_module_free(mod);
    velo_arr_free(blocks);
    return NULL;
}
