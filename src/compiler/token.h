#pragma once
#include <stdint.h>
#include <stddef.h>

typedef enum velo_token_type_t {
    VELO_TOK_IDENTIFIER,

    //literals
    VELO_TOK_PP_NUMBER,
    VELO_TOK_STRING,
    VELO_TOK_INTEGER_CONSTANT,
    VELO_TOK_FLOAT_CONSTANT,
    VELO_TOK_DOUBLE_CONSTANT,
    VELO_TOK_LONG_DOUBLE_CONSTANT,

    //punctuators
    VELO_TOK_BRACKET_OPEN,
    VELO_TOK_BRACKET_CLOSE,
    VELO_TOK_PAREN_OPEN,
    VELO_TOK_PAREN_CLOSE,
    VELO_TOK_CURLY_OPEN,
    VELO_TOK_CURLY_CLOSE,
    VELO_TOK_DOT,
    VELO_TOK_DASH_RARROW,
    VELO_TOK_PLUS_PLUS,
    VELO_TOK_DASH_DASH,
    VELO_TOK_AND,
    VELO_TOK_STAR,
    VELO_TOK_PLUS,
    VELO_TOK_DASH,
    VELO_TOK_TILDE,
    VELO_TOK_BANG,
    VELO_TOK_SLASH,
    VELO_TOK_PERCENT,
    VELO_TOK_LESS_LESS,
    VELO_TOK_GREAT_GREAT,
    VELO_TOK_LESS,
    VELO_TOK_GREAT,
    VELO_TOK_LESS_EQ,
    VELO_TOK_GREAT_EQ,
    VELO_TOK_EQ_EQ,
    VELO_TOK_BANG_EQ,
    VELO_TOK_UPARR,
    VELO_TOK_BAR,
    VELO_TOK_AND_AND,
    VELO_TOK_BAR_BAR,
    VELO_TOK_QUESTION,
    VELO_TOK_COLON,
    VELO_TOK_SEMICOLON,
    VELO_TOK_DOT_DOT_DOT,
    VELO_TOK_EQ,
    VELO_TOK_STAR_EQ,
    VELO_TOK_SLASH_EQ,
    VELO_TOK_PERCENT_EQ,
    VELO_TOK_PLUS_EQ,
    VELO_TOK_DASH_EQ,
    VELO_TOK_LESS_LESS_EQ,
    VELO_TOK_GREAT_GREAT_EQ,
    VELO_TOK_AND_EQ,
    VELO_TOK_UPARR_EQ,
    VELO_TOK_BAR_EQ,
    VELO_TOK_COMMA,
    VELO_TOK_HASH,
    VELO_TOK_HASH_HASH,

    //misc
    VELO_TOK_SPACE,
    VELO_TOK_EOF,
    VELO_TOK_PP_OTHER, // a non-whitespace token
} velo_token_type_t;

typedef struct velo_token_t {
    velo_token_type_t type;
    const char *file;
    const char *str;
    size_t str_len;
    size_t line;
    size_t col;

    union {
        uint64_t u;
        float f;
        double d;
        long double ld;
    } value;
} velo_token_t;

velo_token_t *velo_tokenize(const char *filename, const char *content);