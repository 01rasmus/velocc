#include <stdlib.h>
#include "common/arr.h"
#include "common/str.h"
#include "common/log.h"
#include "token.h"
#include "compiler.h"

int32_t velo_compile(const char* filename) {
    int32_t res = 1;
    velo_token_t* tokens = NULL;
    char* content = NULL;

    //load file
    const char* err = NULL;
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
    tokens = velo_token_parse(filename, content);
    if(!tokens) {
        res = 0;
        goto cleanup;
    }

cleanup:
    free(content);
    velo_arr_free(tokens);
    return res;
}