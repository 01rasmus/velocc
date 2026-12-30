#pragma once

/* X(IDENT, CODE, STRING) */
#define DIAGNOSTIC_CODES(X) \
    X(MALFORMED_COMMAND_LINE_OPTION,                    0x0000001, "malformed command line option") \
    X(OUT_OF_MEMORY,                                    0x0000002, "out of memory") \
    X(RAWR_HATCHED,                                     0x0000003, "a new program has hatched! 🦖") \
    X(UNKNOWN_RAWR_LANGUAGE,                            0x0000004, "velocc could not hatch a new program for the specified language because she doesn't know that language :( ") \
    X(MALFORMED_TOKEN,                                  0x0000005, "malformed token") \
    X(UNIMPLEMENTED_FEATURE,                            0x0000006, "unimplemented feature") \
    X(UNKNOWN_TARGET_TRIPLE,                            0x0000007, "unknown target triple") \
    X(CAN_NOT_COMPILE_TO_TARGET_TRIPLE,                 0x0000008, "can not compile to specified target target triple") \
    X(NO_INPUT_FILES,                                   0x0000009, "no input files") \
    X(UNSUPPORTED_SOURCE_FILE,                          0x000000A, "unsupported source file") \
    X(FILE_IO_ERROR,                                    0x000000B, "file input/output error") \
    X(CAN_NOT_ADVANCE_CURSOR,                           0x000000C, "can not advance cursor") \
    X(ASSERTION_FAILED,                                 0x000000D, "assertion failed") \
    X(NULL_IR_MODULE,                                   0x000000E, "null ir module") \
    X(NULL_IR_FUNC,                                     0x000000F, "null ir function") \
    X(NULL_IR_REGISTER,                                 0x0000010, "null ir register") \
    X(NULL_IR_BASIC_BLOCK,                              0x0000011, "null ir basic blocks") \
    X(IR_ERROR_RESULT,                                  0x0000012, "ir error result") \
    X(UNKNOWN_IR_INSTRUCTION,                           0x0000013, "unknown ir instruction") \
    X(ASSEMBLY_EMISSION_FAILED,                         0x0000014, "assembly emission failed") \
    X(MALFORMED_TARGET_TRIPLE,                          0x0000015, "malformed target triple") \
    X(UNSUPPORTED_MEASUREMENT_OUTPUT_FOR_LOG_FORMAT,    0x0000016, "log format does not support outputting measuerement data") \
    X(C_UNTERMINATED_STRING_LITERAL,                    0x0C00000, "unterminated string literal") \
    X(C_UNKNOWN_INTEGER_BASE,                           0x0C00001, "integer literal with unknown base") \
    X(C_INVALID_INTEGER_LITERAL,                        0x0C00002, "invalid integer literal") \
    X(C_INVALID_OCTAL_INTEGER_LITERAL,                  0x0C00003, "invalid octal integer literal") \
    X(C_INVALID_DECIMAL_INTEGER_LITERAL,                0x0C00004, "invalid decimal integer literal") \
    X(C_INVALID_HEX_INTEGER_LITERAL,                    0x0C00005, "invalid hexadecimal integer literal") \
    X(C_INVALID_INTEGER_SUFFIX_CHARS,                   0x0C00006, "integer literal contains invalid suffix characters") \
    X(C_INTEGER_SUFFIX_CAN_NOT_BE_L_AND_LL,             0x0C00007, "integer suffix can not both be 'long' and 'long long'") \
    X(C_INTEGER_SUFFIXES_NOT_UNIQUE,                    0x0C00008, "integer literal suffixes must be unique") \
    X(C_INVALID_FLOAT_LITERAL,                          0x0C00009, "invalid floating point literal") \
    X(C_FLOAT_LITERAL_OUT_OF_RANGE,                     0x0C0000A, "floating point literal is out of range") \
    X(C_INTEGER_LITERAL_OUT_OF_RANGE,                   0x0C0000B, "integer literal is out of range") \
    X(C_INVALID_TOKEN,                                  0x0C0000C, "invalid token") \
    X(C_UNEXPECTED_TOKEN,                               0x0C0000D, "unexpected token") \
    X(C_UNEXPECTED_EOF_TOKEN,                           0x0C0000E, "unexpected EOF token") \
    X(C_INVALID_PP_DIRECTIVE,                           0x0C0000F, "invalid preprocessing directive") \
    X(C_UNOPENED_COND_DIRECTIVE,                        0x0C00010, "unopened preprocessing conditional directive") \
    X(C_UNCLOSED_COND_DIRECTIVE,                        0x0C00011, "unclosed preprocessing conditional directive") \
    X(C_EXTRA_TOKS_AFTER_PP_DIRECTIVE,                  0x0C00012, "extra tokens after preprocessing directive") \
    X(C_CUSTOM_PP_ERROR,                                0x0C00013, "custom preprocessing error") \
    X(BF_UNCLOSED_BRACKET,                              0xBF00000, "trying to close an unopened bracket") \
    X(BF_CLOSING_UNOPENED_BRACKET,                      0xBF00001, "unclosed bracket")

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
