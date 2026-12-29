#pragma once
#include "common/mem/mem.h"
#include "token.h"

typedef struct velo_ir_module_t velo_ir_module_t;

velo_ir_module_t *velo_bf_emit_ir(velo_bf_token_t *tokens, const char *entry_name, uint64_t tape_len, velo_mem_ctx_t *translation_unit_mem_ctx);
