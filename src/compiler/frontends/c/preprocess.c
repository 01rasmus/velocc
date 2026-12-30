#include <errno.h>
#include <string.h>
#include "compiler/target/file.h"
#include "common/diagnostics/codes.h"
#include "common/diagnostics/log.h"
#include "common/mem/mem.h"
#include "preprocess.h"
#include "token.h"
#include "c.h"

static int32_t pp_replace_identifier(const velo_c_token_t *stream, const velo_c_token_t *root_ident_tok, size_t stack_len, velo_c_translation_ctx_t *ctx);
static int32_t parse_pp_tokens(const velo_c_token_t *stream, velo_c_translation_ctx_t *ctx);

static const velo_c_token_t *parse_include_directive(const velo_c_token_t *stream, velo_c_translation_ctx_t *ctx) {

    //get new file
    velo_target_file_t file = {0};
    const velo_c_token_t *file_tok = velo_c_tok_stream_next(stream, 1, 0);
    errno = 0;
    
    if(velo_c_tok_is_type(file_tok, VELO_C_TOK_PP_H_HEADER_NAME)) {
        file = velo_target_read_file(file_tok->str + 1, file_tok->str_len - 2, "", VELO_FOPEN_TYPE_SYSTEM, NULL, ctx->mem_ctx);
    } else if(velo_c_tok_is_type(file_tok, VELO_C_TOK_PP_Q_HEADER_NAME)) {
        file = velo_target_read_file(file_tok->str + 1, file_tok->str_len - 2, "", VELO_FOPEN_TYPE_LOCAL, NULL, ctx->mem_ctx);
    } else if(velo_c_tok_is_type(file_tok, VELO_C_TOK_EOF)) {
        velo_log_token_errf(stream, VELO_DIAG_CODE_C_UNEXPECTED_EOF_TOKEN, "unexpected EOF token after \"%.*s\"", (int)stream->str_len, stream->str);
        ctx->res = 0;
    } else {
        velo_log_token_errf(file_tok, VELO_DIAG_CODE_C_UNEXPECTED_TOKEN, "expected a header name token");
        ctx->res = 0;
    }

    if(!file.contents || !file.path) {
        if(errno) {
            velo_log_token_errf(file_tok, VELO_DIAG_CODE_FILE_IO_ERROR, "unable to open '%.*s': %s", (int)file_tok->str_len - 2, file_tok->str + 1, strerror(errno));
        } else {
            velo_log_token_errf(file_tok, VELO_DIAG_CODE_FILE_IO_ERROR, "unable to open '%.*s'", (int)file_tok->str_len - 2, file_tok->str + 1);
        }
        return file_tok + 1;
    }
    velo_c_token_t *tokens = velo_c_tokenize(file.path, file.contents, ctx->mem_ctx);
    if(!tokens) {
        ctx->res = 0;
    } else {
        if(!parse_pp_tokens(tokens, ctx)) {
            ctx->res = 0;
        }
    }
    return file_tok + 1;
}

static const velo_c_token_t *parse_define_directive(const velo_c_token_t *stream, velo_c_translation_ctx_t *ctx) {
    const velo_c_token_t *name_tok = velo_c_tok_stream_next(stream, 1, 0);
    stream = name_tok + 1;

    //if it is a non-functional style macro
    if(velo_c_tok_is_type(stream, VELO_C_TOK_SPACE)) {

        const velo_c_token_t *start = stream + 1;
        const velo_c_token_t *end = velo_c_tok_stream_next_line(start); //this will now point onto the newline token, make sure caller does not skip this token
        velo_c_macro_t key = {
            .name = name_tok->str,
            .name_len = name_tok->str_len,
            .replacement_list = start,
            .replacement_count = end - start,
        };
        velo_mem_vins(ctx->macros, &key, velo_c_macro_cmpr);
        return end;
    }

    velo_log_err(VELO_DIAG_CODE_UNIMPLEMENTED_FEATURE, "function style macros arent implemented yet");
    return stream;
}

static const velo_c_token_t *parse_undef_directive(const velo_c_token_t *stream, velo_c_translation_ctx_t *ctx) {
    const velo_c_token_t *name_tok = velo_c_tok_stream_next(stream, 1, 0);
    velo_c_macro_t key = {
        .name = name_tok->str,
        .name_len = name_tok->str_len,
    };
    velo_mem_vdel(ctx->macros, &key, velo_c_macro_cmpr);
    return name_tok;
}

static const velo_c_token_t *parse_error_directive(const velo_c_token_t *stream, velo_c_translation_ctx_t *ctx) {
    char *str = NULL;
    const velo_c_token_t *end = velo_c_tok_stream_next_line(stream);
    size_t len = 1;
    for(const velo_c_token_t *t = stream; t != end; t++) {
        len += t->str_len;
    }
    str = velo_mem_raw_alloc(len);
    size_t offset = 0;
    for(const velo_c_token_t *t = stream; t != end; t++) {
        offset += snprintf(str + offset, len, "%.*s", (int)t->str_len, t->str);
    }
    
    ctx->res = 0;
    velo_log_token_errf(stream - 1, VELO_DIAG_CODE_C_CUSTOM_PP_ERROR, "#error%s", str);
    velo_mem_raw_free(str);
    return end;
}

static const velo_c_token_t *parse_pp_directive(const velo_c_token_t *stream, velo_c_translation_ctx_t *ctx) {
    if(velo_c_tok_is_ident(stream, "define")) {
        return parse_define_directive(++stream, ctx);
    } else if(velo_c_tok_is_ident(stream, "include")) {
        return parse_include_directive(++stream, ctx);
    } else if(velo_c_tok_is_ident(stream, "undef")) {
        return parse_undef_directive(++stream, ctx);
    } else if(velo_c_tok_is_ident(stream, "error")) {
        return parse_error_directive(++stream, ctx);
    } else {
        velo_log_token_err(stream, VELO_DIAG_CODE_C_INVALID_PP_DIRECTIVE);
        ctx->res = 0;
        return stream;
    }
}

