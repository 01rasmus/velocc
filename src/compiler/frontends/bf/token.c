#include <stdint.h>
#include "common/text/str.h"
#include "token.h"

#define tok_add(TYPE) \
    velo_mem_vpush(tokens, ((velo_bf_token_t){ .col = col, .line = line, .file = filename, .str = c, .str_len = 1, .type = (TYPE) }))

velo_bf_token_t *velo_bf_tokenize(const char *filename, const char *content, velo_mem_ctx_t *translation_unit_mem_ctx) {
    velo_bf_token_t *tokens = velo_mem_valloc(translation_unit_mem_ctx, sizeof(velo_bf_token_t));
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
    return NULL;
}
