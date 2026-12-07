#include <stdint.h>
#include "common/arr.h"
#include "common/log.h"
#include "common/str.h"
#include "token.h"

#define tok_add(TYPE) \
    if(!velo_arr_push(tokens, ((velo_bf_token_t){ .col = col, .line = line, .file = filename, .str = c, .str_len = 1, .type = (TYPE) }))) { \
        velo_log_err("out of memory parsing \"%s\"", filename); \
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
                tok_add(VELO_BF_TOK_PO_ARR_RIGHT);
                c++;
                col++;
                break;
            }
            case '<': {
                tok_add(VELO_BF_TOK_PO_ARR_LEFT);
                c++;
                col++;
                break;
            }
            case '+': {
                tok_add(VELO_BF_TOK_PO_PLUS);
                c++;
                col++;
                break;
            }
            case '-': {
                tok_add(VELO_BF_TOK_PO_MINUS);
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

size_t accumulate_ptr_movs(velo_bf_token_t *toks, velo_bf_token_t *out) {

    //setup
    const velo_bf_token_t *start = toks;
    out->str_len = 0;
    out->value = 0;

    //accumulate
    do {
        if(toks->type == VELO_BF_TOK_PO_ARR_LEFT) {
            out->value--;
        } else if(toks->type == VELO_BF_TOK_PO_ARR_RIGHT) {
            out->value++;
        }
        out->str_len += toks->str_len;
        toks++;
    } while(toks->type == VELO_BF_TOK_PO_ARR_LEFT || toks->type == VELO_BF_TOK_PO_ARR_RIGHT);

    out->type = VELO_BF_TOK_PTR_MOV;
    out->line = start->line;
    out->col = start->col;
    out->str = start->str;
    return toks - start;
}

size_t accumulate_movs(velo_bf_token_t *toks, velo_bf_token_t *out) {

    //setup
    const velo_bf_token_t *start = toks;
    out->str_len = 0;
    out->value = 0;

    //accumulate
    do {
        if(toks->type == VELO_BF_TOK_PO_MINUS) {
            out->value--;
        } else if(VELO_BF_TOK_PO_PLUS) {
            out->value++;
        }
        out->str_len += toks->str_len;
        toks++;
    } while(toks->type == VELO_BF_TOK_PO_MINUS || toks->type == VELO_BF_TOK_PO_PLUS);

    out->type = VELO_BF_TOK_MOV;
    out->line = start->line;
    out->col = start->col;
    out->str = start->str;
    return toks - start;
}

#define break_if_not_tok_type(TYPE, TOK) \
    if((TOK)->type != (TYPE)) { \
        break; \
    }

size_t accumulate_set(velo_bf_token_t *input, velo_bf_token_t *out) {

    *out = *input;

    int64_t span = 0;
    const velo_bf_token_t *start = input;
    do {
        velo_bf_token_t *tmp = input;
        if(span > 0) {
            break_if_not_tok_type(VELO_BF_TOK_PO_ARR_RIGHT, tmp++);
        }
        break_if_not_tok_type(VELO_BF_TOK_BRACKET_OPEN, tmp++);
        break_if_not_tok_type(VELO_BF_TOK_PO_MINUS, tmp++);
        break_if_not_tok_type(VELO_BF_TOK_BRACKET_CLOSE, tmp++);
        input = tmp;
        span++;
    } while(1);

    out->type = VELO_BF_TOK_SET;
    out->value = span;
    return input - start;
}

velo_bf_token_t *velo_bf_normalize_tokens(velo_bf_token_t *input) {
    velo_bf_token_t *tokens = NULL;

    size_t len = velo_arr_len(input);
    size_t i = 0;
    while(i < len) {
        velo_bf_token_t *tok = &input[i];

        switch(tok->type) {
            case VELO_BF_TOK_PO_ARR_LEFT:
            case VELO_BF_TOK_PO_ARR_RIGHT: {
                velo_bf_token_t new;
                i += accumulate_ptr_movs(input + i, &new);
                velo_arr_push(tokens, new);
                break;
            }

            case VELO_BF_TOK_PO_MINUS:
            case VELO_BF_TOK_PO_PLUS: {
                velo_bf_token_t new;
                i += accumulate_movs(input + i, &new);
                velo_arr_push(tokens, new);
                break;
            }

            case VELO_BF_TOK_BRACKET_OPEN: {
                velo_bf_token_t set;
                size_t len = accumulate_set(input + i, &set);
                if(len) {
                    velo_arr_push(tokens, set);
                    i += len;
                } else {
                    velo_arr_push(tokens, *tok);
                    i++;
                }
                break;
            }

            default: {
                velo_arr_push(tokens, *tok);
                i++;
                break;
            }
        }
    }

    return tokens;
err:
    velo_arr_free(tokens);
    return NULL;
}