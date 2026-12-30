#include <inttypes.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdarg.h>
#include "common/mem/mem.h"
#include "unicode.h"
#include "str.h"

velo_file_t *velo_fopenf_rb(const char *format, ...) {
    velo_file_t *file = velo_mem_raw_alloc(sizeof(velo_file_t));
    if(!file) {
        goto err;
    }
    memset(file, 0, sizeof(*file));
    
    va_list lists[2];
    va_start(lists[0], format);
    va_copy(lists[1], lists[0]);
    
    //allocate path string
    size_t len = vsnprintf(NULL, 0, format, lists[0]);
    file->path = velo_mem_raw_alloc(len + 1);
    if(!file->path) {
        goto err;
    }
    vsnprintf(file->path, len + 1, format, lists[1]);

    //open file
    file->file = fopen(file->path, "rb");
    if(!file->file) {
        goto err;
    }

    //find directory
    size_t dir_len;
    const char *dir = strrchr(file->path, '/');
    if(dir == NULL) {
        dir = ".";
        dir_len = 1;
    } else {
        dir--;
        dir_len = dir - file->path;
    }
    file->dir = velo_mem_raw_alloc(dir_len + 1);
    if(!file->dir) {
        goto err;
    }
    snprintf(file->dir, dir_len + 1, "%.*s", (int)dir_len, file->path);

    //done
    va_end(lists[0]);
    va_end(lists[1]);
    return file;
err:
    va_end(lists[0]);
    va_end(lists[1]);
    velo_fclose(file);
    return NULL;
}

char *velo_str_from_file(velo_file_t *file, velo_mem_ctx_t *mem_ctx) {
    errno = 0;
    char *content = NULL;

    fseek(file->file, 0, SEEK_END);
    size_t length = ftell(file->file) + 1;
    fseek(file->file, 0, SEEK_SET);
    content = velo_mem_alloc(mem_ctx, length);
    if(!content) {
        goto err;
    }
    fread(content, 1, length, file->file);
    content[length - 1] = '\0';
    return content;
err:
    return NULL;
}

void velo_fclose(velo_file_t *file) {
    if(!file) {
        return;
    }

    velo_mem_raw_free(file->dir);
    velo_mem_raw_free(file->path);
    if(file->file) {
        fclose(file->file);
    }
    velo_mem_raw_free(file);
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
