#include <string.h>
#include "common/arr.h"
#include "common/log.h"
#include "rawr.h"
#include "args.h"

#ifndef VELO_GIT_COMMIT
#define VELO_GIT_COMMIT "unknown"
#endif

static const char *repo_link = "https://github.com/01rasmus/velocc";

velo_args_t velo_args_init() {
    return (velo_args_t){0};
}

int32_t velo_args_show_help(FILE *stream, const char *bin) {
    return fprintf(stream, "velocc - a hobby compiler collection\n\nusage: %s [options] file...\n", bin) ? 1 : 0;
}

int32_t velo_args_show_version(FILE *stream) {
    return fprintf(stream, "velocc %s (%s, %s)\n%s\n\n", VELO_VERSION, VELO_GIT_COMMIT, __DATE__, repo_link) && velo_print_velo(40, stream);
}

int32_t velo_args_parse(velo_args_t *args, int argc, char **argv) {

    for(int i = 1; i < argc; i++) {
        char *arg = argv[i];
        char *next = (i+1) < argc ? argv[i+1] : NULL;

        if(strcmp(arg, "--rawr") == 0) {
            args->rawr = 1;

            if(!next) {
                velo_log_err("'--rawr' needs a type argument\n");
                goto err;
            }
            args->rawr_type = next;
            i++;
            continue;
        }

        const char *target_prefix = "--target=";
        if(strncmp(arg, target_prefix, strlen(target_prefix)) == 0) {
            args->target = arg + strlen(target_prefix);
            continue;
        }

        if(strcmp(arg, "--list-targets") == 0) {
            args->list_targets = 1;
            continue;
        }

        if(strcmp(arg, "--help") == 0) {
            args->help = 1;
            continue;
        }

        if(strcmp(arg, "--version") == 0) {
            args->version = 1;
            continue;
        }

        if(strcmp(arg, "-S") == 0) {
            args->emit_assembly = 1;
            continue;
        }

        if(strcmp(arg, "--emit-llvm-ir") == 0){
            args->emit_llvm_ir = 1;
            continue;
        }

        if(strcmp(arg, "--timings") == 0) {
            args->measure_timings = 1;
            continue;
        }

        //check if the argument starts with "-" or "--", then it's an unknown option
        if(arg[0] == '-' || (arg[0] == '-' && arg[1] == '-')) {
            velo_log_err("the command line option \"%s\" could not be recognized\n", arg);
            goto err;
        }

        if(!velo_arr_push(args->files, arg)) {
            velo_log_err("out of memory trying to parse command line arguments\n");
            goto err;
        }
    }

    return 1;
err:
    velo_args_deinit(args);
    return 0;
}

void velo_args_deinit(velo_args_t *args) {
    velo_arr_free(args->files);

    //reset
    *args = (velo_args_t){0};
}
