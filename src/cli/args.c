#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compiler/target/target.h"
#include "common/arr.h"
#include "common/log.h"
#include "option.h"
#include "rawr.h"
#include "args.h"

#define VELO_HELP_DESC_OFFSET   42
#define VELO_HELP_DESC_MAX_LEN  40

#ifndef VELO_GIT_COMMIT
#define VELO_GIT_COMMIT "unknown"
#endif

static const char *repo_link = "https://github.com/01rasmus/velocc";

velo_args_t velo_args_init() {
    return (velo_args_t){0};
}

int32_t velo_args_evaluate_args(velo_args_t *args) {

    //the help command was issued, it is printed inside the parse function so just exit
    if(args->help) {
        return 1;
    }

    //show version
    if(args->version) {
        return velo_args_show_version(stdout);
    }

    //list targets
    if(args->list_targets) {
        return velo_target_print_target_triples();
    }

    if(args->host_target) {
        return velo_target_print_host_target_triple();
    }
    
    return 0;
}

static void fill_space(FILE *stream, int start) {
    for(int i = start; i < VELO_HELP_DESC_OFFSET; i++) {
        fputc(' ', stream);
    }
}

static void print_description(FILE *stream, const char *desc) {
    size_t line = 0;
    while(*desc) {
        desc += strspn(desc, " ");
        if(!(*desc)) {
            break;
        }

        size_t word_len = strcspn(desc, " ");
        size_t len = word_len + 1;
        if(line > 0 && (line + len) > VELO_HELP_DESC_MAX_LEN) {
            fprintf(stream, "\n");
            fill_space(stream, 0);
            line = 0;
        }
        fprintf(stream , " %.*s", (int)(word_len), desc);
        line += len;
        desc += word_len;
    }
    fprintf(stream, "\n");
}

static int32_t print_group_options(FILE *stream, size_t group_code, const char *group_name, velo_arg_option_t *options, size_t option_count) {

    fprintf(stream, "\n%s options:\n", group_name);
    for(size_t i = 0; i < option_count; i++) {
        velo_arg_option_t *option = &options[i];
        if(option->group != group_code) {
            continue;
        }
        
        switch(option->type) {
            case VELO_ARG_OPTION_FLAG: {
                fill_space(stream, fprintf(stream, "  %s", option->command));
                print_description(stream, option->description);
                break;
            }
            case VELO_ARG_OPTION_STR_FLAG: {
                fill_space(stream, fprintf(stream, "  %s <%s>", option->command, option->str_flag.param_name));
                print_description(stream, option->description);
                break;
            }
            case VELO_ARG_OPTION_INT_FLAG: {
                fill_space(stream, fprintf(stream, "  %s <%s>", option->command, option->int_flag.param_name));
                print_description(stream, option->description);
                break;
            }
            case VELO_ARG_OPTION_INT_ENUM_FLAG: {
                int len = fprintf(stream, "  %s <", option->command);
                for(int vi = 0; vi < (int)option->int_enum_flag.value_count; vi++) {
                    len += fprintf(stream, vi ? "|%s" : "%s", option->int_enum_flag.values[vi].value_key);
                }
                fputc('>', stream);
                fill_space(stream, ++len);
                print_description(stream, option->description);
                break;
            }
            default:
                break;
        }
    }
    return ferror(stream) == 0;
}

int32_t velo_args_show_help(FILE *stream, const char *bin, velo_arg_option_t *options, size_t option_count) {
    fprintf(stream, "usage: %s [options] file...\n", bin);

    int32_t pass = print_group_options(stream, VELO_ARG_OPT_GRP_GENERAL, "general", options, option_count);
    pass = pass && print_group_options(stream, VELO_ARG_OPT_GRP_BRAINFUCK, "brainfuck specific", options, option_count);
    pass = pass && print_group_options(stream, VELO_ARG_OPT_GRP_COMPILATION, "compilation", options, option_count);
    pass = pass && print_group_options(stream, VELO_ARG_OPT_GRP_TARGET, "target", options, option_count);
    pass = pass && print_group_options(stream, VELO_ARG_OPT_GRP_DIAGNOSTICS, "diagnostic", options, option_count);
    
    fprintf(stream, "\n%s\n", repo_link);
    return ferror(stream) == 0 && pass;
}

int32_t velo_args_show_version(FILE *stream) {
    return fprintf(stream, "velocc %s (%s, %s)\n%s\n\n", VELO_VERSION, VELO_GIT_COMMIT, __DATE__, repo_link) && velo_print_velo(40, stream);
}

int32_t velo_args_parse(velo_args_t *args, int argc, char **argv) {

    size_t option_count;
    velo_arg_option_t *options = velo_arg_options_init(args, &option_count);
    if(!option_count) {
        goto err;
    }

    int32_t i = 1;
    while(i < argc) {
        char **rem_argv = argv + i;
        int rem_argc = argc - i;

        int32_t consumed = velo_arg_option_parse(options, option_count, rem_argv, rem_argc);
        if(consumed > 0) {
            i += consumed;
            continue;
        }
        if(consumed < 0) {
            goto err;
        }

        char *arg = rem_argv[0];
        
        //check if the argument starts with "-" or "--", then it's an unknown option
        if(arg[0] == '-' || (arg[0] == '-' && arg[1] == '-')) {
            velo_log_err(VELO_DIAG_CODE_MALFORMED_COMMAND_LINE_OPTION, "the command line option '%s' could not be recognized", arg);
            goto err;
        }

        //otherwise its a file
        if(!velo_arr_push(args->files, arg)) {
            velo_log_err(VELO_DIAG_CODE_OUT_OF_MEMORY, "out of memory trying to parse command line arguments");
            goto err;
        }
        i++;
    }

    if(args->help) {
        if(!velo_args_show_help(stdout, argv[0], options, option_count)) {
            goto err;
        }
    }
    
    free(options);
    return 1;
err:
    velo_args_deinit(args);
    free(options);
    return 0;
}

void velo_args_deinit(velo_args_t *args) {
    velo_arr_free(args->files);

    //reset
    *args = (velo_args_t){0};
}
