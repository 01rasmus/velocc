#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <errno.h>
#include "common/arr.h"
#include "common/diagnostic.h"
#include "common/log.h"
#include "converter.h"
#include "token.h"

_Static_assert(sizeof(uintmax_t) >= 8, "the host system has to support at least 64-bit integers");

static inline int32_t isoctaldigit(uint32_t value) {
    const char *seq = "01234567";
    for(size_t i = 0; i < 8; i++) {
        if((uint32_t)seq[i] == value) {
            return 1;
        }
    }
    return 0;
}

static inline int32_t _parse_integer_suffix(const char *end, int32_t *out_u, int32_t *out_l, int32_t *out_ll) {
    while(*end) {

        //check for long long
        if((end[0] == 'L' && end[1] == 'L') || (end[0] == 'l' && end[1] == 'l')) {
            (*out_ll)++;
            end += 2;
            continue;
        }

        //check for long
        if(end[0] == 'L' || end[0] == 'l') {
            (*out_l)++;
            end++;
            continue;
        }

        //check for unsigned
        if(end[0] == 'U' || end[0] == 'u') {
            (*out_u)++;
            end++;
            continue;
        }

        return 0;
    }
    
    return 1;
}

static inline int32_t _integer_tail_is_numerical(uint8_t base, const char *tail) {
    int32_t is_num = 1;
    for(size_t i = 0; i < strlen(tail); i++) {
        if(base == 16 && !isxdigit((uint8_t)tail[i])) {
            is_num = 0;
            break;
        } else if(!isdigit((uint8_t)tail[i])) {
            is_num = 0;
            break;
        }
    }
    return is_num;
}

static inline int32_t _convert_integer(const velo_c_token_t *in, const char *str, velo_c_token_t *out) {
    *out = *in;

    //figure out the base
    uint8_t base = 10;
    velo_diagnostic_code_t base_error;
    if((str[0] == '0' && str[1] == 'x') || (str[0] == '0' && str[1] == 'X')) {
        base = 16;
        base_error = VELO_DIAG_CODE_C_INVALID_HEX_INTEGER_LITERAL;
    } else if(str[0] == '0') {
        base = 8;
        base_error = VELO_DIAG_CODE_C_INVALID_OCTAL_INTEGER_LITERAL;
    } else if(isdigit((uint8_t)str[0]) && str[0] != '0') {
        base = 10;
        base_error = VELO_DIAG_CODE_C_INVALID_DECIMAL_INTEGER_LITERAL;
    } else {
        velo_log_token_err(in, VELO_DIAG_CODE_C_UNKNOWN_INTEGER_BASE);
        return 0;
    }
    
    errno = 0;
    char *end = NULL;
    int32_t oor = 0;
    uintmax_t value = strtoumax(str, &end, (int)base);
    if(!end) {
        velo_log_token_err(in, VELO_DIAG_CODE_C_INVALID_INTEGER_LITERAL);
        return 0;
    }
    if(errno == ERANGE) {
        oor = 1;
    }

    //check the suffixes
    int32_t is_unsigned = 0;
    int32_t is_long = 0;
    int32_t is_long_long = 0;
    if(*end != '\0') {
        if(!_parse_integer_suffix(end, &is_unsigned, &is_long, &is_long_long)) {   
            if(_integer_tail_is_numerical(base, end)) {
                velo_log_token_err(in, base_error);
            } else {
                velo_log_token_err(in, VELO_DIAG_CODE_C_INVALID_INTEGER_SUFFIX_CHARS);
            }
        }
    }

    //validate suffixes
    if(is_long && is_long_long) {
        velo_log_token_err(in, VELO_DIAG_CODE_C_INTEGER_SUFFIX_CAN_NOT_BE_L_AND_LL);
        return 0;
    }
    if(is_unsigned > 1 || is_long > 1 || is_long_long > 1) {
        velo_log_token_err(in, VELO_DIAG_CODE_C_INTEGER_SUFFIXES_NOT_UNIQUE);
        return 0;
    }

    out->type = VELO_C_TOK_INTEGER_CONSTANT;
    out->constant.u = (uint64_t)value;
    out->int_base = base;
    out->int_const_flags = 0;
    if(is_unsigned) {
        out->int_const_flags |= VELO_C_TOK_INT_SUF_U;
    }
    if(is_long) {
        out->int_const_flags |= VELO_C_TOK_INT_SUF_L;
    }
    if(is_long_long) {
        out->int_const_flags |= VELO_C_TOK_INT_SUF_LL;
    }

    //emit warning if the integer constant was too large
    if(oor) {
        velo_log_token_warn(in, VELO_DIAG_CODE_C_INTEGER_LITERAL_OUT_OF_RANGE);
    }
    return 1;
}

