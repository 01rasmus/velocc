#include "compiler/target/target.h"
#include "compiler/compiler.h"
#include "common/arr.h"
#include "common/log.h"
#include "common/res.h"
#include "common/time.h"
#include "cli/args.h"
#include "cli/rawr.h"

int main(int argc, char **argv) {

    //setup
    velo_exit_code_t res = VELO_EXIT_OK;
    velo_args_t args = velo_args_init();
    velo_timings_t timings = {0};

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
            velo_log_err("the target '%s' does not exist\n", args.target);
            res = VELO_EXIT_ERR_ARGS;
            goto done;
        }
    }
    if(!target) {
        velo_log_err("can not compile into host target '" VELO_HOST_TRIPLE "'\n");
        res = VELO_EXIT_ERR_ARGS;
        goto done;
    }

    if(args.host_target) {
        fprintf(stdout, "%s\n", target->triple_identifier);
        goto done;
    }

    //check if there were any files
    if(velo_arr_len(args.files) == 0) {
        velo_log_err("no input files\n");
        res = VELO_EXIT_ERR_ARGS;
        goto done;
    }

    //compile each file
    for(size_t i = 0; i < velo_arr_len(args.files); i++) {
        if(!velo_compile(args.files[i], target, &args, &timings)) {
            res = VELO_EXIT_ERR_COMPILE;
        }
    }

    //return instantly if compilation failed on any of the files
    if(res != VELO_EXIT_OK) {
        goto done;
    }

    if(args.measure_timings) {
        velo_log_debug("timings:\n");
        velo_log_debug("  file load\t\t%f ms\n", timings.file_load);
        velo_log_debug("  tokenization\t\t%f ms\n", timings.tokenization);
        velo_log_debug("  ir construction\t%f ms\n", timings.ir_construction);
        velo_log_debug("  ir liveness\t\t%f ms\n", timings.ir_liveness);
        velo_log_debug("  register alloc\t\t%f ms\n", timings.register_alloc);
        velo_log_debug("  target emission\t%f ms\n", timings.target_emission);
        velo_log_debug("  -----------------------------------\n");
        velo_log_debug("  total\t\t\t%f ms\n", velo_timings_total(timings));
    }

    //cleanup and return
done:
    velo_args_deinit(&args);
    return res;
}
