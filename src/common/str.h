#pragma once
#include <stddef.h>
#include <stdint.h>

char *velo_str_from_file(const char *path, const char **out_err);
int velo_str_ends_with(const char *str, const char *match);
uint64_t velo_str_fnv1a_hash(const char *str);
uint64_t velo_mem_fnv1a_hash(const void *src, size_t n);
size_t velo_str_is_newline(const char *c);
size_t velo_str_advance_cur(const char *str, size_t amount, size_t *line, size_t *col);
int32_t velo_str_to_i64(const char *str, int64_t *out);
