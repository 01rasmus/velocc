#include <stdint.h>
#include <ctype.h>
#include <string.h>
#include "common/arr.h"
#include "common/log.h"
#include "token.h"

typedef struct velo_token_match_t {
    const char* match;
    velo_token_type_t type;
} velo_token_match_t;

#define tok_add(TYPE, LEN) \
    do { \
        if(!velo_arr_push(tokens, ((velo_token_t){ .file = filename, .type = (TYPE), .str = c, .str_len = (LEN) }))) { \
            velo_log_err("out of memory parsing \"%s\"", filename); \
            goto err; \
        } \
    } while(0)

#define tok_match(MATCH, TYPE) \
    { .match = (MATCH), .type = (TYPE) }

static const velo_token_match_t string_matches[] = {
    // 2 byte length tokens
    tok_match("##", VELO_TOK_HASH_HASH),

    // 1 byte length tokens
    tok_match("#", VELO_TOK_HASH),
    tok_match(";", VELO_TOK_SEMICOL),
    tok_match("(", VELO_TOK_PAREN_OPEN),
    tok_match(")", VELO_TOK_PAREN_CLOSE),
    tok_match("{", VELO_TOK_CURLY_BRACK_OPEN),
    tok_match("}", VELO_TOK_CURLY_BRACK_CLOSE),
    tok_match("<", VELO_TOK_LT),
    tok_match(">", VELO_TOK_GT),
    tok_match(".", VELO_TOK_DOT),
};

static inline int is_horizontal_space(char c) {
    return c == ' ' || c == '\t' || c == '\v' || c == '\f';
}

size_t parse_identifier(const char* c) {
    const char* start = c;
    while(*c && (isalnum((unsigned char)*c) || *c == '_')) {
        c++;
    }
    return c - start;
}

size_t parse_number(const char* c) {
    const char* start = c;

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

size_t parse_string(const char* c, int32_t* out_passed) {
    const char* start = c;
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

size_t parse_spaces(const char* c) {
    const char* start = c;
    while(is_horizontal_space(*c)) {
        c++;
    }
    return c - start;
}

velo_token_t* velo_token_parse(const char* filename, const char* content) {
    velo_token_t* tokens = NULL;
    int32_t pass = 1;

    const char* c = content;
    while(*c) {
        char ch = *c;

        //check string matches
        size_t found_match = 0;
        for(size_t i = 0; i < sizeof(string_matches) / sizeof(*string_matches); i++) {
            size_t str_len = strlen(string_matches[i].match);
            if(strncmp(string_matches[i].match, c, str_len) == 0) {
                tok_add(string_matches[i].type, str_len);
                found_match = str_len;
                break;
            }
        }
        if(found_match) {
            c += found_match;
            continue;
        }

        //check identifiers
        if(isalpha((unsigned char)ch) || ch == '_') {
            size_t len = parse_identifier(c);
            tok_add(VELO_TOK_IDENTIFIER, len);
            c += len;
            continue;
        }

        //check numbers
        if(isdigit((unsigned char)ch) || (ch == '.' && isdigit((unsigned char)c[1]))) {
            size_t len = parse_number(c);
            tok_add(VELO_TOK_PP_NUMBER, len);
            c += len;
            continue;
        }

        //check strings
        if(ch == '"') {
            int32_t str_passed;
            size_t len = parse_string(c, &str_passed);
            if(!str_passed) {
                velo_log_err("unterminated string literal \"%.*s\"\n", (int)len, c);
                pass = 0;
            }
            tok_add(VELO_TOK_STRING, len);
            c += len;
            continue;
        }

        //spaces
        if(is_horizontal_space(ch)) {
            size_t len = parse_spaces(c);
            tok_add(VELO_TOK_SPACE, len);
            c += len;
            continue;
        }

        //new lines
        if(ch == '\n' || ch == '\r') {
            size_t len = 1;
            if(ch == '\r' && c[1] == '\n') {
                len++;
            }
            c += len;
            continue;
        }

        //unknown token
        velo_log_err("invalid token \"%.*s\"\n", 1, c);
        tok_add(VELO_TOK_UNKNOWN, 1);
        pass = 0;
        c++;
    }
    
    tok_add(VELO_TOK_EOF, 0);

    if(!pass) {
        goto err;
    }

    return tokens;
err:
    velo_arr_free(tokens);
    return NULL;
}