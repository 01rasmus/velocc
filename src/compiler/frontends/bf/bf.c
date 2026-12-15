#include <inttypes.h>
#include "common/arr.h"
#include "validate.h"
#include "token.h"
#include "emit.h"
#include "bf.h"

velo_ir_module_t *velo_bf_compile(const char *filename, const char *content) {
    velo_bf_token_t *tokens = NULL;
    velo_ir_module_t *module = NULL;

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
    module = velo_bf_emit_ir(tokens, "main", 32768);

cleanup:
    velo_arr_free(tokens);
    return module;
}
