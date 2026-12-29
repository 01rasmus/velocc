#include <stdint.h>
#include <ctype.h>
#include <string.h>
#include "common/diagnostics/codes.h"
#include "common/diagnostics/log.h"
#include "common/text/unicode.h"
#include "common/text/str.h"
#include "common/mem/mem.h"
#include "token.h"

typedef struct velo_c_token_match_t {
    const char *match;
    velo_c_token_type_t type;
} velo_c_token_match_t;

#define tok_add(TYPE, LEN) \
    velo_mem_vpush(tokens, ((velo_c_token_t){ .file = filename, .type = (TYPE), .str = c, .str_len = (LEN), .col = col, .line = line }))

#define tok_match(MATCH, TYPE) \
    { .match = (MATCH), .type = (TYPE) }

#define cur_advance(AMOUNT) \
    size_t cpy_line = line; \
    size_t cpy_col = col; \
    if(!velo_str_advance_cur(c, (AMOUNT), &line, &col)) { \
        velo_log_err(VELO_DIAG_CODE_CAN_NOT_ADVANCE_CURSOR, "failed to advance cursor from %s:%zu:%zu", filename, cpy_line, cpy_col); \
        goto err; \
    } \
    c += (AMOUNT);

static const velo_c_token_match_t punctuator_matches[] = {

    //4 lengthed matches
    tok_match("%:%:", VELO_C_TOK_HASH_HASH),

    //3 lengthed matches
    tok_match("<<=", VELO_C_TOK_LESS_LESS_EQ),
    tok_match(">>=", VELO_C_TOK_GREAT_GREAT_EQ),
    tok_match("...", VELO_C_TOK_DOT_DOT_DOT),

    //2 lengthed matches
    tok_match("->", VELO_C_TOK_DASH_RARROW),
    tok_match("++", VELO_C_TOK_PLUS_PLUS),
    tok_match("--", VELO_C_TOK_DASH_DASH),
    tok_match("<<", VELO_C_TOK_LESS_LESS),
    tok_match(">>", VELO_C_TOK_GREAT_GREAT),
    tok_match("<=", VELO_C_TOK_LESS_EQ),
    tok_match(">=", VELO_C_TOK_GREAT_EQ),
    tok_match("==", VELO_C_TOK_EQ_EQ),
    tok_match("!=", VELO_C_TOK_BANG_EQ),
    tok_match("&&", VELO_C_TOK_AND_AND),
    tok_match("||", VELO_C_TOK_BAR_BAR),
    tok_match("*=", VELO_C_TOK_STAR_EQ),
    tok_match("/=", VELO_C_TOK_SLASH_EQ),
    tok_match("%=", VELO_C_TOK_PERCENT_EQ),
    tok_match("+=", VELO_C_TOK_PLUS_EQ),
    tok_match("-=", VELO_C_TOK_DASH_EQ),
    tok_match("&=", VELO_C_TOK_AND_EQ),
    tok_match("^=", VELO_C_TOK_UPARR_EQ),
    tok_match("|=", VELO_C_TOK_BAR_EQ),
    tok_match("##", VELO_C_TOK_HASH_HASH),
    tok_match("<:", VELO_C_TOK_BRACKET_OPEN),
    tok_match(":>", VELO_C_TOK_BRACKET_CLOSE),
    tok_match("<%", VELO_C_TOK_CURLY_OPEN),
    tok_match("%>", VELO_C_TOK_CURLY_CLOSE),
    tok_match("%:", VELO_C_TOK_HASH),

    //1 lengthed matches
    tok_match("[", VELO_C_TOK_BRACKET_OPEN),
    tok_match("]", VELO_C_TOK_BRACKET_CLOSE),
    tok_match("(", VELO_C_TOK_PAREN_OPEN),
    tok_match(")", VELO_C_TOK_PAREN_CLOSE),
    tok_match("{", VELO_C_TOK_CURLY_OPEN),
    tok_match("}", VELO_C_TOK_CURLY_CLOSE),
    tok_match(".", VELO_C_TOK_DOT),
    tok_match("&", VELO_C_TOK_AND),
    tok_match("*", VELO_C_TOK_STAR),
    tok_match("+", VELO_C_TOK_PLUS),
    tok_match("-", VELO_C_TOK_DASH),
    tok_match("~", VELO_C_TOK_TILDE),
    tok_match("!", VELO_C_TOK_BANG),
    tok_match("/", VELO_C_TOK_SLASH),
    tok_match("%", VELO_C_TOK_PERCENT),
    tok_match("<", VELO_C_TOK_LESS),
    tok_match(">", VELO_C_TOK_GREAT),
    tok_match("^", VELO_C_TOK_UPARR),
    tok_match("|", VELO_C_TOK_BAR),
    tok_match("?", VELO_C_TOK_QUESTION),
    tok_match(":", VELO_C_TOK_COLON),
    tok_match(";", VELO_C_TOK_SEMICOLON),
    tok_match("=", VELO_C_TOK_EQ),
    tok_match(",", VELO_C_TOK_COMMA),
    tok_match("#", VELO_C_TOK_HASH),
};

