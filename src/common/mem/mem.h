#pragma once
#include <stdlib.h>
#include "align.h"
/*
    this file contains an implementation of a contained
    memory management system. the idea is that it should
    work as an arena allocator where you allocate as much
    as you need, and then you can free it all at once.

    the `velo_mem_free` frees all the memory that was allocated
    at once, including the vector functions

    internally it uses malloc and realloc, and if one of them
    should ever fail by returning NULL, the program exits and
    puts out an error code (out of memory). a compiler does not
    really benefit from trying to recover from this, so it panics
    instead
*/

#define VELO_MEM_DEFAULT_CAP        16

typedef struct velo_mem_ctx_t velo_mem_ctx_t;

typedef union velo_mem_alloc_header_t {
    int64_t index;
    velo_max_align_t _;
} velo_mem_alloc_header_t;

typedef union velo_mem_vec_header_t {
    struct {
        velo_mem_ctx_t *ctx;
        size_t type_size;
        size_t capacity;
        size_t length;
    };
    velo_max_align_t _;
} velo_mem_vec_header_t;

typedef struct velo_mem_ctx_t {
    void **allocations;
    size_t capacity;
    size_t len;
} velo_mem_ctx_t;

/* 
    -- raw memory api --

    these functions should only be used for short lived
    scenarios where you dont need a whole managed memory
    context. these need to be manually freed
*/

void *velo_mem_raw_alloc(size_t size);
void velo_mem_raw_free(void *ptr);

/* 
    -- basic api --

    these functions make it easier to manage a lot of
    allocations together in a managed and shared context.
    all of the allocated memory can be deallocated with
    one function.
 */

velo_mem_ctx_t *velo_mem_ctx_new();
void *velo_mem_alloc(velo_mem_ctx_t *ctx, size_t size);
void *velo_mem_calloc(velo_mem_ctx_t *ctx, size_t nmemb, size_t size);
void *velo_mem_realloc(velo_mem_ctx_t *ctx, void *old, size_t new_size);
void *velo_mem_copy(velo_mem_ctx_t *ctx, void *source, size_t size);
char *velo_mem_strcpy(velo_mem_ctx_t *ctx, const char *str);
char *velo_mem_strncpy(velo_mem_ctx_t *ctx, const char *str, size_t str_len);
char *velo_mem_sprintf(velo_mem_ctx_t *ctx, const char *format, ...);
void velo_mem_free(velo_mem_ctx_t *ctx);

/*
    -- vector api --

    to be able to also have managed arrays
    and dictionaries, it is also possible
    to create a vector inside the memory
    context that is completely managed.
    the vector is freed as the context is,
    similarily to how all of the other normal
    allocation functions are
*/

#define velo_mem_vheader(VEC) \
    (((velo_mem_vec_header_t *)(VEC)) - 1)

#define velo_mem_valloc(CTX, TYPE_SIZE) \
    _velo_mem_valloc((CTX), VELO_MEM_DEFAULT_CAP, TYPE_SIZE)

#define velo_mem_vins(VEC, VALUE, CMPR) \
    ((VEC) = _velo_mem_vins((VEC), (void *)(VALUE), (CMPR)))

#define velo_mem_vpush(VEC, VALUE) \
    ((VEC) = _velo_mem_vresize((VEC)), (VEC)[velo_mem_vheader(VEC)->length++] = (VALUE))
    
#define velo_mem_vpop(VEC) \
    ((VEC)[--(velo_mem_vheader(VEC)->length)])

#define velo_mem_vdel(VEC, KEY, CMPR) \
    _velo_mem_vdel((VEC), (KEY), (CMPR))
    
#define velo_mem_vfind(VEC, KEY, CMPR) \
    (bsearch((KEY), (VEC), velo_mem_vheader((VEC))->length, sizeof(*(VEC)), (CMPR)))

#define velo_mem_vclear(VEC) \
    (velo_mem_vheader(VEC)->length = 0)

#define velo_mem_vset_len(VEC, LEN) \
    (velo_mem_vheader(VEC)->length = (LEN))
    
#define velo_mem_vlen(VEC) \
    (velo_mem_vheader(VEC)->length)
        
#define velo_mem_vcap(VEC) \
    (velo_mem_vheader(VEC)->capacity)

/* internal functions */

void *_velo_mem_valloc(velo_mem_ctx_t *ctx, size_t capacity, size_t type_size);
void *_velo_mem_vresize(void *vector);
void *_velo_mem_vins(void *vector, void *key, int (*comp)(const void *, const void *));
int32_t _velo_mem_vdel(void *vector, void *key, int (*comp)(const void *, const void *));
