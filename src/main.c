#include "compiler/compiler.h"
#include "common/arr.h"
#include "common/log.h"
#include "common/res.h"
#include "cli/args.h"
#include "cli/rawr.h"

int main(int argc, char** argv) {

    //setup
    velo_exit_code_t res = VELO_EXIT_OK;

    //parse arguments
    velo_args_t args = velo_args_init();
    if(!velo_args_parse(&args, argc, argv)) {
        res = VELO_EXIT_ERR_ARGS;
        goto done;
    }

    //show help
    if(args.help) {
        velo_args_show_help(stdout);
        goto done;
    }

    //super important rawr command
    if(args.rawr) {
        if(!velo_rawr()) {
            res = VELO_EXIT_ERR_IO;
        }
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
        if(!velo_compile(args.files[i].path, args.files[i].content)) {
            res = VELO_EXIT_ERR_COMPILE;
        }
    }

    //return instantly if compilation failed on any of the files
    if(res != VELO_EXIT_OK) {
        goto done;
    }

    //cleanup and return
done:
    velo_args_deinit(&args);
    return res;
}