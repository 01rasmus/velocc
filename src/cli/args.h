#pragma once
#include <stdio.h>
#include <stdint.h>
#include "common/mem/mem.h"

#define VELO_VERSION    "0.1.0"

typedef struct velo_arg_option_t velo_arg_option_t;

typedef struct velo_args_t {
    char **files;

    //documentation
    int32_t help;
    int32_t version;
    int32_t list_targets;

    //super duper mega important rawr command 🦖
    const char* rawr; // 'c' or 'bf'

    //target
    const char *target;
    int32_t host_target;

    //brainfuck options
    int64_t bf_tape_len;
    const char *bf_entry_name;
    
    //common flags
    int32_t emit_llvm_ir;
    int32_t emit_assembly;

    //diagnostics
    int32_t print_measurements;
    int32_t print_diagnostic_codes;
    int64_t diagnostic_format;
} velo_args_t;

velo_args_t velo_args_init(velo_mem_ctx_t *global_mem_ctx);
int32_t velo_args_evaluate_args(velo_args_t *args);
int32_t velo_args_show_help(FILE *stream, const char *bin, velo_arg_option_t *options, size_t option_count);
int32_t velo_args_show_version(FILE *stream);
int32_t velo_args_parse(velo_args_t *args, int argc, char **argv);
