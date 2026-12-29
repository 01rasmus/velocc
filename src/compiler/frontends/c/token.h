#pragma once
#include <stdint.h>
#include <stddef.h>

typedef struct velo_mem_ctx_t velo_mem_ctx_t;

typedef enum velo_c_token_int_suffix_t {
    VELO_C_TOK_INT_SUF_U       = 0x1,      /* unsigned 'U' or 'u' */
    VELO_C_TOK_INT_SUF_L       = 0x2,      /* long 'L' or 'l' */
    VELO_C_TOK_INT_SUF_LL      = 0x4,      /* long long 'LL' or 'll' */
} velo_c_token_int_suffix_t;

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
    VELO_C_TOK_PP_H_HEADER_NAME,
    VELO_C_TOK_PP_Q_HEADER_NAME,
    VELO_C_TOK_SPACE,
    VELO_C_TOK_NEWLINE,
    VELO_C_TOK_EOF,
    VELO_C_TOK_PP_OTHER, // a non-whitespace token
} velo_c_token_type_t;

typedef enum velo_c_parse_mode_t {
    VELO_C_PARSE_MODE_NEWLINE,
    VELO_C_PARSE_MODE_NORMAL,
    VELO_C_PARSE_MODE_MACRO,
    VELO_C_PARSE_MODE_MACRO_AFTER,
    VELO_C_PASRE_MODE_HEADER_NAME,
} velo_c_parse_mode_t;

typedef struct velo_c_token_t {
    velo_c_token_type_t type;
    const char *file;
    const char *str;
    size_t str_len;
    size_t line;
    size_t col;

    //constant literals
    velo_c_token_int_suffix_t int_const_flags;
    uint8_t int_base;
    union {
        uint64_t u;
        float f;
        double d;
        long double ld;
    } constant;
} velo_c_token_t;

velo_c_token_t *velo_c_tokenize(const char *filename, const char *content, velo_mem_ctx_t *translation_unit_mem_ctx);

const velo_c_token_t *velo_c_tok_stream_next(const velo_c_token_t *stream, int32_t skip_spaces, int32_t skip_newlines);
const velo_c_token_t *velo_c_tok_stream_next_line(const velo_c_token_t *stream);
int32_t velo_c_tok_is_type(const velo_c_token_t *tok, velo_c_token_type_t type);
int32_t velo_c_tok_is_ident(const velo_c_token_t *tok, const char *str);

void velo_c_tok_print(const velo_c_token_t *stream);
