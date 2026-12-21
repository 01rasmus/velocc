#include <stdlib.h>
#include <string.h>
#include "common/log.h"
#include "option.h"
#include "args.h"

velo_arg_option_t *velo_arg_options_init(velo_args_t *out_args, size_t *out_option_count) {
    velo_arg_option_t options[] = {
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_GENERAL, "--help", "print this information.", out_args->help),
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_GENERAL, "--version", "print the compiler version.", out_args->version),
        VELO_ARG_OPT_PARAM_FLAG(VELO_ARG_OPT_GRP_GENERAL, "--rawr", "create a new entry point source file.", "language", out_args->rawr),
        
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_COMPILATION, "--emit-llvm-ir", "compile the source into LLVM IR.", out_args->emit_llvm_ir),
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_COMPILATION, "-S", "compile the source into assembly.", out_args->emit_assembly),
        
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_TARGET, "--list-targets", "print a list of all available target triples.", out_args->list_targets),
        VELO_ARG_OPT_PARAM_FLAG(VELO_ARG_OPT_GRP_TARGET, "--target", "specify which target to compile for.", "target-triple", out_args->target),
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_TARGET, "--host-target", "print the triple of the host system.", out_args->host_target),
        
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_DIAGNOSTICS, "--timings", "print timing information at the end of the compilation.", out_args->measure_timings),
    };
    velo_arg_option_t *options_copy = malloc(sizeof(options));
    if(!options_copy) {
        return NULL;
    }
    memcpy(options_copy, options, sizeof(options));
    *out_option_count = sizeof(options) / sizeof(*options);
    return options_copy;
}

int32_t velo_arg_option_parse(velo_arg_option_t *options, size_t option_count, char **rem_argv, int32_t rem_argc) {

    for(size_t i = 0; i < option_count; i++) {
        velo_arg_option_t *option = &options[i];
        if(strcmp(rem_argv[0], option->command) == 0) {
            switch(option->type) {
                case VELO_ARG_OPTION_FLAG: {
                    *(option->flag.flag_dst) = 1;
                    return 1;
                }
                case VELO_ARG_OPTION_PARAM_FLAG: {
                    if(rem_argc < 2) {
                        velo_log_err("the command line option '%s' was invalid because '<%s>' was not provided\n", option->command, option->param_flag.param_name);
                        return -1;
                    }
                    *(option->param_flag.param_dst) = rem_argv[1];
                    return 2;
                }
                default:
                    return 0;
            }
        }
    }

    return 0;
}
