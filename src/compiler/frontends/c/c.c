#include "common/mem/mem.h"
#include "common/diagnostics/codes.h"
#include "common/diagnostics/log.h"
#include "compiler/target/file.h"
#include "compiler/ir/module.h"
#include "preprocess.h"
#include "converter.h"
#include "token.h"
#include "c.h"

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
        ctx.res = 0;
        goto cleanup;
    }
    velo_c_token_t *tokens = velo_c_tokenize(file.path, file.contents, ctx.mem_ctx);
    if(!tokens) {
        goto cleanup;
    }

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
