#pragma once
#include <stddef.h>

typedef enum velo_token_type_t {
    VELO_TOK_IDENTIFIER,
    VELO_TOK_PP_NUMBER,
    VELO_TOK_STRING,
    VELO_TOK_SPACE,
    VELO_TOK_SEMICOL,
    VELO_TOK_PAREN_OPEN,
    VELO_TOK_PAREN_CLOSE,
    VELO_TOK_CURLY_BRACK_OPEN,
    VELO_TOK_CURLY_BRACK_CLOSE,
    VELO_TOK_LT,
    VELO_TOK_GT,
    VELO_TOK_DOT,
    VELO_TOK_HASH,
    VELO_TOK_HASH_HASH,
    VELO_TOK_EOF,
    VELO_TOK_UNKNOWN,
} velo_token_type_t;

typedef struct velo_token_t {
    velo_token_type_t type;
    const char* file;
    const char* str;
    size_t str_len;
} velo_token_t;

velo_token_t* velo_token_parse(const char* filename, const char* content);