#include <string.h>
#include "common/log.h"
#include "common/vec.h"
#include "args.h"

velo_args_t velo_args_init() {
    return (velo_args_t){
        .rawr = 0,
        .help = 0,
        .files = NULL,
    };
}

int32_t velo_args_show_help(FILE* stream) {
    return fprintf(stream, "velocc - a hobby compiler for an ancient programming language\n\nusage: velocc [options] file...\n") ? 1 : 0;
}

int32_t velo_args_parse(velo_args_t* args, int argc, char** argv) {

    for(int i = 1; i < argc; i++) {
        char* arg = argv[i];

        if(strcmp(arg, "--rawr") == 0) {
            args->rawr = 1;
            continue;
        }

        if(strcmp(arg, "--help") == 0) {
            args->help = 1;
            continue;
        }

        //check if the argument starts with "-" or "--", then it's an unknown option
        if(arg[0] == '-' || (arg[0] == '-' && arg[1] == '-')) {
            velo_log_err("the command line option \"%s\" could not be recognized\n", arg);
            return 0;
        }

        //it was a source file
        if(!velo_arr_push(args->files, arg)) {
            velo_log_err("ran out of memory trying to parse command line arguments\n");
            return 0;
        }
    }

    return 1;
}

void velo_args_deinit(velo_args_t* args) {
    velo_arr_free(args->files);
}