#pragma once
#include <stddef.h>
#include <stdint.h>

char* velo_str_from_file(const char* path, const char** out_err);
int32_t velo_char_is_valid_ident(uint32_t unicode, int32_t initial, size_t original_bytes);
size_t velo_unicode_decode(const char* str, uint32_t* cp);