#include <inttypes.h>
#include "common/arr.h"
#include "common/log.h"
#include "validate.h"
#include "token.h"
#include "emit.h"
#include "bf.h"

//static inline void emit_x86_64_assembly(velo_bf_token_t *tokens, const char *entry_name, size_t tape_len) {
//
//    size_t *loop_stack = NULL;
//
//    //header
//    fprintf(stdout, ".intel_syntax noprefix");
//    fprintf(stdout, "\n.section .text");
//    fprintf(stdout, "\n.global %s", entry_name);
//    fprintf(stdout, "\n.global tape");
//
//    //code
//    fprintf(stdout, "\n");
//    fprintf(stdout, "\n%s:", entry_name);
//    fprintf(stdout, "\n\tpush r12");
//    fprintf(stdout, "\n\tlea r12, [rip + tape]");
//
//    //emit tokens
//    for(size_t i = 0; i < velo_arr_len(tokens); i++) {
//        velo_bf_token_t *tok = &tokens[i];
//
//        switch(tok->type) {
//            case VELO_BF_TOK_MOV: {
//                fprintf(stdout, "\n\tadd byte ptr [r12], %" PRIi64, tok->value);
//                break;
//            }
//            case VELO_BF_TOK_PTR_MOV: {
//                fprintf(stdout, "\n\tadd r12, %" PRIi64, tok->value);
//                break;
//            }
//            case VELO_BF_TOK_SET: {
//                int64_t left = tok->value;
//                while(left != 0) {
//                    int64_t moved = 1;
//                    const char *type = "byte";
//
//                    if(left >= 8) {
//                        moved = 8;
//                        type = "qword";
//                    } else if(left >= 4) {
//                        moved = 4;
//                        type = "dword";
//                    } else if(left >= 2) {
//                        moved = 2;
//                        type = "word";
//                    }
//
//                    fprintf(stdout, "\n\tmov %s ptr [r12], 0", type);
//                    left -= moved;
//
//                    //move pointer
//                    if(left) {
//                        fprintf(stdout, "\n\tadd r12, %" PRIi64, moved);
//                    } else if(moved != 1) {
//                        fprintf(stdout, "\n\tadd r12, %" PRIi64, moved - 1);
//                    }
//                }
//                break;
//            }
//            case VELO_BF_TOK_DOT: {
//                fprintf(stdout, "\n\tmovzx edi, byte ptr [r12]");
//                fprintf(stdout, "\n\tcall putchar");
//                break;
//            }
//            case VELO_BF_TOK_COMMA: {
//                fprintf(stdout, "\n\tcall getchar");
//
//                //if EOF, we set it to 0 instead. todo: add --bf-eof flag to change this behaviour
//                fprintf(stdout, "\n\tcmp eax, -1");
//                fprintf(stdout, "\n\tjne .input_store_%zu_%zu", tok->line, tok->col);
//                fprintf(stdout, "\n\tmov eax, 0");
//                fprintf(stdout, "\n.input_store_%zu_%zu:", tok->line, tok->col);
//                fprintf(stdout, "\n\tmov [r12], al");
//                break;
//            }
//            case VELO_BF_TOK_BRACKET_OPEN: {
//                fprintf(stdout, "\n.loop_start_%zu_%zu:", tok->line, tok->col);
//                fprintf(stdout, "\n\tcmp byte ptr [r12], 0");
//                fprintf(stdout, "\n\tje .loop_end_%zu_%zu", tok->line, tok->col);
//                velo_arr_push(loop_stack, i);
//                break;
//            }
//            case VELO_BF_TOK_BRACKET_CLOSE: {
//                size_t loop_i = velo_arr_pop(loop_stack);
//                velo_bf_token_t *loop_tok = &tokens[loop_i];
//                fprintf(stdout, "\n\tjmp .loop_start_%zu_%zu", loop_tok->line, loop_tok->col);
//                fprintf(stdout, "\n.loop_end_%zu_%zu:", loop_tok->line, loop_tok->col);
//                break;
//            }
//            default:
//                break;
//        }
//    }
//
//    fprintf(stdout, "\n\tpop r12");
//    fprintf(stdout, "\n\tmov eax, 0");
//    fprintf(stdout, "\n\tret");
//    fprintf(stdout, "\n");
//
//    //footer
//    fprintf(stdout, "\n.section .bss");
//    fprintf(stdout, "\ntape:");
//    fprintf(stdout, "\n\t.zero %zu", tape_len);
//    fprintf(stdout, "\n\n.section .note.GNU-stack,\"\",@progbits\n"); //make sure it has a newline at the end
//
//    velo_arr_free(loop_stack);
//}

velo_ir_t *velo_bf_compile(const char *filename, const char *content) {
    velo_bf_token_t *tokens = NULL;
    velo_ir_t *ir = NULL;

    //tokenize the contents
    tokens = velo_bf_tokenize(filename, content);
    if(!tokens) {
        goto cleanup;
    }

    //validate the tokens
    if(!velo_bf_validate_tokens(tokens)) {
        goto cleanup;
    }

    //emit ir
    ir = velo_bf_emit_ir(tokens, "mandelbrot", 0x100);

cleanup:
    velo_arr_free(tokens);
    return ir;
}