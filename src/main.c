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

    //super important rawr command
    if(args.rawr) {
        res = velo_rawr();
        goto done;
    }

    //show help
    if(args.help) {
        velo_args_show_help(stdout);
        goto done;
    }

    //check if there were any files
    if(velo_arr_len(args.files) == 0) {
        velo_log_err("no input files\n");
        res = VELO_EXIT_ERR_ARGS;
        goto done;
    }

    //compile each file
    int32_t passed_tokenization = 1;
    for(size_t i = 0; i < velo_arr_len(args.files); i++) {
        velo_exit_code_t code = velo_compile(args.files[i].path, args.files[i].content);
        if(code != VELO_EXIT_OK) {
            passed_tokenization = 0;
            res = code;
        }
    }

    //return if tokenization failed on any of the files
    if(!passed_tokenization) {
        res = VELO_EXIT_ERR_TOKEN;
        goto done;
    }

    //cleanup and return
done:
    velo_args_deinit(&args);
    return res;
}