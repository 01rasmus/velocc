#pragma once
#include <stdint.h>
#include <stddef.h>
#include "common/mem/mem.h"

typedef enum velo_bf_token_type_t {
    VELO_BF_TOK_ARR_RIGHT,
    VELO_BF_TOK_ARR_LEFT,
    VELO_BF_TOK_PLUS,
    VELO_BF_TOK_MINUS,
    VELO_BF_TOK_DOT,
    VELO_BF_TOK_COMMA,
    VELO_BF_TOK_BRACKET_OPEN,
    VELO_BF_TOK_BRACKET_CLOSE,
    VELO_BF_TOK_EOF,
} velo_bf_token_type_t;

typedef struct velo_bf_token_t {
    velo_bf_token_type_t type;
    const char *file;
    const char *str;
    size_t str_len;
    size_t line;
    size_t col;
    int64_t value;
} velo_bf_token_t;

velo_bf_token_t *velo_bf_tokenize(const char *filename, const char *content, velo_mem_ctx_t *translation_unit_mem_ctx);
