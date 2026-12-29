#include <stdlib.h>
#include <string.h>
#include "common/diagnostics/codes.h"
#include "common/diagnostics/log.h"
#include "common/text/str.h"
#include "option.h"
#include "args.h"

static const velo_arg_option_enum_value_t _diag_frmt_values[] = {
    VELO_ARG_OPT_INT_ENUM_VALUE("default", "print diagnostic normally with details and colors.", VELO_LOG_FORMAT_DEFAULT),
    VELO_ARG_OPT_INT_ENUM_VALUE("code", "print at least the severity and the error code identifier. token errors also print line and column.", VELO_LOG_FORMAT_CODE),
};

velo_arg_option_t *velo_arg_options_init(velo_args_t *out_args, size_t *out_option_count) {
    velo_arg_option_t options[] = {

        /* general options */
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_GENERAL, "--help", "print this information.", out_args->help),
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_GENERAL, "--version", "print the compiler version.", out_args->version),
        VELO_ARG_OPT_STR_FLAG(VELO_ARG_OPT_GRP_GENERAL, "--rawr", "create a new entry point source file.", "language", out_args->rawr),

        /* brainfuck specific options */
        VELO_ARG_OPT_STR_FLAG(VELO_ARG_OPT_GRP_BRAINFUCK, "--bf-entry-name", "specify the name of the entry of the brainfuck program. defaults to 'main'.", "name", out_args->bf_entry_name),
        VELO_ARG_OPT_INT_FLAG(VELO_ARG_OPT_GRP_BRAINFUCK, "--bf-tape-len", "specify the length of the tape in bytes. defaults to '30000'.", "size", out_args->bf_tape_len),

        /* compilation options */
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_COMPILATION, "--emit-llvm-ir", "compile the source into LLVM IR.", out_args->emit_llvm_ir),
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_COMPILATION, "-S", "compile the source into assembly.", out_args->emit_assembly),

        /* target options */
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_TARGET, "--list-targets", "print a list of all available target triples.", out_args->list_targets),
        VELO_ARG_OPT_STR_FLAG(VELO_ARG_OPT_GRP_TARGET, "--target", "specify which target to compile for.", "target-triple", out_args->target),
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_TARGET, "--host-target", "print the triple of the host system.", out_args->host_target),

        /* diagnostic options */
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_DIAGNOSTICS, "--print-measurements", "print time measurement information at the end of the compilation.", out_args->print_measurements),
        VELO_ARG_OPT_FLAG(VELO_ARG_OPT_GRP_DIAGNOSTICS, "--print-diagnostic-codes", "print diagnostic codes.", out_args->print_diagnostic_codes),
        VELO_ARG_OPT_INT_ENUM_FLAG(VELO_ARG_OPT_GRP_DIAGNOSTICS, "--diagnostic-format", "specify the format of the diagnostic outputs, like errors and warnings.", _diag_frmt_values, out_args->diagnostic_format),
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
                case VELO_ARG_OPTION_STR_FLAG: {
                    if(rem_argc < 2) {
                        velo_log_err(VELO_DIAG_CODE_MALFORMED_COMMAND_LINE_OPTION, "the command line option '%s' was invalid because '<%s>' was not provided", option->command, option->str_flag.param_name);
                        return -1;
                    }
                    *(option->str_flag.param_dst) = rem_argv[1];
                    return 2;
                }
                case VELO_ARG_OPTION_INT_FLAG: {
                    if(rem_argc < 2) {
                        velo_log_err(VELO_DIAG_CODE_MALFORMED_COMMAND_LINE_OPTION, "the command line option '%s' was invalid because '<%s>' was not provided", option->command, option->int_flag.param_name);
                        return -1;
                    }

                    //parse the integer
                    int64_t integer;
                    if(!velo_str_to_i64(rem_argv[1], &integer)) {
                        velo_log_err(VELO_DIAG_CODE_MALFORMED_COMMAND_LINE_OPTION, "the parameter '<%s>' of command line option '%s' was invalid because '%s' is not a valid integer", option->int_flag.param_name, option->command, rem_argv[1]);
                        return -1;
                    }
                    *(option->int_flag.param_dst) = integer;
                    return 2;
                }
                case VELO_ARG_OPTION_INT_ENUM_FLAG: {
                    if(rem_argc < 2) {
                        velo_log_err(VELO_DIAG_CODE_MALFORMED_COMMAND_LINE_OPTION, "the command line option '%s' was invalid because its parameter was not provided", option->command);
                        return -1;
                    }

                    //validate the parameter
                    int64_t found = -1;
                    for(int64_t vi = 0; vi < option->int_enum_flag.value_count; vi++) {
                        if(strcmp(option->int_enum_flag.values[vi].value_key, rem_argv[1]) == 0) {
                            found = 1;
                            found = vi;
                            break;
                        }
                    }
                    if(found == -1) {
                        velo_log_err(VELO_DIAG_CODE_MALFORMED_COMMAND_LINE_OPTION, "the parameter of the command line option '%s' did not match any of its valid values", option->command);
                        return -1;
                    }

                    //set the value
                    *(option->int_enum_flag.param_dst) = option->int_enum_flag.values[found].value;
                    return 2;
                }
                default:
                    return 0;
            }
        }
    }

    return 0;
}
