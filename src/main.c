#include "common/diagnostic.h"
#include "compiler/target/target.h"
#include "compiler/compiler.h"
#include "common/measure.h"
#include "common/arr.h"
#include "common/log.h"
#include "common/res.h"
#include "cli/args.h"
#include "cli/rawr.h"

int main(int argc, char **argv) {

    //setup
    velo_exit_code_t res = VELO_EXIT_OK;
    velo_args_t args = velo_args_init();
    velo_measurements_t measurements = {0};

    //parse arguments
    if(!velo_args_parse(&args, argc, argv)) {
        res = VELO_EXIT_ERR_ARGS;
        goto done;
    }

    //the help command was issued, it is printed inside the parse function so just exit
    if(args.help) {
        goto done;
    }

    //show version
    if(args.version) {
        velo_args_show_version(stdout);
        goto done;
    }

    //set log options
    velo_log_set_show_codes(args.print_diagnostic_codes);
    if(!velo_log_set_format_from_str(args.diagnostic_format)) {
        res = VELO_EXIT_ERR_ARGS;
        goto done;
    }
    
    //list targets
    if(args.list_targets) {
        fprintf(stdout, VELO_BOLD "velocc: " VELO_RESET "the following targets are available:\n");
        for(size_t i = 0; i < VELO_TRIPLE_COUNT; i++) {
            fprintf(stdout, "\t%s\n", velo_triplets[i]->triple_identifier);
        }
        goto done;
    }

    //super important rawr command
    if(args.rawr) {
        if(!velo_rawr(args.rawr)) {
            res = VELO_EXIT_ERR_IO;
        }
        goto done;
    }
    
    //check the target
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

    if(args.host_target) {
        fprintf(stdout, "%s\n", target->triple_identifier);
        goto done;
    }

    //check if there were any files
    if(velo_arr_len(args.files) == 0) {
        velo_log_err(VELO_DIAG_CODE_NO_INPUT_FILES, "no input files");
        res = VELO_EXIT_ERR_ARGS;
        goto done;
    }

    //compile each file
    for(size_t i = 0; i < velo_arr_len(args.files); i++) {
        if(!velo_compile(args.files[i], target, &args, &measurements)) {
            res = VELO_EXIT_ERR_COMPILE;
        }
    }

    //return instantly if compilation failed on any of the files
    if(res != VELO_EXIT_OK) {
        goto done;
    }

    if(args.print_measurements && velo_log_get_format() == VELO_LOG_FORMAT_NORMAL) {
        velo_measurements_print(&measurements);
    } else if(args.print_measurements) {
        velo_log_warn(VELO_DIAG_CODE_UNSUPPORTED_MEASUREMENT_OUTPUT_FOR_LOG_FORMAT, "can not print measurements if the log format isn't set to 'normal'");
    }

    //cleanup and return
done:
    velo_args_deinit(&args);
    return res;
}
