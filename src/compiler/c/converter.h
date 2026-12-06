#pragma once
#include <stdint.h>

typedef struct velo_c_token_t velo_c_token_t;

int32_t velo_c_convert_pp_number(const velo_c_token_t *in, velo_c_token_t *out);
velo_c_token_t *velo_c_convert_tokens(const char *filename, const velo_c_token_t *in);