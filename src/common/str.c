#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>
#include "str.h"

typedef struct velo_unicode_code_range_t {
    uint32_t start;
    uint32_t end;
} velo_unicode_code_range_t;

static inline int32_t unicode_inside_range(uint32_t unicode, const velo_unicode_code_range_t *ranges, size_t n) {
    for(size_t i = 0; i < n; i++) {
        if(unicode >= ranges[i].start && unicode <= ranges[i].end) {
            return 1;
        }
    }
    return 0;
}

/*
    allowed universal character names for identifiers

    Annex D (D.1) from the C17 standard
*/
static const velo_unicode_code_range_t d1[] = {
    { .start = 0x00a8, .end = 0x00a8 },
    { .start = 0x00AA, .end = 0x00AA },
    { .start = 0x00AD, .end = 0x00AD },
    { .start = 0x00AF, .end = 0x00AF },
    { .start = 0x00B2, .end = 0x00B5 },
    { .start = 0x00B7, .end = 0x00BA },
    { .start = 0x00BC, .end = 0x00BE },
    { .start = 0x00C0, .end = 0x00D6 },
    { .start = 0x00D8, .end = 0x00F6 },
    { .start = 0x00F8, .end = 0x00FF },
    { .start = 0x0100, .end = 0x167F },
    { .start = 0x1681, .end = 0x180D },
    { .start = 0x180F, .end = 0x1FFF },
    { .start = 0x200B, .end = 0x200D },
    { .start = 0x202A, .end = 0x202E },
    { .start = 0x203F, .end = 0x2040 },
    { .start = 0x2054, .end = 0x2054 },
    { .start = 0x2060, .end = 0x206F },
    { .start = 0x2070, .end = 0x218F },
    { .start = 0x2460, .end = 0x24FF },
    { .start = 0x2776, .end = 0x2793 },
    { .start = 0x2C00, .end = 0x2DFF },
    { .start = 0x2E80, .end = 0x2FFF },
    { .start = 0x3004, .end = 0x3007 },
    { .start = 0x3021, .end = 0x302F },
    { .start = 0x3031, .end = 0x303F },
    { .start = 0x3040, .end = 0xD7FF },
    { .start = 0xF900, .end = 0xFD3D },
    { .start = 0xFD40, .end = 0xFDCF },
    { .start = 0xFDF0, .end = 0xFE44 },
    { .start = 0xFE47, .end = 0xFFFD },
    { .start = 0x10000, .end = 0x1FFFD },
    { .start = 0x20000, .end = 0x2FFFD },
    { .start = 0x30000, .end = 0x3FFFD },
    { .start = 0x40000, .end = 0x4FFFD },
    { .start = 0x50000, .end = 0x5FFFD },
    { .start = 0x60000, .end = 0x6FFFD },
    { .start = 0x70000, .end = 0x7FFFD },
    { .start = 0x80000, .end = 0x8FFFD },
    { .start = 0x90000, .end = 0x9FFFD },
    { .start = 0xA0000, .end = 0xAFFFD },
    { .start = 0xB0000, .end = 0xBFFFD },
    { .start = 0xC0000, .end = 0xCFFFD },
    { .start = 0xD0000, .end = 0xDFFFD },
    { .start = 0xE0000, .end = 0xEFFFD }
};

/*
    universal characters that are disallowed as
    a first character in identifiers

    Annex D (D.2) from the C17 standard
*/
static const velo_unicode_code_range_t d2[] = {
    { .start = 0x0300, .end = 0x036F },
    { .start = 0x1DC0, .end = 0x1DFF },
    { .start = 0x20D0, .end = 0x20FF },
    { .start = 0xFE20, .end = 0xFE2F }
};

char *velo_str_from_file(const char *path, const char **out_err) {
    errno = 0;
    FILE *file = NULL;
    char *content = NULL;

    file = fopen(path, "rb");
    if(!file) {
        goto err;
    }

    fseek(file, 0, SEEK_END);
    size_t length = ftell(file) + 1;
    fseek(file, 0, SEEK_SET);
    content = malloc(length);
    if(!content) {
        goto err;
    }
    fread(content, 1, length, file);
    fclose(file);
    content[length - 1] = '\0';
    return content;
err:
    if(file) {
        fclose(file);
    }
    free(content);

    if(out_err && errno) {
        *out_err = strerror(errno);
    }
    return NULL;
}

int velo_str_ends_with(const char *str, const char *match) {
    size_t len_m = strlen(match);
    size_t len_s = strlen(str);
    if(len_s < len_m) {
        return 0;
    }
    return strcmp(str + (len_s - len_m), match) == 0;
}

