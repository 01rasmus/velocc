#include "common/arr.h"
#include "common/log.h"
#include "validate.h"
#include "token.h"

int32_t velo_bf_validate_tokens(velo_bf_token_t *tokens) {
    int32_t res = 1;
    size_t *brackets = NULL;

    for(size_t i = 0; i < velo_arr_len(tokens); i++) {
        velo_bf_token_t *tok = &tokens[i];

        if(tok->type == VELO_BF_TOK_BRACKET_OPEN) {
            velo_arr_push(brackets, i);
        } else if(tok->type == VELO_BF_TOK_BRACKET_CLOSE) {

            if(velo_arr_len(brackets)) {
                velo_arr_pop(brackets);
            } else {
                res = 0;
                velo_log_token_err(tok, VELO_DIAG_CODE_BF_CLOSING_UNOPENED_BRACKET);
            }
        }
    }

    for(size_t i = 0; i < velo_arr_len(brackets); i++) {
        velo_log_token_err(&tokens[brackets[i]], VELO_DIAG_CODE_BF_UNCLOSED_BRACKET);
        res = 0;
    }

cleanup:
    velo_arr_free(brackets);
    return res;
}
