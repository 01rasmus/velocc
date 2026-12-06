#include "common/arr.h"
#include "common/log.h"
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

    for(size_t i = 0; i < velo_arr_len(tokens); i++) {
        velo_log_tok(&tokens[i]);
    }

cleanup:
    velo_arr_free(tokens);
    return res;
}