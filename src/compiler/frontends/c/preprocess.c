#include "compiler/target/file.h"
#include "common/diagnostics/codes.h"
#include "common/diagnostics/log.h"
#include "preprocess.h"
#include "token.h"
#include "c.h"

static int32_t _macro_cmpr(const void *a, const void *b) {
    const velo_c_macro_t *lhs = a;
    const velo_c_macro_t *rhs = b;

    if(lhs->name_len > rhs->name_len) {
        return 1;
    }
    if(lhs->name_len < rhs->name_len) {
        return -1;
    }
    return strncmp(lhs->name, rhs->name, rhs->name_len);
}

static int32_t _parse_pp_tokens(velo_c_translation_ctx_t *ctx, const velo_c_token_t *in);

static const velo_c_token_t *_parse_include(velo_c_translation_ctx_t *ctx, const velo_c_token_t *tok) {
    velo_target_file_t file = {0};
    const velo_c_token_t *header_name_tok;
    if(velo_c_tok_is_ident(tok, "include")) {
        
        header_name_tok = velo_c_tok_stream_next(tok, 1, 0);
        if(velo_c_tok_is_type(header_name_tok, VELO_C_TOK_PP_H_HEADER_NAME)) {
            file = velo_target_read_file(header_name_tok->str + 1, header_name_tok->str_len - 2, "", VELO_FOPEN_TYPE_SYSTEM, NULL, ctx->mem_ctx);
        } else if(velo_c_tok_is_type(header_name_tok, VELO_C_TOK_PP_Q_HEADER_NAME)) {
            file = velo_target_read_file(header_name_tok->str + 1, header_name_tok->str_len - 2, "", VELO_FOPEN_TYPE_LOCAL, NULL, ctx->mem_ctx);
        } else if(velo_c_tok_is_type(header_name_tok, VELO_C_TOK_EOF)) {
            velo_log_token_errf(tok, VELO_DIAG_CODE_C_UNEXPECTED_EOF_TOKEN, "unexpected EOF token after \"%.*s\"", (int)tok->str_len, tok->str);
            ctx->res = 0;
        } else {
            velo_log_token_errf(header_name_tok, VELO_DIAG_CODE_C_UNEXPECTED_TOKEN, "expected a header name token");
            ctx->res = 0;
        }
    } else {
        return NULL;
    }

    if(!file.contents || !file.path) {
        return header_name_tok;
    }

    velo_c_token_t *tokens = velo_c_tokenize(file.path, file.contents, ctx->mem_ctx);
    if(!tokens) {
        ctx->res = 0;
    } else {
        if(!_parse_pp_tokens(ctx, tokens)) {
            ctx->res = 0;
        }
    }
    return header_name_tok;
}

static const velo_c_token_t *_parse_ifndef_ifdef(velo_c_translation_ctx_t *ctx, const velo_c_token_t *tok) {
    int32_t is_ifndef = velo_c_tok_is_ident(tok, "ifndef");
    int32_t is_ifdef = velo_c_tok_is_ident(tok, "ifdef");
    if(!is_ifndef && !is_ifdef) {
        return NULL;
    }
    const velo_c_token_t *orig = tok;

    //if it doesnt exist, we should just continue normally
    tok = velo_c_tok_stream_next(tok, 1, 0);
    if(tok->type == VELO_C_TOK_EOF) {
        return orig;
    }
    
    velo_mem_vpush(ctx->cond_directive_stack, *orig);
    velo_c_macro_t key = (velo_c_macro_t){.name = tok->str, .name_len = tok->str_len};
    velo_c_macro_t *macro = velo_mem_vfind(ctx->macros, &key, _macro_cmpr);
    int32_t should_continue = (is_ifndef && !macro) || (is_ifdef && macro);
    if(should_continue) {
        return orig;
    }

    //otherwise we need to find the next directive that can change the behaviour
    int64_t depth = 1;
    while(tok->type != VELO_C_TOK_EOF) {
        const velo_c_token_t *next = tok + 1;
        printf("> %.*s\n", (int)next->str_len, next->str);
        
        if(velo_c_tok_is_ident(next, "if") || velo_c_tok_is_ident(next, "ifdef") || velo_c_tok_is_ident(next, "ifndef")) {
            depth++;
            continue;
        }

        if(velo_c_tok_is_ident(next, "endif") || velo_c_tok_is_ident(next, "else") || velo_c_tok_is_ident(next, "elif")) {
            printf("ENDIF!!!!!!!!\n");
            depth--;
        }

        if(depth == 0) {
            printf("WE ARE ALSO FREAKING DONE!!\n");
            break;
        }
        tok = next;
    }

    return tok;
}

