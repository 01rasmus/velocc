#include <stdint.h>
#include "common/arr.h"
#include "common/log.h"
#include "common/str.h"
#include "token.h"

#define tok_add(TYPE) \
    if(!velo_arr_push(tokens, ((velo_bf_token_t){ .col = col, .line = line, .file = filename, .str = c, .str_len = 1, .type = (TYPE) }))) { \
        velo_log_err(VELO_DIAG_CODE_OUT_OF_MEMORY, "out of memory parsing \"%s\"", filename); \
        pass = 0; \
    }

velo_bf_token_t *velo_bf_tokenize(const char *filename, const char *content) {
    velo_bf_token_t *tokens = NULL;
    int32_t pass = 1;

    size_t col = 1;
    size_t line = 1;
    const char *c = content;
    while(*c) {
        char ch = *c;

        switch(ch) {
            case '>': {
                tok_add(VELO_BF_TOK_ARR_RIGHT);
                c++;
                col++;
                break;
            }
            case '<': {
                tok_add(VELO_BF_TOK_ARR_LEFT);
                c++;
                col++;
                break;
            }
            case '+': {
                tok_add(VELO_BF_TOK_PLUS);
                c++;
                col++;
                break;
            }
            case '-': {
                tok_add(VELO_BF_TOK_MINUS);
                c++;
                col++;
                break;
            }
            case '.': {
                tok_add(VELO_BF_TOK_DOT);
                c++;
                col++;
                break;
            }
            case ',': {
                tok_add(VELO_BF_TOK_COMMA);
                c++;
                col++;
                break;
            }
            case '[': {
                tok_add(VELO_BF_TOK_BRACKET_OPEN);
                c++;
                col++;
                break;
            }
            case ']': {
                tok_add(VELO_BF_TOK_BRACKET_CLOSE);
                c++;
                col++;
                break;
            }
            default: {
                size_t newline_len = velo_str_is_newline(c);
                if(newline_len) {
                    c += newline_len;
                    col = 1;
                    line++;
                } else {
                    col++;
                    c++;
                }
                break;
            }
        }
    }
    
    tok_add(VELO_BF_TOK_EOF);

    if(!pass) {
        goto err;
    }

    return tokens;
err:
    velo_arr_free(tokens);
    return NULL;
}
