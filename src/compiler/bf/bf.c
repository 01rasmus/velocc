#include "common/arr.h"
#include "common/log.h"
#include "validate.h"
#include "token.h"
#include "bf.h"

int32_t velo_bf_compile(const char *filename, const char *content) {
    int32_t res = 1;
    velo_bf_token_t *tokens = NULL;

    //tokenize the contents
    tokens = velo_bf_tokenize(filename, content);
    if(!tokens) {
        res = 0;
        goto cleanup;
    }

    //validate the tokens
    if(!velo_bf_validate_tokens(tokens)) {
        res = 0;
        goto cleanup;
    }

cleanup:
    velo_arr_free(tokens);
    return res;
}