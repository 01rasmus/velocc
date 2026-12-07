#pragma once
#include <stddef.h>

typedef enum velo_bf_token_type_t {

    //pre optimization
    VELO_BF_TOK_PO_ARR_RIGHT,
    VELO_BF_TOK_PO_ARR_LEFT,
    VELO_BF_TOK_PO_PLUS,
    VELO_BF_TOK_PO_MINUS,

    //standard
    VELO_BF_TOK_DOT,
    VELO_BF_TOK_COMMA,
    VELO_BF_TOK_BRACKET_OPEN,
    VELO_BF_TOK_BRACKET_CLOSE,

    //normalized tokens
    VELO_BF_TOK_MOV,
    VELO_BF_TOK_PTR_MOV,

    //optimization tokens
    VELO_BF_TOK_SET,

    //misc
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

velo_bf_token_t *velo_bf_tokenize(const char *filename, const char *content);
velo_bf_token_t *velo_bf_normalize_tokens(velo_bf_token_t *input);