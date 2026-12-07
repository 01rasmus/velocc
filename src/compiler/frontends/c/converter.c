#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <errno.h>
#include "common/arr.h"
#include "common/log.h"
#include "converter.h"
#include "token.h"

_Static_assert(sizeof(uintmax_t) >= 8, "the host system has to support at least 64-bit integers");

static inline int32_t convert_integer(const velo_c_token_t *in, const char *str, velo_c_token_t *out) {
    velo_log_token_err(in, "integer conversions aren't supported yet");
    *out = *in;
    out->type = VELO_C_TOK_INTEGER_CONSTANT;
    out->value.u = 0;
    return 0;
}

static inline int32_t convert_float(const velo_c_token_t *in, const char *str, velo_c_token_t *out) {
    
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
            out->value.f = strtof(str, &end);
            number_part_len--;
            break;
        }

        //long double
        case 'l':
        case 'L': {
            out->type = VELO_C_TOK_LONG_DOUBLE_CONSTANT;
            out->value.ld = strtold(str, &end);
            number_part_len--;
            break;
        }

        //double
        default: {
            out->type = VELO_C_TOK_DOUBLE_CONSTANT;
            out->value.d = strtod(str, &end);
            break;
        }
    }

    if(end == str || end - str != number_part_len) {
        velo_log_token_err(in ,"invalid floating point number '%s'", str);
        return 0;
    }

    if(errno == ERANGE) {
        velo_log_warn("floating point constant '%s' is out of range\n", str);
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
        velo_log_err("zero length float literal token\n");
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
        velo_log_err("failed to allocate temporary number buffer\n");
        goto cleanup;
    }

    //copy the string
    memcpy(cpy, in->str, in->str_len);
    cpy[in->str_len] = 0;

    int32_t is_hex = cpy[0] == '0' && (cpy[1] == 'x' || cpy[1] == 'X');
    if(strpbrk(cpy, is_hex ? ".pP" : ".eE")) {

        //a hex float has to have an exponent
        if(is_hex && !strpbrk(cpy, "pP")) {
            velo_log_token_err(in, "invalid floating point number '%s'", cpy);
            res = 0;
        } else {
            res = convert_float(in, cpy, out);
        }
    } else {
        res = convert_integer(in, cpy, out);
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
                        velo_log_err("out of memory converting tokens for \"%s\"", filename);
                        goto err;
                    }
                } else {
                    passed = 0;
                }
                break;
            }

            case VELO_C_TOK_PP_OTHER: {
                velo_log_token_err(&tok, "invalid token '%.*s'", (int)tok.str_len, tok.str);
                break;
            }

            default: {
                if(!velo_arr_push(out, tok)) {
                    velo_log_err("out of memory converting tokens for \"%s\"", filename);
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