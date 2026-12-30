#include <stdio.h>
#include <time.h>
#include <errno.h>
#include "common/mem/mem.h"
#include "common/diagnostics/codes.h"
#include "common/diagnostics/log.h"
#include "compiler/target/file.h"
#include "compiler/ir/module.h"
#include "preprocess.h"
#include "converter.h"
#include "token.h"
#include "c.h"

#define ADD_BUILTIN_DYN_MACRO(NAME, FUNC)  \
    velo_mem_vins(ctx.macros, &((velo_c_macro_t){.name = (NAME), .name_len = strlen((NAME)), .replace_func = (FUNC)}), velo_c_macro_cmpr)
    
const velo_c_token_t builtin_macro_line(const velo_c_token_t *root_tok, velo_mem_ctx_t *translation_unit_mem_ctx) {
    size_t len = snprintf(NULL, 0, "%zu", root_tok->line) + 1;
    char *str = velo_mem_valloc(translation_unit_mem_ctx, len);
    snprintf(str, len, "%zu", root_tok->line);
    
    return (velo_c_token_t){
        .line = root_tok->line,
        .col = root_tok->col,
        .file = root_tok->file,
        .type = VELO_C_TOK_PP_NUMBER,
        .str = str,
        .str_len = len - 1,
    };
}

const velo_c_token_t builtin_macro_file(const velo_c_token_t *root_tok, velo_mem_ctx_t *translation_unit_mem_ctx) {
    size_t len = snprintf(NULL, 0, "\"%s\"", root_tok->file) + 1;
    char *str = velo_mem_valloc(translation_unit_mem_ctx, len);
    snprintf(str, len, "\"%s\"", root_tok->file);
    
    return (velo_c_token_t){
        .line = root_tok->line,
        .col = root_tok->col,
        .file = root_tok->file,
        .type = VELO_C_TOK_STRING,
        .str = str,
        .str_len = len - 1,
    };
}

#define ADD_BUILTIN_MACRO(NAME, TYPE, CONST_STRING) \
    velo_mem_vins(ctx.macros, &((velo_c_macro_t){ \
        .name = (NAME), \
        .name_len = strlen((NAME)), \
        .replacement_list = (const velo_c_token_t []){(const velo_c_token_t){ \
            .type = (TYPE), \
            .str = (CONST_STRING), \
            .str_len = strlen((CONST_STRING)) \
        }}, \
        .replacement_count = 1, \
    }), velo_c_macro_cmpr)

int32_t velo_c_macro_cmpr(const void *a, const void *b) {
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
    
velo_ir_module_t *velo_c_compile(const char *filename, velo_args_t *args, velo_measurements_t *measurements) {
    velo_ir_module_t *module = NULL;
    velo_c_translation_ctx_t ctx;
    ctx.res = 1;
    ctx.mem_ctx = velo_mem_ctx_new();
    ctx.processed_tokens = velo_mem_valloc(ctx.mem_ctx, sizeof(velo_c_token_t));
    ctx.cond_directive_stack = velo_mem_valloc(ctx.mem_ctx, sizeof(velo_c_token_t));
    ctx.macros = velo_mem_valloc(ctx.mem_ctx, sizeof(velo_c_macro_t));
    ctx.macro_use_stack = velo_mem_valloc(ctx.mem_ctx, sizeof(ptrdiff_t));

    //tokenize the contents
    velo_target_file_t file = velo_target_read_file(filename, strlen(filename), "", VELO_FOPEN_TYPE_ROOT, NULL, ctx.mem_ctx);
    if(!file.contents || !file.path) {
        velo_log_err(VELO_DIAG_CODE_FILE_IO_ERROR, "unable to open '%s': %s", filename, strerror(errno));
        ctx.res = 0;
        goto cleanup;
    }
    velo_c_token_t *tokens = velo_c_tokenize(file.path, file.contents, ctx.mem_ctx);
    if(!tokens) {
        goto cleanup;
    }
    
    //figure out date and time.
    //should follow the exact same convention
    //as the built in C `asctime` function
    char builtin_time[11] = "\"00:00:00\"";
    char builtin_date[14] = "\"Jan  1 1970\"";
    time_t t = time(NULL);
    struct tm *lt = NULL;
    if(t != (time_t)-1 && (lt = localtime(&t))) {
        const char *months[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
        snprintf(builtin_time, sizeof(builtin_time), "\"%.2d:%.2d:%.2d\"", lt->tm_hour, lt->tm_min, lt->tm_sec);
        snprintf(builtin_date, sizeof(builtin_date), "\"%s %2d %4d\"", months[lt->tm_mon], lt->tm_mday, lt->tm_year + 1900);
    }
    
    //add c predefined macros (see section 6.10.8)
    ADD_BUILTIN_DYN_MACRO("__FILE__", builtin_macro_file);
    ADD_BUILTIN_DYN_MACRO("__LINE__", builtin_macro_line);
    ADD_BUILTIN_MACRO("__TIME__", VELO_C_TOK_STRING, builtin_time);
    ADD_BUILTIN_MACRO("__DATE__", VELO_C_TOK_STRING, builtin_date);
    ADD_BUILTIN_MACRO("__STDC_VERSION__", VELO_C_TOK_PP_NUMBER, "201710L");
    ADD_BUILTIN_MACRO("__STDC_HOSTED__", VELO_C_TOK_PP_NUMBER, "0");
    ADD_BUILTIN_MACRO("__STDC__", VELO_C_TOK_PP_NUMBER, "1");
    ADD_BUILTIN_MACRO("__STDC_NO_ATOMICS__", VELO_C_TOK_PP_NUMBER, "1");
    ADD_BUILTIN_MACRO("__STDC_NO_COMPLEX__", VELO_C_TOK_PP_NUMBER, "1");
    ADD_BUILTIN_MACRO("__STDC_NO_THREADS__", VELO_C_TOK_PP_NUMBER, "1");
    ADD_BUILTIN_MACRO("__STDC_NO_VLA__", VELO_C_TOK_PP_NUMBER, "1");

    //add velocc macros
    ADD_BUILTIN_MACRO("__VELOCC__", VELO_C_TOK_PP_NUMBER, "1");

    //preprocess the tokens
    if(!velo_c_preprocess(filename, tokens, &ctx)) {
        goto cleanup;
    }
    
    //convert the tokens
    tokens = velo_c_convert_tokens(filename, ctx.processed_tokens, ctx.mem_ctx);
    if(!tokens) {
        goto cleanup;
    }
    
    //dummy module
    module = velo_ir_module_new();
    if(!module) {
        velo_log_err(VELO_DIAG_CODE_NULL_IR_MODULE, "failed to create ir");
        goto cleanup;
    }
    
cleanup:
    velo_mem_free(ctx.mem_ctx);
    return module;
}
