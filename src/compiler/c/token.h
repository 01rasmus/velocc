#pragma once
#include <stdint.h>
#include <stddef.h>

typedef enum velo_c_token_type_t {
    VELO_C_TOK_IDENTIFIER,

    //literals
    VELO_C_TOK_PP_NUMBER,
    VELO_C_TOK_STRING,
    VELO_C_TOK_INTEGER_CONSTANT,
    VELO_C_TOK_FLOAT_CONSTANT,
    VELO_C_TOK_DOUBLE_CONSTANT,
    VELO_C_TOK_LONG_DOUBLE_CONSTANT,

    //punctuators
    VELO_C_TOK_BRACKET_OPEN,
    VELO_C_TOK_BRACKET_CLOSE,
    VELO_C_TOK_PAREN_OPEN,
    VELO_C_TOK_PAREN_CLOSE,
    VELO_C_TOK_CURLY_OPEN,
    VELO_C_TOK_CURLY_CLOSE,
    VELO_C_TOK_DOT,
    VELO_C_TOK_DASH_RARROW,
    VELO_C_TOK_PLUS_PLUS,
    VELO_C_TOK_DASH_DASH,
    VELO_C_TOK_AND,
    VELO_C_TOK_STAR,
    VELO_C_TOK_PLUS,
    VELO_C_TOK_DASH,
    VELO_C_TOK_TILDE,
    VELO_C_TOK_BANG,
    VELO_C_TOK_SLASH,
    VELO_C_TOK_PERCENT,
    VELO_C_TOK_LESS_LESS,
    VELO_C_TOK_GREAT_GREAT,
    VELO_C_TOK_LESS,
    VELO_C_TOK_GREAT,
    VELO_C_TOK_LESS_EQ,
    VELO_C_TOK_GREAT_EQ,
    VELO_C_TOK_EQ_EQ,
    VELO_C_TOK_BANG_EQ,
    VELO_C_TOK_UPARR,
    VELO_C_TOK_BAR,
    VELO_C_TOK_AND_AND,
    VELO_C_TOK_BAR_BAR,
    VELO_C_TOK_QUESTION,
    VELO_C_TOK_COLON,
    VELO_C_TOK_SEMICOLON,
    VELO_C_TOK_DOT_DOT_DOT,
    VELO_C_TOK_EQ,
    VELO_C_TOK_STAR_EQ,
    VELO_C_TOK_SLASH_EQ,
    VELO_C_TOK_PERCENT_EQ,
    VELO_C_TOK_PLUS_EQ,
    VELO_C_TOK_DASH_EQ,
    VELO_C_TOK_LESS_LESS_EQ,
    VELO_C_TOK_GREAT_GREAT_EQ,
    VELO_C_TOK_AND_EQ,
    VELO_C_TOK_UPARR_EQ,
    VELO_C_TOK_BAR_EQ,
    VELO_C_TOK_COMMA,
    VELO_C_TOK_HASH,
    VELO_C_TOK_HASH_HASH,

    //misc
    VELO_C_TOK_SPACE,
    VELO_C_TOK_NEWLINE,
    VELO_C_TOK_EOF,
    VELO_C_TOK_PP_OTHER, // a non-whitespace token
} velo_c_token_type_t;

typedef struct velo_c_token_t {
    velo_c_token_type_t type;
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
} velo_c_token_t;

velo_c_token_t *velo_c_tokenize(const char *filename, const char *content);