#pragma once

//build a code
#define VELO_CODE(CONTEXT, CATEGORY, NUMBER) \
    ((NUMBER) | ((CATEGORY) << 12) | ((CONTEXT) << 20))

//contexts
#define VELO_CTX_INT            0x0
#define VELO_CTX_C              0xC0
#define VELO_CTX_BF             0xBF

//categories
#define VELO_CAT_ARGS           0x1
#define VELO_CAT_RAWR           0x2
#define VELO_CAT_MISC           0x3
#define VELO_CAT_IO             0x4
#define VELO_CAT_TOK            0x5
#define VELO_CAT_IR             0x6
#define VELO_CAT_PP             0x7
#define VELO_CAT_EMIT           0x8

/* X(IDENT, CODE, STRING) */
#define DIAGNOSTIC_CODES(X) \
    X(UNKNOWN_RAWR_LANGUAGE,                            VELO_CODE(VELO_CTX_INT, VELO_CAT_RAWR, 0x0), "velocc could not hatch a new program for the specified language because she doesn't know that language :( ") \
    X(RAWR_HATCHED,                                     VELO_CODE(VELO_CTX_INT, VELO_CAT_RAWR, 0x1), "a new program has hatched! 🦖") \
    \
    X(MALFORMED_COMMAND_LINE_OPTION,                    VELO_CODE(VELO_CTX_INT, VELO_CAT_ARGS, 0x0), "malformed command line option") \
    X(UNSUPPORTED_SOURCE_FILE,                          VELO_CODE(VELO_CTX_INT, VELO_CAT_ARGS, 0x1), "unsupported source file") \
    X(NO_INPUT_FILES,                                   VELO_CODE(VELO_CTX_INT, VELO_CAT_ARGS, 0x2), "no input files") \
    X(UNSUPPORTED_MEASUREMENT_OUTPUT_FOR_LOG_FORMAT,    VELO_CODE(VELO_CTX_INT, VELO_CAT_ARGS, 0x3), "log format does not support outputting measurement data") \
    X(MALFORMED_TARGET_TRIPLE,                          VELO_CODE(VELO_CTX_INT, VELO_CAT_ARGS, 0x4), "malformed target triple") \
    X(UNKNOWN_TARGET_TRIPLE,                            VELO_CODE(VELO_CTX_INT, VELO_CAT_ARGS, 0x5), "unknown target triple") \
    X(CAN_NOT_COMPILE_TO_TARGET_TRIPLE,                 VELO_CODE(VELO_CTX_INT, VELO_CAT_ARGS, 0x6), "can not compile to specified target triple") \
    \
    X(OUT_OF_MEMORY,                                    VELO_CODE(VELO_CTX_INT, VELO_CAT_IO, 0x0), "out of memory") \
    X(FILE_IO_ERROR,                                    VELO_CODE(VELO_CTX_INT, VELO_CAT_IO, 0x1), "file input/output error") \
    X(CAN_NOT_ADVANCE_CURSOR,                           VELO_CODE(VELO_CTX_INT, VELO_CAT_IO, 0x2), "can not advance cursor") \
    X(ASSERTION_FAILED,                                 VELO_CODE(VELO_CTX_INT, VELO_CAT_IO, 0x3), "assertion failed") \
    \
    X(UNIMPLEMENTED_FEATURE,                            VELO_CODE(VELO_CTX_INT, VELO_CAT_MISC, 0x0), "unimplemented feature") \
    \
    X(NULL_IR_MODULE,                                   VELO_CODE(VELO_CTX_INT, VELO_CAT_IR, 0x0), "null ir module") \
    X(NULL_IR_FUNC,                                     VELO_CODE(VELO_CTX_INT, VELO_CAT_IR, 0x1), "null ir function") \
    X(NULL_IR_REGISTER,                                 VELO_CODE(VELO_CTX_INT, VELO_CAT_IR, 0x2), "null ir register") \
    X(NULL_IR_BASIC_BLOCK,                              VELO_CODE(VELO_CTX_INT, VELO_CAT_IR, 0x3), "null ir basic blocks") \
    X(IR_ERROR_RESULT,                                  VELO_CODE(VELO_CTX_INT, VELO_CAT_IR, 0x4), "ir error result") \
    X(UNKNOWN_IR_INSTRUCTION,                           VELO_CODE(VELO_CTX_INT, VELO_CAT_IR, 0x5), "unknown ir instruction") \
    \
    X(ASSEMBLY_EMISSION_FAILED,                         VELO_CODE(VELO_CTX_INT, VELO_CAT_EMIT, 0x0), "assembly emission failed") \
    \
    X(C_UNTERMINATED_STRING_LITERAL,                    VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0x0), "unterminated string literal") \
    X(C_UNKNOWN_INTEGER_BASE,                           VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0x1), "integer literal with unknown base") \
    X(C_INVALID_INTEGER_LITERAL,                        VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0x2), "invalid integer literal") \
    X(C_INVALID_OCTAL_INTEGER_LITERAL,                  VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0x3), "invalid octal integer literal") \
    X(C_INVALID_DECIMAL_INTEGER_LITERAL,                VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0x4), "invalid decimal integer literal") \
    X(C_INVALID_HEX_INTEGER_LITERAL,                    VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0x5), "invalid hexadecimal integer literal") \
    X(C_INVALID_INTEGER_SUFFIX_CHARS,                   VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0x6), "integer literal contains invalid suffix characters") \
    X(C_INTEGER_SUFFIX_CAN_NOT_BE_L_AND_LL,             VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0x7), "integer suffix can not both be 'long' and 'long long'") \
    X(C_INTEGER_SUFFIXES_NOT_UNIQUE,                    VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0x8), "integer literal suffixes must be unique") \
    X(C_INVALID_FLOAT_LITERAL,                          VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0x9), "invalid floating point literal") \
    X(C_FLOAT_LITERAL_OUT_OF_RANGE,                     VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0xA), "floating point literal is out of range") \
    X(C_INTEGER_LITERAL_OUT_OF_RANGE,                   VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0xB), "integer literal is out of range") \
    X(C_INVALID_TOKEN,                                  VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0xC), "invalid token") \
    X(C_UNEXPECTED_TOKEN,                               VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0xD), "unexpected token") \
    X(C_UNEXPECTED_EOF_TOKEN,                           VELO_CODE(VELO_CTX_C, VELO_CAT_TOK, 0xE), "unexpected EOF token") \
    \
    X(C_INVALID_PP_DIRECTIVE,                           VELO_CODE(VELO_CTX_C, VELO_CAT_PP, 0x0), "invalid preprocessing directive") \
    X(C_UNOPENED_COND_DIRECTIVE,                        VELO_CODE(VELO_CTX_C, VELO_CAT_PP, 0x1), "unopened preprocessing conditional directive") \
    X(C_UNCLOSED_COND_DIRECTIVE,                        VELO_CODE(VELO_CTX_C, VELO_CAT_PP, 0x2), "unclosed preprocessing conditional directive") \
    X(C_EXTRA_TOKS_AFTER_PP_DIRECTIVE,                  VELO_CODE(VELO_CTX_C, VELO_CAT_PP, 0x3), "extra tokens after preprocessing directive") \
    X(C_CUSTOM_PP_ERROR,                                VELO_CODE(VELO_CTX_C, VELO_CAT_PP, 0x4), "custom preprocessing error") \
    \
    X(BF_UNCLOSED_BRACKET,                              VELO_CODE(VELO_CTX_BF, VELO_CAT_TOK, 0x0), "unclosed bracket") \
    X(BF_CLOSING_UNOPENED_BRACKET,                      VELO_CODE(VELO_CTX_BF, VELO_CAT_TOK, 0x1), "trying to close an unopened bracket")
    
typedef enum velo_diagnostic_code_t {
    #define X(IDENT, CODE, STRING) VELO_DIAG_CODE_##IDENT = CODE,
    DIAGNOSTIC_CODES(X)
    #undef X
} velo_diagnostic_code_t;

typedef enum velo_exit_code_t {
    VELO_EXIT_OK = 0,
    VELO_EXIT_ERR_ARGS,
    VELO_EXIT_ERR_IO,
    VELO_EXIT_ERR_COMPILE
} velo_exit_code_t;

const char *velo_diagnostic_code_str_long(velo_diagnostic_code_t code);
const char *velo_diagnostic_code_str_short(velo_diagnostic_code_t code);
