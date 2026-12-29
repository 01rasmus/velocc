#pragma once
#include <stdint.h>

typedef struct velo_c_token_t velo_c_token_t;
typedef struct velo_c_translation_ctx_t velo_c_translation_ctx_t;

int32_t velo_c_preprocess(const char *filename, const velo_c_token_t *in, velo_c_translation_ctx_t *ctx);
