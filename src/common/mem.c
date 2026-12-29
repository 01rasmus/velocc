#include "diagnostic.h"
#include "log.h"
#include "arr.h"
#include "mem.h"

#define GET_HEADER(PTR) \
    (((velo_mem_alloc_header_t *)(PTR)) - 1)

velo_mem_ctx_t *velo_mem_ctx_new() {
    velo_mem_ctx_t *new = malloc(sizeof(velo_mem_ctx_t));
    if(!new) {
        velo_panic(VELO_DIAG_CODE_OUT_OF_MEMORY);
    }
    new->allocations = NULL;
    return new;
}

void *velo_mem_alloc(velo_mem_ctx_t *ctx, size_t size) {
    size_t new_size = sizeof(velo_mem_alloc_header_t) + size;
    velo_mem_alloc_header_t *data = malloc(new_size);
    if(!data) {
        velo_panic(VELO_DIAG_CODE_OUT_OF_MEMORY);
    }
    if(!velo_arr_push(ctx->allocations, data)) {
        velo_panic(VELO_DIAG_CODE_OUT_OF_MEMORY);
    }
    data->index = velo_arr_len(ctx->allocations) - 1;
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

void velo_mem_free_one(velo_mem_ctx_t *ctx, void *ptr) {
    if(!ptr) {
        return;
    }
    velo_mem_alloc_header_t *header = GET_HEADER(ptr);
    int64_t index = header->index;
    free(ctx->allocations[index]);

    if(velo_arr_len(ctx->allocations) > 1) {
        velo_mem_alloc_header_t *last = GET_HEADER(velo_arr_pop(ctx->allocations));
        last->index = index;
        ctx->allocations[index] = last;
    } else {
        velo_arr_pop(ctx->allocations);
    }
}

void velo_mem_free(velo_mem_ctx_t *ctx) {
    if(!ctx) {
        return;
    }
    
    for(size_t i = 0; i < velo_arr_len(ctx->allocations); i++) {
        free(ctx->allocations[i]);
    }
    velo_arr_free(ctx->allocations);
    free(ctx);
}
