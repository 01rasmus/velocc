#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct velo_mem_ctx_t velo_mem_ctx_t;

/* file io */

typedef struct velo_file_t {
    char *dir;
    char *path;
    FILE *file;
} velo_file_t;

velo_file_t *velo_fopenf_rb(const char *format, ...);
char *velo_str_from_file(velo_file_t *file, velo_mem_ctx_t *mem_ctx);
void velo_fclose(velo_file_t *file);

/* strings */

int velo_str_ends_with(const char *str, const char *match);
uint64_t velo_str_fnv1a_hash(const char *str);
uint64_t velo_mem_fnv1a_hash(const void *src, size_t n);
size_t velo_str_is_newline(const char *c);
size_t velo_str_advance_cur(const char *str, size_t amount, size_t *line, size_t *col);
int32_t velo_str_to_i64(const char *str, int64_t *out);