int32_t velo_char_is_valid_ident(uint32_t unicode, int32_t initial, size_t original_bytes) {

    // c17 6.4.3. reject UCN below 0x00a0
    if(original_bytes > 4 && unicode < 0xa0) {
        return 0;
    }

    if(unicode == '_' || (unicode >= 'a' && unicode <= 'z') || (unicode >= 'A' && unicode <= 'Z')) {
        return 1;
    }

    if(unicode >= '0' && unicode <= '9') {
        return !initial;
    }

    //check if Annex D codepoints
    if(!unicode_inside_range(unicode, d1, sizeof(d1) / sizeof(*d1))) {
        return 0;
    }

    if(!initial) {
        return 1;
    }

    return !unicode_inside_range(unicode, d2, sizeof(d2) / sizeof(*d2));
}

static inline uint8_t hex_char_to_u8(uint8_t ch) {
    if(ch >= '0' && ch <= '9') {
        return ch - '0';
    }
    if(ch >= 'a' && ch <= 'f') {
        return ch - 'a' + 10;
    }
    if(ch >= 'A' && ch <= 'F') {
        return ch - 'A' + 10;
    }
    return 0;
}

size_t velo_unicode_decode(const char *str, uint32_t *unicode) {

    uint8_t first = (uint8_t)str[0];
    uint8_t second = (uint8_t)str[1];
    if(!first) {
        return 0;
    }

    /**
     * first try to decode \u and \U characters
     */
    if(first == '\\' && (second == 'u' || second == 'U')) { //if first isn't null here, that means that the second is a valid character of the string (since the string is null terminated it would be \0 on worst case)
        size_t amount = second == 'u' ? 4 : 8;

        uint32_t code = 0;
        for(size_t i = 0; i < amount; i++) {
            uint8_t c = (uint8_t)str[i + 2];
            if(!isxdigit(c)) { //also exits on null terminator
                return 0;
            }

            code = (code << 4) | hex_char_to_u8(c);
        }
        *unicode = code;
        return amount + 2;
    }

    /**
     * otherwise decode utf8-encoded characters
     */

    //1 byte characters
    if(first <= 0x7f) {
        *unicode = (uint32_t)first;
        return 1;
    }

    //multi byte
    size_t bytes = 0;
    if(first >= 0xc2 && first <= 0xdf) {
        bytes = 2;
    } else if(first >= 0xe0 && first <= 0xef) {
        bytes = 3;
    } else if(first >= 0xf0 && first <= 0xf4) {
        bytes = 4;
    } else {
        return 0;
    }

    uint32_t code = first & (0x7f >> bytes);
    for(size_t i = 1; i < bytes; i++) {
        uint8_t next = (uint8_t)str[i];
        if((next & 0xc0) != 0x80) { //also exits if it encounters the null terminator of the string
            return 0;
        }
        code = (code << 6) | (next & 0x3f);
    }

    //check for invalid codepoints
    int32_t valid = code <= 0xd7ff || (code >= 0xe000 && code <= 0x10ffff);
    if(!valid) {
        return 0;
    }

    //check for overlong
    if((bytes == 3 && code < 0x800) || (bytes == 4 && code < 0x10000)) {
        return 0;
    }

    *unicode = code;
    return bytes;
}

uint64_t velo_mem_fnv1a_hash(const void *src, size_t n) {
    uint64_t hash = 0xcbf29ce484222325;
    for(size_t i = 0; i < n; i++) {
        hash ^= (uint64_t)((uint8_t *)src)[i];
        hash *= 0x100000001b3;
    }
    return hash;
}

uint64_t velo_str_fnv1a_hash(const char *str) {
    return velo_mem_fnv1a_hash(str, strlen(str));
}

size_t velo_str_is_newline(const char *c) {
    if(strncmp(c, "\r\n", 2) == 0) {
        return 2;
    }
    if(c[0] == '\r' || c[0] == '\n') {
        return 1;
    }
    return 0;
}

size_t velo_str_advance_cur(const char *str, size_t amount, size_t *line, size_t *col) {
    const char *const end = str + amount;
    const char *c = str;
    while(c != end) {

        //we should not expect EOF here
        if(!*c) {
            return 0;
        }

        size_t newline = velo_str_is_newline(c);
        if(newline) {
            (*line)++;
            *col = 1;
            c += newline;
            continue;
        }

        (*col)++;
        c++;
    }

    ptrdiff_t diff = c - str;
    return diff == amount ? diff : 0;
}

char *velo_str_cpy(const char *str) {
    if(!str) {
        return NULL;
    }
    size_t len = strlen(str) + 1;
    char *cpy = malloc(len);
    if(!cpy) {
        return NULL;
    }
    return memcpy(cpy, str, len);
}