static inline int32_t _convert_float(const velo_c_token_t *in, const char *str, velo_c_token_t *out) {
    
    //we use the in token as a template
    *out = *in;

    errno = 0;

    char *end;
    char suffix = str[in->str_len - 1];
    ptrdiff_t number_part_len = in->str_len;
    switch(suffix) {

        //float
        case 'f':
        case 'F': {
            out->type = VELO_C_TOK_FLOAT_CONSTANT;
            out->constant.f = strtof(str, &end);
            number_part_len--;
            break;
        }

        //long double
        case 'l':
        case 'L': {
            out->type = VELO_C_TOK_LONG_DOUBLE_CONSTANT;
            out->constant.ld = strtold(str, &end);
            number_part_len--;
            break;
        }

        //double
        default: {
            out->type = VELO_C_TOK_DOUBLE_CONSTANT;
            out->constant.d = strtod(str, &end);
            break;
        }
    }

    if(end == str || end - str != number_part_len) {
        velo_log_token_err(in, VELO_DIAG_CODE_C_INVALID_FLOAT_LITERAL);
        return 0;
    }

    if(errno == ERANGE) {
        velo_log_token_warn(in, VELO_DIAG_CODE_C_FLOAT_LITERAL_OUT_OF_RANGE);
        return 1;
    }

    return 1;
}

int32_t velo_c_convert_pp_number(const velo_c_token_t *in, velo_c_token_t *out) {
    char cpy_s[256];
    char *cpy_h = NULL;
    char *cpy = NULL;
    int32_t res = 0;

    //this should never happen, but just in case
    if(in->str_len == 0) {
        velo_log_err(VELO_DIAG_CODE_MALFORMED_TOKEN, "zero length float literal token");
        goto cleanup;
    }

    //allocate temprary copy buffer
    if(in->str_len >= sizeof(cpy_s)) {
        cpy_h = malloc(in->str_len + 1);
        cpy = cpy_h;
    } else {
        cpy = cpy_s;
    }
    if(!cpy) {
        velo_log_err(VELO_DIAG_CODE_OUT_OF_MEMORY, "failed to allocate temporary number buffer");
        goto cleanup;
    }

    //copy the string
    memcpy(cpy, in->str, in->str_len);
    cpy[in->str_len] = 0;

    int32_t is_hex = cpy[0] == '0' && (cpy[1] == 'x' || cpy[1] == 'X');
    if(strpbrk(cpy, is_hex ? ".pP" : ".eE")) {

        //a hex float has to have an exponent
        if(is_hex && !strpbrk(cpy, "pP")) {
            velo_log_token_err(in, VELO_DIAG_CODE_C_INVALID_FLOAT_LITERAL);
            res = 0;
        } else {
            res = _convert_float(in, cpy, out);
        }
    } else {
        res = _convert_integer(in, cpy, out);
    }

cleanup:
    free(cpy_h);
    return res;
}

velo_c_token_t *velo_c_convert_tokens(const char *filename, const velo_c_token_t *in) {
    velo_c_token_t *out = NULL;

    int32_t passed = 1;
    for(size_t i = 0; i < velo_arr_len(in); i++) {
        velo_c_token_t tok = in[i];

        switch(tok.type) {

            case VELO_C_TOK_PP_NUMBER: {
                velo_c_token_t num;
                if(velo_c_convert_pp_number(&tok, &num)) {
                    if(!velo_arr_push(out, num)) {
                        velo_log_err(VELO_DIAG_CODE_OUT_OF_MEMORY, "out of memory converting tokens for \"%s\"", filename);
                        goto err;
                    }
                } else {
                    passed = 0;
                }
                break;
            }

            case VELO_C_TOK_PP_OTHER: {
                velo_log_token_err(&tok, VELO_DIAG_CODE_C_INVALID_TOKEN);
                break;
            }

            default: {
                if(!velo_arr_push(out, tok)) {
                    velo_log_err(VELO_DIAG_CODE_OUT_OF_MEMORY, "out of memory converting tokens for \"%s\"", filename);
                    goto err;
                }
                break;
            }
        }
    }

    if(!passed) {
        goto err;
    }

    return out;
err:
    velo_arr_free(out);
    return NULL;
}
