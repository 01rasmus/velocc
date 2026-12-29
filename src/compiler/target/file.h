#pragma once
#include <stdio.h>
#include "common/mem/mem.h"

typedef struct velo_target_t velo_target_t;
typedef struct velo_file_t velo_file_t;

typedef enum velo_fopen_type_t {
    VELO_FOPEN_TYPE_ROOT,
    VELO_FOPEN_TYPE_LOCAL,
    VELO_FOPEN_TYPE_SYSTEM,
} velo_fopen_type_t;

typedef struct velo_target_file_t {
    char *contents;
    char *path;
} velo_target_file_t;

velo_file_t *velo_target_fopen(const char *filename, size_t filename_length, const char *dir, velo_fopen_type_t type, const velo_target_t *target);
velo_target_file_t velo_target_read_file(const char *filename, size_t filename_length, const char *dir, velo_fopen_type_t type, const velo_target_t *target, velo_mem_ctx_t *translation_unit_mem_ctx);
