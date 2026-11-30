#pragma once
#include <stdint.h>

typedef struct velo_file_t {
    const char* path;
    char* content;
} velo_file_t;

typedef struct velo_args_t {
    int32_t rawr;
    int32_t help;
    velo_file_t* files;
} velo_args_t;

velo_args_t velo_args_init();
int32_t velo_args_show_help();
int32_t velo_args_parse(velo_args_t* args, int argc, char** argv);
void velo_args_deinit(velo_args_t* args);