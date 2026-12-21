#include <inttypes.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include "unicode.h"
#include "str.h"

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

        size_t char_width = velo_unicode_byte_width(c);
        if(char_width == 0) {
            char_width = 1;
        }
        
        (*col)++;
        c += char_width;
    }

    ptrdiff_t diff = c - str;
    return diff == amount ? diff : 0;
}

int32_t velo_str_to_i64(const char *str, int64_t *out) {
    errno = 0;
    char *end;
    intmax_t i = strtoimax(str, &end, 0);
    if(*end != '\0') {
        return 0;
    }
    if(errno == ERANGE) {
        return 0;
    }
    if(i > INT64_MAX || i < INT64_MIN) {
        return 0;
    }
    
    *out = (int64_t)i;
    return 1;
}
