#pragma once
#include <stdlib.h>

typedef struct velo_mem_alloc_header_t {
    int64_t index;
} velo_mem_alloc_header_t;

typedef struct velo_mem_ctx_t {
    void **allocations;
} velo_mem_ctx_t;

velo_mem_ctx_t *velo_mem_ctx_new();
void *velo_mem_alloc(velo_mem_ctx_t *ctx, size_t size);
void *velo_mem_calloc(velo_mem_ctx_t *ctx, size_t nmemb, size_t size);
void *velo_mem_realloc(velo_mem_ctx_t *ctx, void *old, size_t new_size);
void velo_mem_free_one(velo_mem_ctx_t *ctx, void *ptr);
void velo_mem_free(velo_mem_ctx_t *ctx);