_Static_assert(sizeof(punctuator_matches) / sizeof(*punctuator_matches) == 54, "Expected 54 C17 punctuators");

static inline int is_horizontal_space(char c) {
    return c == ' ' || c == '\t' || c == '\v' || c == '\f';
}

size_t parse_identifier(const char *c) {
    const char *start = c;
    do {

        uint32_t unicode;
        size_t len = velo_unicode_decode(c, &unicode);
        if(len == 0) {
            break;
        }

        if(!velo_unicode_is_valid_indent(unicode, c == start, len)) {
            break;
        }

        c += len;
    } while(1);

    return c - start;
}

size_t parse_number(const char *c) {
    const char *start = c;

    while(*c) {
        char curr = *c;
        char next = *(c + 1);
        if((curr == 'e' || curr == 'E' || curr == 'p' || curr == 'P') && (next == '+' || next == '-')) {
            c += 2;
            continue;
        }

        if(isalnum((unsigned char)curr) || curr == '.' || curr == '_') {
            c++;
            continue;
        }

        break;
    }

    return c - start;
}

size_t parse_string(const char *c, int32_t *out_passed) {
    const char *start = c;
    *out_passed = 1;
    
    c++;
    while(1) {
        char curr = *c;

        if(curr == '\0' || curr == '\n' || curr == '\r') {
            *out_passed = 0;
            break;
        }

        if(curr == '"') {
            c++;
            break;
        }

        if(curr == '\\') {
            char next = *(c + 1);
            if(next == '\0' || next == '\n' || next == '\r') {
                *out_passed = 0;
                c+=1;
                break;
            }

            c += 2;
            continue;
        }
        c++;
    }

    return c - start;
}

size_t parse_spaces(const char *c) {
    const char *start = c;
    while(is_horizontal_space(*c)) {
        c++;
    }
    return c - start;
}

size_t parse_comment(const char *c) {
    const char *start = c;
    c++;

    switch(*c) {
        case '/': {
            do {
                if(!(*c)) {
                    break;
                }

                size_t len = velo_str_is_newline(c);
                if(len) {
                    c += len;
                    break;
                }
                c++;
            } while (1);
            break;
        }
        case '*': {
            do {
                if(!*c) {
                    break;
                }
                if(c[0] == '*' && c[1] == '/') {
                    c += 2;
                    break;
                }
                c++;
            } while(1);
            break;
        }
        default:
            return 0;
    }

    return c - start;
}

size_t parse_header_name(const char *c, char stop_char) {
    const char *start = c++;
    while(*c) {
        if(*c == '\n') {
            break;
        }

        if(*c == stop_char) {
            c++;
            break;
        }
        c++;
    }
    return c - start;
}

