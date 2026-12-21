#pragma once
#include <stdint.h>
#include <stddef.h>

#define VELO_ARG_OPT_GRP_GENERAL                0
#define VELO_ARG_OPT_GRP_COMPILATION            1
#define VELO_ARG_OPT_GRP_TARGET                 2
#define VELO_ARG_OPT_GRP_DIAGNOSTICS            3

#define VELO_ARG_OPT_FLAG(GROUP, CMD, DESCRIPTION, DST) \
    ((velo_arg_option_t){.type = VELO_ARG_OPTION_FLAG, .group = (GROUP), .command = (CMD), .description = (DESCRIPTION), .flag = {.flag_dst = &(DST)}})

#define VELO_ARG_OPT_PARAM_FLAG(GROUP, CMD, DESCRIPTION, PARAM_NAME, PARAM_DST) \
    ((velo_arg_option_t){.type = VELO_ARG_OPTION_PARAM_FLAG, .group = (GROUP), .command = (CMD), .description = (DESCRIPTION), .param_flag = {.param_name = (PARAM_NAME), .param_dst = &(PARAM_DST)}})

typedef struct velo_args_t velo_args_t;

typedef enum velo_arg_option_type {
    VELO_ARG_OPTION_FLAG,                  //an flag argument, for example "--help", "-O2"
    VELO_ARG_OPTION_PARAM_FLAG,            //a flag argument that takes an argument, like "-o <output file>"
} velo_arg_option_type;

typedef struct velo_arg_option_flag_t {
    int32_t *flag_dst;
} velo_arg_option_flag_t;

typedef struct velo_arg_option_param_flag_t {
    const char *param_name;
    const char **param_dst;
} velo_arg_option_param_flag_t;

typedef struct velo_arg_option_t {
    velo_arg_option_type type;
    const char *description;
    const char *command;
    size_t group;
    
    union {
        velo_arg_option_flag_t flag;
        velo_arg_option_param_flag_t param_flag;
    };
} velo_arg_option_t;

velo_arg_option_t *velo_arg_options_init(velo_args_t *out_args, size_t *out_option_count);

/**
  * returns non-zero on success, zero when a command wasn't found, and below zero if an error occured
  */
int32_t velo_arg_option_parse(velo_arg_option_t *options, size_t option_count, char **rem_argv, int32_t rem_argc);
