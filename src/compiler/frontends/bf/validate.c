#include "common/diagnostics/log.h"
#include "validate.h"
#include "token.h"

int32_t velo_bf_validate_tokens(velo_bf_token_t *tokens, velo_mem_ctx_t *translation_unit_mem_ctx) {
    int32_t res = 1;
    size_t *brackets = velo_mem_valloc(translation_unit_mem_ctx, sizeof(size_t));

    for(size_t i = 0; i < velo_mem_vlen(tokens); i++) {
        velo_bf_token_t *tok = &tokens[i];

        if(tok->type == VELO_BF_TOK_BRACKET_OPEN) {
            velo_mem_vpush(brackets, i);
        } else if(tok->type == VELO_BF_TOK_BRACKET_CLOSE) {

            if(velo_mem_vlen(brackets)) {
                velo_mem_vpop(brackets);
            } else {
                res = 0;
                velo_log_token_err(tok, VELO_DIAG_CODE_BF_CLOSING_UNOPENED_BRACKET);
            }
        }
    }

    for(size_t i = 0; i < velo_mem_vlen(brackets); i++) {
        velo_log_token_err(&tokens[brackets[i]], VELO_DIAG_CODE_BF_UNCLOSED_BRACKET);
        res = 0;
    }

    return res;
}
