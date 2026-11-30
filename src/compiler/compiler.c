#include "common/arr.h"
#include "token.h"
#include "compiler.h"

int32_t velo_compile(const char* filename, const char* content) {
    int32_t res = 1;
    velo_token_t* tokens = NULL;

    tokens = velo_token_parse(filename, content);
    if(!tokens) {
        res = 0;
        goto cleanup;
    }

cleanup:
    velo_arr_free(tokens);
    return res;
}