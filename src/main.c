#include "common/diagnostics/measure.h"
#include "common/diagnostics/codes.h"
#include "common/diagnostics/log.h"
#include "compiler/target/target.h"
#include "common/mem/mem.h"
#include "compiler/compiler.h"
#include "cli/args.h"
#include "cli/rawr.h"

int main(int argc, char **argv) {

    //setup
    velo_mem_ctx_t *global_mem_ctx = velo_mem_ctx_new();
    velo_exit_code_t res = VELO_EXIT_OK;
    velo_args_t args = velo_args_init(global_mem_ctx);
    velo_measurements_t measurements = {0};

    //parse arguments
    if(!velo_args_parse(&args, argc, argv)) {
        res = VELO_EXIT_ERR_ARGS;
        goto done;
    }
    
    //evaluate the command line arguments.
    //it might run some commands like '--help' or, '--version',
    //and at that point we want to quite early
    int32_t arg_eval_res = velo_args_evaluate_args(&args);
    if(arg_eval_res > 0) {
        goto done;
    } else if(arg_eval_res < 0) {
        velo_log_err(VELO_DIAG_CODE_FILE_IO_ERROR, "failed to write to 'stdout'");
        res = VELO_EXIT_ERR_IO;
        goto done;
    }

    //set log options
    velo_log_set_options(&args);

    //try to find the specified target, otherwise, fallback to the host's
    const velo_target_t *target = velo_target_host();
    if(args.target) {
        target = velo_target_find(args.target);
        if(!target) {
            velo_log_err(VELO_DIAG_CODE_UNKNOWN_TARGET_TRIPLE, "the target '%s' does not exist", args.target);
            res = VELO_EXIT_ERR_ARGS;
            goto done;
        }
    }
    if(!target) {
        velo_log_err(VELO_DIAG_CODE_CAN_NOT_COMPILE_TO_TARGET_TRIPLE, "can not compile into host target '" VELO_HOST_TRIPLE "'");
        res = VELO_EXIT_ERR_ARGS;
        goto done;
    }
    
    //super important rawr command
    if(args.rawr) {
        if(!velo_rawr(args.rawr)) {
            res = VELO_EXIT_ERR_IO;
        }
        goto done;
    }

    //check if there were any files
    if(velo_mem_vlen(args.files) == 0) {
        velo_log_err(VELO_DIAG_CODE_NO_INPUT_FILES, "no input files");
        res = VELO_EXIT_ERR_ARGS;
        goto done;
    }

    //compile each file
    for(size_t i = 0; i < velo_mem_vlen(args.files); i++) {
        if(!velo_compile(args.files[i], target, &args, &measurements)) {
            res = VELO_EXIT_ERR_COMPILE;
        }
    }

    //return instantly if compilation failed on any of the files
    if(res != VELO_EXIT_OK) {
        goto done;
    }

    if(args.print_measurements && velo_log_get_format() == VELO_LOG_FORMAT_DEFAULT) {
        velo_measurements_print(&measurements);
    } else if(args.print_measurements) {
        velo_log_warn(VELO_DIAG_CODE_UNSUPPORTED_MEASUREMENT_OUTPUT_FOR_LOG_FORMAT, "can not print measurements if the log format isn't set to 'normal'");
    }

done:
    if(res != VELO_EXIT_OK && velo_log_get_format() == VELO_LOG_FORMAT_DEFAULT) {
        fprintf(stderr, VELO_BOLD "compilation terminated.\n" VELO_RESET);
    }
    velo_mem_free(global_mem_ctx);
    return res;
}
