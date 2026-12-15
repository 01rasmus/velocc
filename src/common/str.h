#pragma once
#include <stddef.h>
#include <stdint.h>

char *velo_str_from_file(const char *path, const char **out_err);
int velo_str_ends_with(const char *str, const char *match);
int32_t velo_char_is_valid_ident(uint32_t unicode, int32_t initial, size_t original_bytes);
size_t velo_unicode_decode(const char *str, uint32_t *cp);
uint64_t velo_str_fnv1a_hash(const char *str);
uint64_t velo_mem_fnv1a_hash(const void *src, size_t n);
size_t velo_str_is_newline(const char *c);
size_t velo_str_advance_cur(const char *str, size_t amount, size_t *line, size_t *col);
char *velo_str_cpy(const char *str);
