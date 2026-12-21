#pragma once
#include <stdint.h>
#include <stddef.h>

#define VELO_ARG_OPT_GRP_GENERAL                0
#define VELO_ARG_OPT_GRP_BRAINFUCK              1
#define VELO_ARG_OPT_GRP_COMPILATION            2
#define VELO_ARG_OPT_GRP_TARGET                 3
#define VELO_ARG_OPT_GRP_DIAGNOSTICS            4

#define VELO_ARG_OPT_FLAG(GROUP, CMD, DESCRIPTION, DST) \
    ((velo_arg_option_t){.type = VELO_ARG_OPTION_FLAG, .group = (GROUP), .command = (CMD), .description = (DESCRIPTION), .flag = {.flag_dst = &(DST)}})

#define VELO_ARG_OPT_STR_FLAG(GROUP, CMD, DESCRIPTION, PARAM_NAME, PARAM_DST) \
    ((velo_arg_option_t){.type = VELO_ARG_OPTION_STR_FLAG, .group = (GROUP), .command = (CMD), .description = (DESCRIPTION), .str_flag = {.param_name = (PARAM_NAME), .param_dst = &(PARAM_DST)}})

#define VELO_ARG_OPT_INT_FLAG(GROUP, CMD, DESCRIPTION, PARAM_NAME, PARAM_DST) \
    ((velo_arg_option_t){.type = VELO_ARG_OPTION_INT_FLAG, .group = (GROUP), .command = (CMD), .description = (DESCRIPTION), .int_flag = {.param_name = (PARAM_NAME), .param_dst = &(PARAM_DST)}})

        
typedef struct velo_args_t velo_args_t;

typedef enum velo_arg_option_type {
    VELO_ARG_OPTION_FLAG,                   //an flag argument, for example "--help", "-O2"
    VELO_ARG_OPTION_STR_FLAG,               //a flag argument that takes a string argument, like "-o <output file>"
    VELO_ARG_OPTION_INT_FLAG,               //a flag argument that takes an integer argument, like "--bf-tape-size <size>"
} velo_arg_option_type;

typedef struct velo_arg_option_flag_t {
    int32_t *flag_dst;
} velo_arg_option_flag_t;

typedef struct velo_arg_option_str_flag_t {
    const char *param_name;
    const char **param_dst;
} velo_arg_option_str_flag_t;

typedef struct velo_arg_option_int_flag_t {
    const char *param_name;
    int64_t *param_dst;
} velo_arg_option_int_flag_t;

typedef struct velo_arg_option_t {
    velo_arg_option_type type;
    const char *description;
    const char *command;
    size_t group;
    
    union {
        velo_arg_option_flag_t flag;
        velo_arg_option_str_flag_t str_flag;
        velo_arg_option_int_flag_t int_flag;
    };
} velo_arg_option_t;

velo_arg_option_t *velo_arg_options_init(velo_args_t *out_args, size_t *out_option_count);

/**
  * returns non-zero on success, zero when a command wasn't found, and below zero if an error occured
  */
int32_t velo_arg_option_parse(velo_arg_option_t *options, size_t option_count, char **rem_argv, int32_t rem_argc);
