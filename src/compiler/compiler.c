#include <stdlib.h>
#include "common/arr.h"
#include "common/str.h"
#include "common/log.h"
#include "converter.h"
#include "token.h"
#include "compiler.h"

int32_t velo_compile(const char *filename) {
    int32_t res = 1;
    velo_token_t *tokens = NULL;
    char *content = NULL;

    //load file
    const char *err = NULL;
    content = velo_str_from_file(filename, &err);
    if(!content) {
        res = 0;
        if(err) {
            velo_log_err("could not open \"%s\": %s\n", filename, err);
        } else {
            velo_log_err("could not open \"%s\"\n", filename);
        }
        goto cleanup;
    }

    //tokenize the contents
    tokens = velo_tokenize(filename, content);
    if(!tokens) {
        res = 0;
        goto cleanup;
    }

    //convert the tokens
    velo_token_t *converted_tokens = velo_convert_tokens(filename, tokens);
    if(!converted_tokens) {
        res = 0;
        goto cleanup;
    }
    velo_arr_free(tokens);
    tokens = converted_tokens;

cleanup:
    free(content);
    velo_arr_free(tokens);
    return res;
}