#pragma once
#include <stdint.h>
#include "common/mem/mem.h"

typedef struct velo_bf_token_t velo_bf_token_t;

int32_t velo_bf_validate_tokens(velo_bf_token_t *tokens, velo_mem_ctx_t *translation_unit_mem_ctx);