velo_c_token_t *velo_c_tokenize(const char *filename, const char *content, velo_mem_ctx_t *translation_unit_mem_ctx) {
    velo_c_token_t *tokens = velo_mem_valloc(translation_unit_mem_ctx, sizeof(velo_c_token_t));
    int32_t pass = 1;

    velo_c_parse_mode_t mode = VELO_C_PARSE_MODE_NORMAL;
    size_t col = 1;
    size_t line = 1;
    const char *c = content;
    while(*c) {
        char ch = *c;

        //check spaces
        if(is_horizontal_space(ch)) {
            size_t len = parse_spaces(c);
            tok_add(VELO_C_TOK_SPACE, len);
            cur_advance(len);
            continue;
        }

        //check new lines
        size_t newline_len = velo_str_is_newline(c);
        if(newline_len) {
            tok_add(VELO_C_TOK_NEWLINE, newline_len);
            cur_advance(newline_len);

            //reset the mode to normal.
            //a macro define ends at a new line
            mode = VELO_C_PARSE_MODE_NORMAL;
            continue;
        }

        //check comments
        if(ch == '/' && (c[1] == '/' || c[1] == '*')) {
            size_t len = parse_comment(c);
            cur_advance(len);
            continue;
        }

        //check header names
        if(mode == VELO_C_PASRE_MODE_HEADER_NAME) {
            if(ch == '<') {
                size_t len = parse_header_name(c, '>');
                tok_add(VELO_C_TOK_PP_H_HEADER_NAME, len);
                cur_advance(len);
                continue;
            } else if(ch == '"') {
                size_t len = parse_header_name(c, '"');
                tok_add(VELO_C_TOK_PP_Q_HEADER_NAME, len);
                cur_advance(len);
                continue;
            }
        }

        //check character literal

        //check string literal
        if(ch == '"') {
            int32_t str_passed;
            size_t len = parse_string(c, &str_passed);
            if(!str_passed) {
                velo_log_token_underlined(VELO_LOG_TYPE_ERROR, VELO_DIAG_CODE_C_UNTERMINATED_STRING_LITERAL, line, col, filename, c, len, NULL);
                pass = 0;
            }
            tok_add(VELO_C_TOK_STRING, len);
            cur_advance(len);
            continue;
        }

        //check identifiers
        uint32_t unicode;
        size_t dec_bytes = velo_unicode_decode(c, &unicode);
        if(dec_bytes) {
            if(velo_unicode_is_valid_indent(unicode, 1, dec_bytes)) {
                size_t len = parse_identifier(c);
                tok_add(VELO_C_TOK_IDENTIFIER, len);

                //check if we are in macro mode and the identifier was "include"
                //then we set the mode to header mode, that means that we can now
                //read h-char-sequence and q-char-sequence tokens
                const char *match = "include";
                size_t match_len = strlen(match);
                if(mode == VELO_C_PARSE_MODE_MACRO && len == match_len && strncmp(match, c, match_len) == 0) {
                    mode = VELO_C_PASRE_MODE_HEADER_NAME;
                }

                //lastly, advance the cursor
                cur_advance(len);
                continue;
            }
        }

        //check number literal
        if(isdigit((unsigned char)ch) || (ch == '.' && isdigit((unsigned char)c[1]))) {
            size_t len = parse_number(c);
            tok_add(VELO_C_TOK_PP_NUMBER, len);
            cur_advance(len);
            continue;
        }

        //check punctuators
        size_t found_match = 0;
        size_t punct_index = 0;
        for(size_t i = 0; i < sizeof(punctuator_matches) / sizeof(*punctuator_matches); i++) {
            size_t str_len = strlen(punctuator_matches[i].match);
            if(strncmp(punctuator_matches[i].match, c, str_len) == 0) {
                tok_add(punctuator_matches[i].type, str_len);
                found_match = str_len;
                punct_index = i;
                break;
            }
        }
        if(found_match) {
            cur_advance(found_match);

            //check if the punctuator was a hash, then we set the mode to macro
            if(punctuator_matches[punct_index].type == VELO_C_TOK_HASH) {
                mode = VELO_C_PARSE_MODE_MACRO;
            }
            continue;
        }

        //unknown token
        size_t char_len = velo_unicode_decode(c, &unicode);
        tok_add(VELO_C_TOK_PP_OTHER, char_len);
        cur_advance(char_len);
    }
    
    tok_add(VELO_C_TOK_EOF, 0);
    
    if(!pass) {
        goto err;
    }

    return tokens;
err:
    return NULL;
}

const velo_c_token_t *velo_c_tok_stream_next(const velo_c_token_t *stream, int32_t skip_spaces, int32_t skip_newlines) {
    while(1) {
        if(stream->type == VELO_C_TOK_EOF) {
            break;
        }
        stream++;
        if(skip_spaces && stream->type == VELO_C_TOK_SPACE) {
            continue;
        }
        if(skip_newlines && stream->type == VELO_C_TOK_NEWLINE) {
            continue;
        }
        break;
    }
    return stream;
}

const velo_c_token_t *velo_c_tok_stream_next_line(const velo_c_token_t *stream) {
    while(1) {
        if(stream->type == VELO_C_TOK_EOF) {
            break;
        }
        if(stream->type == VELO_C_TOK_NEWLINE) {
            break;
        }
        stream++;
    }
    return stream;
}

int32_t velo_c_tok_is_type(const velo_c_token_t *tok, velo_c_token_type_t type) {
    if(!tok) {
        return 0;
    }
    return tok->type == type;
}

int32_t velo_c_tok_is_ident(const velo_c_token_t *tok, const char *str) {
    if(tok->type != VELO_C_TOK_IDENTIFIER) {
        return 0;
    }
    if(tok->str_len != strlen(str)) {
        return 0;
    }
    if(strncmp(tok->str, str, tok->str_len) != 0) {
        return 0;
    }
    return 1;
}

void velo_c_tok_print(const velo_c_token_t *stream) {
    for(const velo_c_token_t *tok = stream; tok->type != VELO_C_TOK_EOF; tok++) {
        printf("%.*s", (int)tok->str_len, tok->str);
    }
}