static void insert_macro_tokens(velo_c_macro_t *macro, const velo_c_token_t *root_ident_tok, velo_c_translation_ctx_t *ctx) {

    //if it is a replace_func, we should run its function instead.
    //we need a function due to things like, "__LINE__"
    //and "__FILE__" being completely dynamic
    if(macro->replace_func) {
        velo_mem_vpush(ctx->processed_tokens, macro->replace_func(root_ident_tok, ctx->mem_ctx));
        return;
    }
    
    for(size_t i = 0; i < macro->replacement_count; i++) {

        if(!pp_replace_identifier(&macro->replacement_list[i], root_ident_tok, velo_mem_vlen(ctx->macro_use_stack), ctx)) {
            velo_mem_vpush(ctx->processed_tokens, macro->replacement_list[i]);
        }
    }
}

static int32_t pp_replace_identifier(const velo_c_token_t *stream, const velo_c_token_t *root_ident_tok, size_t stack_len, velo_c_translation_ctx_t *ctx) {
    if(stream->type != VELO_C_TOK_IDENTIFIER) {
        return 0;
    }

    velo_c_macro_t key = {
        .name = stream->str,
        .name_len = stream->str_len,
    };
    velo_c_macro_t *macro = velo_mem_vfind(ctx->macros, &key, velo_c_macro_cmpr);
    if(!macro) {
        return 0;
    }

    ptrdiff_t macro_index = macro - ctx->macros;
    for(size_t i = 0; i < velo_mem_vlen(ctx->macro_use_stack); i++) {
        if(ctx->macro_use_stack[i] == macro_index) {
            return 0;
        }
    }

    velo_mem_vpush(ctx->macro_use_stack, macro_index);
    insert_macro_tokens(macro, root_ident_tok, ctx);
    velo_mem_vset_len(ctx->macro_use_stack, stack_len);
    return 1;
}

static int32_t parse_pp_tokens(const velo_c_token_t *stream, velo_c_translation_ctx_t *ctx) {

    velo_c_parse_mode_t mode = VELO_C_PARSE_MODE_NEWLINE;
    velo_mem_vset_len(ctx->macro_use_stack, 0);
    while(stream->type != VELO_C_TOK_EOF) {
        switch(stream->type) {

            //set the state to newline if on a newline
            case VELO_C_TOK_NEWLINE: {
                if(mode != VELO_C_PARSE_MODE_MACRO_AFTER) {
                    velo_mem_vpush(ctx->processed_tokens, *stream);
                }
                mode = VELO_C_PARSE_MODE_NEWLINE;
                stream++;
                break;
            }

            //spaces does not affect the mode
            case VELO_C_TOK_SPACE: {
                velo_mem_vpush(ctx->processed_tokens, *stream);
                stream++;
                break;
            }

            case VELO_C_TOK_HASH: {

                //set the mode to macro, only if the mode is currently
                //set to newline.
                if(mode == VELO_C_PARSE_MODE_NEWLINE) {
                    mode = VELO_C_PARSE_MODE_MACRO;
                } else {
                    velo_mem_vpush(ctx->processed_tokens, *stream);
                }
                stream++;
                break;
            }

            case VELO_C_TOK_IDENTIFIER: {

                //if we are in macro mode, we need to check
                //the identifier against the preprocessing
                //directives to see if one matches
                if(mode == VELO_C_PARSE_MODE_MACRO) {
                    const velo_c_token_t *new_stream = parse_pp_directive(stream, ctx);

                    //check if we actually consumed anything, if not,
                    //we most likely hit an invalid directive. at that
                    //point, we fast forward to the next newline
                    if(new_stream == stream) {
                        stream = velo_c_tok_stream_next_line(stream);
                        mode = VELO_C_PARSE_MODE_NORMAL;
                    } else {
                        stream = new_stream;
                        mode = VELO_C_PARSE_MODE_MACRO_AFTER;
                    }
                    break;
                }

                //if it isnt a macro, it is a normal identifier, which can be replaced
                //by a defined macro
                velo_mem_vset_len(ctx->macro_use_stack, 0);
                if(pp_replace_identifier(stream, stream, 0, ctx)) {
                    stream++;
                    break;
                }
                
                //otherwise, let it fall through because it
                //should act as any other remaining token type
            }
            default: {

                /*
                    altough if the mode is "MACRO_AFTER", we have trailing tokens behind the
                    directive, which "should" produce a warning, or at least gcc and clang
                    does. the idea is that the macro parser should stop just at the newline,
                    which makes this while loop reset the mode when it goes into the
                    VELO_C_TOK_NEWLINE case. that means that if all tokens were consumed, we
                    shouldnt get here.
                    
                    this also means that we actually need to fast forward to the next newline
                 */
                if(mode == VELO_C_PARSE_MODE_MACRO_AFTER) {
                    velo_log_token_warn(stream, VELO_DIAG_CODE_C_EXTRA_TOKS_AFTER_PP_DIRECTIVE);
                    stream = velo_c_tok_stream_next_line(stream);
                    mode = VELO_C_PARSE_MODE_NORMAL;
                    break;
                }
                
                mode = VELO_C_PARSE_MODE_NORMAL;
                velo_mem_vpush(ctx->processed_tokens, *stream);
                stream++;
                break;
            }
        }
    }
    
    return 1;
}

int32_t velo_c_preprocess(const char *filename, const velo_c_token_t *in, velo_c_translation_ctx_t *ctx) {
    
    if(!parse_pp_tokens(in, ctx)) {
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
