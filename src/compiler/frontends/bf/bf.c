#include <inttypes.h>
#include <string.h>
#include <errno.h>
#include "common/diagnostics/log.h"
#include "common/mem/mem.h"
#include "compiler/target/file.h"
#include "cli/args.h"
#include "validate.h"
#include "token.h"
#include "emit.h"
#include "bf.h"

velo_ir_module_t *velo_bf_compile(const char *filename, velo_args_t *args, velo_measurements_t *measurements) {
    velo_mem_ctx_t *translation_unit_mem = velo_mem_ctx_new();
    velo_ir_module_t *module = NULL;
    
    velo_target_file_t file = velo_target_read_file(filename, strlen(filename), "", VELO_FOPEN_TYPE_ROOT, NULL, translation_unit_mem);
    if(!file.contents || !file.path) {
        velo_log_err(VELO_DIAG_CODE_FILE_IO_ERROR, "unable to open '%s': %s", filename, strerror(errno));
        goto cleanup;
    }
    
    //tokenize the contents
    velo_measure_start(measurements, VELO_MEASUREMENT_TOKENIZATION);
    velo_bf_token_t *tokens = velo_bf_tokenize(file.path, file.contents, translation_unit_mem);
    if(!tokens) {
        goto cleanup;
    }

    //validate the tokens
    if(!velo_bf_validate_tokens(tokens, translation_unit_mem)) {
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
    module = velo_bf_emit_ir(tokens, entry, tape_len, translation_unit_mem);
    velo_measure_stop(measurements, VELO_MEASUREMENT_IR_CONSTRUCTION);

cleanup:
    velo_mem_free(translation_unit_mem);
    return module;
}
