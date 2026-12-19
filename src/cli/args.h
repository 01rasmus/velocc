#pragma once
#include <stdio.h>
#include <stdint.h>

#define VELO_VERSION    "0.0.1"

typedef struct velo_args_t {
    char **files;

    //documentation
    int32_t help;
    int32_t version;
    int32_t list_targets;

    //super duper mega important rawr command 🦖
    const char* rawr_type; // 'c' or 'bf'
    int32_t rawr;

    //target
    const char *target;

    //common flags
    int32_t measure_timings;
    int32_t emit_llvm_ir;
    int32_t emit_assembly;
} velo_args_t;

velo_args_t velo_args_init();
int32_t velo_args_show_help(FILE *stream, const char *bin);
int32_t velo_args_show_version(FILE *stream);
int32_t velo_args_parse(velo_args_t *args, int argc, char **argv);
void velo_args_deinit(velo_args_t *args);
