#include "common/arr.h"
#include "common/diagnostic.h"
#include "common/log.h"
#include "compiler/ir/module.h"
#include "converter.h"
#include "token.h"
#include "c.h"

velo_ir_module_t *velo_c_compile(const char *filename, const char *content, velo_args_t *args, velo_measurements_t *measurements) {
    velo_c_token_t *tokens = NULL;
    velo_ir_module_t *module = NULL;

    //tokenize the contents
    tokens = velo_c_tokenize(filename, content);
    if(!tokens) {
        goto cleanup;
    }

    //convert the tokens
    velo_c_token_t *converted_tokens = velo_c_convert_tokens(filename, tokens);
    if(!converted_tokens) {
        goto cleanup;
    }
    velo_arr_free(tokens);
    tokens = converted_tokens;

    //dummy module
    module = velo_ir_module_new();
    if(!module) {
        velo_log_err(VELO_DIAG_CODE_NULL_IR_MODULE, "failed to create ir");
        goto cleanup;
    }

    
cleanup:
    velo_arr_free(tokens);
    return module;
}
