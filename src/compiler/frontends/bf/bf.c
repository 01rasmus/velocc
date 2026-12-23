#include <inttypes.h>
#include "common/arr.h"
#include "cli/args.h"
#include "common/measure.h"
#include "validate.h"
#include "token.h"
#include "emit.h"
#include "bf.h"

velo_ir_module_t *velo_bf_compile(const char *filename, const char *content, velo_args_t *args, velo_measurements_t *measurements) {
    velo_bf_token_t *tokens = NULL;
    velo_ir_module_t *module = NULL;

    //tokenize the contents
    velo_measure_start(measurements, VELO_MEASUREMENT_TOKENIZATION);
    tokens = velo_bf_tokenize(filename, content);
    if(!tokens) {
        goto cleanup;
    }

    //validate the tokens
    if(!velo_bf_validate_tokens(tokens)) {
        goto cleanup;
    }
    velo_measure_stop(measurements, VELO_MEASUREMENT_TOKENIZATION);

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
    velo_measure_start(measurements, VELO_MEASUREMENT_IR_CONSTRUCTION);
    module = velo_bf_emit_ir(tokens, entry, tape_len);
    velo_measure_stop(measurements, VELO_MEASUREMENT_IR_CONSTRUCTION);

cleanup:
    velo_arr_free(tokens);
    return module;
}
