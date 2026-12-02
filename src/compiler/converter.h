#pragma once
#include <stdint.h>

typedef struct velo_token_t velo_token_t;

int32_t velo_convert_pp_number(const velo_token_t* in, velo_token_t* out);
velo_token_t* velo_convert_tokens(const char* filename, const velo_token_t* in);