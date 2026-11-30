#include "common/arr.h"
#include "token.h"
#include "compiler.h"

velo_exit_code_t velo_compile(const char* filename, const char* content) {
    velo_exit_code_t res = VELO_EXIT_OK;
    velo_token_t* tokens = NULL;

    tokens = velo_token_parse(filename, content);
    if(!tokens) {
        res = VELO_EXIT_ERR_TOKEN;
        goto cleanup;
    }

cleanup:
    velo_arr_free(tokens);
    return res;
}