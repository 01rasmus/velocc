#pragma once
#include <stdint.h>

typedef struct velo_args_t {
    int32_t help;
    char **files;
    
    //super duper mega important rawr command 🦖
    const char* rawr_type; // 'c' or 'bf'
    int32_t rawr;

    //target
    const char *target;

    //common flags
    int32_t emit_assembly;
} velo_args_t;

velo_args_t velo_args_init();
int32_t velo_args_show_help();
int32_t velo_args_parse(velo_args_t *args, int argc, char **argv);
void velo_args_deinit(velo_args_t *args);