static const velo_c_token_t *_parse_endif(velo_c_translation_ctx_t *ctx, const velo_c_token_t *tok) {
    if(!velo_c_tok_is_ident(tok, "endif")) {
        return NULL;
    }

    if(velo_mem_vlen(ctx->cond_directive_stack)) {
        velo_mem_vpop(ctx->cond_directive_stack);
    } else {
        velo_log_token_errf(tok, VELO_DIAG_CODE_C_UNOPENED_COND_DIRECTIVE, "#endif without #if");
        ctx->res = 0;
    }
    return tok++;
}

static const velo_c_token_t *_parse_define(velo_c_translation_ctx_t *ctx, const velo_c_token_t *tok) {
    if(!velo_c_tok_is_ident(tok, "define")) {
        return NULL;
    }

    const velo_c_token_t *macro_name = velo_c_tok_stream_next(tok, 1, 0);
    velo_c_macro_t macro = {
        .name = macro_name->str,
        .name_len = macro_name->str_len,
    };

    printf("WTf!\n");
    velo_mem_vins(ctx->macros, &macro, _macro_cmpr);
    printf("WTf!\n");
    return tok;
}

static const velo_c_token_t *_parse_undef(velo_c_translation_ctx_t *ctx, const velo_c_token_t *tok) {
    if(!velo_c_tok_is_ident(tok, "undef")) {
        return NULL;
    }

    const velo_c_token_t *macro_name = velo_c_tok_stream_next(tok, 1, 0);
    velo_c_macro_t key = {
        .name = macro_name->str,
        .name_len = macro_name->str_len,
    };
    velo_mem_vdel(ctx->macros, &key, _macro_cmpr);
    return tok;
}

static int32_t _parse_pp_tokens(velo_c_translation_ctx_t *ctx, const velo_c_token_t *in) {
    while(in->type != VELO_C_TOK_EOF) {
        switch(in->type) {
            case VELO_C_TOK_HASH: {

                const velo_c_token_t *next = velo_c_tok_stream_next(in, 1, 0);
                printf("LKASJDLAKSDJ %.*s\n", (int)next->str_len, next->str);
                const velo_c_token_t *res_tok = _parse_include(ctx, next);
                if(!res_tok) {
                    res_tok = _parse_ifndef_ifdef(ctx, next);
                }
                if(!res_tok) {
                    res_tok = _parse_endif(ctx, next);
                }
                if(!res_tok) {
                    res_tok = _parse_define(ctx, next);
                }
                if(!res_tok) {
                    res_tok = _parse_undef(ctx, next);
                }
                
                if(!res_tok) {
                    velo_log_token_err(next, VELO_DIAG_CODE_C_INVALID_PP_DIRECTIVE);
                    ctx->res = 0;
                }
                in = res_tok ? res_tok : in;
                
                //continue until we hit newline or eof
                in = velo_c_tok_stream_next_line(in);
                break;
            }
            default:
                velo_mem_vpush(ctx->processed_tokens, *in);
                break;
        }
        in++;
    }
    return 1;
}

int32_t velo_c_preprocess(const char *filename, const velo_c_token_t *in, velo_c_translation_ctx_t *ctx) {
    
    if(!_parse_pp_tokens(ctx, in)) {
        goto err;
    }

    //add the eof too
    velo_mem_vpush(ctx->processed_tokens, ((velo_c_token_t){.type = VELO_C_TOK_EOF}));

    //check if there were any conditional directives that are unclosed
    for(size_t i = 0; i < velo_mem_vlen(ctx->cond_directive_stack); i++) {
        velo_log_token_err(&ctx->cond_directive_stack[i], VELO_DIAG_CODE_C_UNCLOSED_COND_DIRECTIVE);
        ctx->res = 0;
    }
    
    velo_c_tok_print(ctx->processed_tokens);
    
    //cleanup
    if(!ctx->res) {
        goto err;
    }
    return 1;
err:
    return 0;
}
