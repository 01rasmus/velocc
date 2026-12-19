#pragma once
#include <stdint.h>
#include <stddef.h>

typedef enum velo_arena_allocator_flag_t {
    VELO_AA_FLAG_DYNAMIC = 0x1,     /* allocates new groups on demand to extend the size of the arena when needed (new groups get their size from `total_size`) */
} velo_arena_allocator_flag_t;

typedef struct velo_arena_allocator_t {
    velo_arena_allocator_flag_t flags;
    size_t total_size;
    uint8_t **groups;

    //bookkeeping
    size_t remaining_size;
    size_t current_offset;
} velo_arena_allocator_t;

velo_arena_allocator_t *velo_aa_new(size_t total_size, velo_arena_allocator_flag_t flags);

/**
  * allocates a new piece of memory and stores the pointer
  * internally. can not be freed directly. use `velo_aa_free`
  * to free all the allocated memory at once.
  *
  * returns NULL if an allocation failed, or if the
  * arena is full (given that VELO_AA_FLAG_DYNAMIC isn't set)
  */
void *velo_aa_alloc(velo_arena_allocator_t *aa, size_t size);
void *velo_aa_calloc(velo_arena_allocator_t *aa, size_t nmemb, size_t size);

/**
  * frees all the allocated memory in one go
  */
void velo_aa_free(velo_arena_allocator_t *aa);
