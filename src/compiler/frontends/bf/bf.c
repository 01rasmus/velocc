#include <inttypes.h>
#include "common/arr.h"
#include "common/time.h"
#include "cli/args.h"
#include "validate.h"
#include "token.h"
#include "emit.h"
#include "bf.h"

velo_ir_module_t *velo_bf_compile(const char *filename, const char *content, velo_args_t *args, velo_timings_t *timings) {
    velo_bf_token_t *tokens = NULL;
    velo_ir_module_t *module = NULL;

    //tokenize the contents
    double start = velo_time_now_ms();
    tokens = velo_bf_tokenize(filename, content);
    if(!tokens) {
        goto cleanup;
    }

    //validate the tokens
    if(!velo_bf_validate_tokens(tokens)) {
        goto cleanup;
    }
    timings->tokenization += velo_time_now_ms() - start;

    //options
    const char *entry = args->bf_entry_name;
    if(!entry) {
        entry = "main";
    }
    int64_t tape_len = args->bf_tape_len;
    if(tape_len == 0) {
        tape_len = 30000;
    }
    
    //emit ir
    start = velo_time_now_ms();
    module = velo_bf_emit_ir(tokens, entry, tape_len);
    timings->ir_construction += velo_time_now_ms() - start;

cleanup:
    velo_arr_free(tokens);
    return module;
}
