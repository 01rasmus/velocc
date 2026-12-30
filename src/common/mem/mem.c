#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "common/diagnostics/codes.h"
#include "common/diagnostics/log.h"
#include "binary.h"
#include "mem.h"

void *velo_mem_raw_alloc(size_t size) {
    void *ptr = malloc(size);
    if(!ptr) {
        velo_panic(VELO_DIAG_CODE_OUT_OF_MEMORY);
    }
    return ptr;
}

void velo_mem_raw_free(void *ptr) {
    free(ptr);
}

#define GET_HEADER(PTR) \
    (((velo_mem_alloc_header_t *)(PTR)) - 1)

velo_mem_ctx_t *velo_mem_ctx_new() {
    velo_mem_ctx_t *new = malloc(sizeof(velo_mem_ctx_t));
    if(!new) {
        velo_panic(VELO_DIAG_CODE_OUT_OF_MEMORY);
    }
    new->capacity = VELO_MEM_DEFAULT_CAP;
    new->len = 0;
    new->allocations = malloc(new->capacity * sizeof(void *));
    if(!new->allocations) {
        velo_panic(VELO_DIAG_CODE_OUT_OF_MEMORY);
    }
    return new;
}

void *velo_mem_alloc(velo_mem_ctx_t *ctx, size_t size) {
    size_t new_size = sizeof(velo_mem_alloc_header_t) + size;
    velo_mem_alloc_header_t *data = malloc(new_size);
    if(!data) {
        velo_panic(VELO_DIAG_CODE_OUT_OF_MEMORY);
    }

    if(ctx->len + 1 >= ctx->capacity) {
        ctx->capacity *= 2;
        ctx->allocations = realloc(ctx->allocations, ctx->capacity * sizeof(void *));
        if(!ctx->allocations) {
            velo_panic(VELO_DIAG_CODE_OUT_OF_MEMORY);
        }
    }

    int64_t new_index = ctx->len++;
    ctx->allocations[new_index] = data;
    data->index = new_index;
    return data + 1;
}

void *velo_mem_calloc(velo_mem_ctx_t *ctx, size_t nmemb, size_t size) {
    size_t total = nmemb * size;
    void *new = velo_mem_alloc(ctx, total);
    memset(new, 0, total);
    return new;
}

void *velo_mem_realloc(velo_mem_ctx_t *ctx, void *old, size_t new_size) {
    velo_mem_alloc_header_t *header = GET_HEADER(old);
    size_t size = sizeof(velo_mem_alloc_header_t) + new_size;
    velo_mem_alloc_header_t *new = realloc(header, size);
    if(!new) {
        velo_panic(VELO_DIAG_CODE_OUT_OF_MEMORY);
    }
    ctx->allocations[new->index] = new;
    return new + 1;
}

void *velo_mem_copy(velo_mem_ctx_t *ctx, void *source, size_t size) {
    void *new = velo_mem_alloc(ctx, size);
    memcpy(new, source, size);
    return new;
}

char *velo_mem_strcpy(velo_mem_ctx_t *ctx, const char *str) {
    return velo_mem_strncpy(ctx, str, strlen(str));
}

char *velo_mem_strncpy(velo_mem_ctx_t *ctx, const char *str, size_t str_len) {
    size_t allocation_size = str_len + 1;
    char *ptr = velo_mem_alloc(ctx, allocation_size);
    memcpy(ptr, str, str_len);
    ptr[str_len] = '\0';
    return ptr;
}

char *velo_mem_sprintf(velo_mem_ctx_t *ctx, const char *format, ...) {
    va_list list[2];
    va_start(list[0], format);
    va_copy(list[1], list[0]);
    size_t len = vsnprintf(NULL, 0, format, list[0]) + 1;
    char *ptr = velo_mem_alloc(ctx, len);
    vsnprintf(ptr, len, format, list[1]);
    va_end(list[0]);
    va_end(list[1]);
    return ptr;
}

// void velo_mem_free_one(velo_mem_ctx_t *ctx, void *ptr) {
//     if(!ptr) {
//         return;
//     }
//     velo_mem_alloc_header_t *header = GET_HEADER(ptr);
//     int64_t index = header->index;
//     free(ctx->allocations[index]);

//     if(ctx->len > 1) {
//         velo_mem_alloc_header_t *last = GET_HEADER(ctx->allocations[--ctx->len]);
//         last->index = index;
//         ctx->allocations[index] = last;
//     } else {
//         ctx->len--;
//     }
// }

void velo_mem_free(velo_mem_ctx_t *ctx) {
    if(!ctx) {
        return;
    }
    
    for(size_t i = 0; i < ctx->len; i++) {
        free(ctx->allocations[i]);
    }
    free(ctx->allocations);
    free(ctx);
}

void *_velo_mem_valloc(velo_mem_ctx_t *ctx, size_t capacity, size_t type_size) {
    size_t initial_size = sizeof(velo_mem_vec_header_t) + capacity * type_size;
    velo_mem_vec_header_t *header = velo_mem_alloc(ctx, initial_size);
    header->type_size = type_size;
    header->capacity = capacity;
    header->length = 0;
    header->ctx = ctx;
    return header + 1;
}

void *_velo_mem_vresize(void *vector) {
    velo_mem_vec_header_t *header = velo_mem_vheader(vector);
    if(header->length + 1 >= header->capacity) {
        header->capacity *= 2;
        size_t size = sizeof(velo_mem_vec_header_t) + header->capacity * header->type_size;
        velo_mem_vec_header_t *new_header = velo_mem_realloc(header->ctx, header, size);
        return new_header + 1;
    }
    return vector;
}

void *_velo_mem_vins(void *vector, void *key, int (*comp)(const void *, const void *)) {
    size_t item_size = velo_mem_vheader(vector)->type_size;
    size_t len = velo_mem_vheader(vector)->length;
    
    void *lower = bsearch_lower(key, vector, len, item_size, comp);
    ptrdiff_t lower_offset = lower ? ((uint8_t *)lower - (uint8_t *)vector) : 0;
    ptrdiff_t lower_index = lower_offset / item_size;
    int32_t is_new = lower_index >= len || comp(key, lower) != 0;

    if(is_new) {
        vector = _velo_mem_vresize(vector);

        //move the end if lower is not null
        if(lower_index < len) {
            size_t last_parts = len - lower_index;
            memmove((uint8_t *)vector + lower_offset + item_size, (uint8_t *)vector + lower_offset, item_size * last_parts);
        }
        velo_mem_vheader(vector)->length++;
    }

    void *insertion_point = (uint8_t *)vector + lower_offset;
    memcpy(insertion_point, key, item_size);
    return vector;
}

int32_t _velo_mem_vdel(void *vector, void *key, int (*comp)(const void *, const void *)) {
    velo_mem_vec_header_t *header = velo_mem_vheader(vector);
    size_t len = header->length;
    void *lower = bsearch(key, vector, len, header->type_size, comp);
    if(!lower) {
        return 0;
    }

    uint8_t *end = (uint8_t *)vector + len * header->type_size;
    size_t n = (end - (uint8_t *)vector) - header->type_size;
    memmove(lower, (uint8_t *)lower + header->type_size, n);
    header->length--;
    return 1;
}
