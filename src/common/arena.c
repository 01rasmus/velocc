#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "common/arr.h"
#include "arena.h"

static int32_t _allocate_new_group(velo_arena_allocator_t *aa) {
    void *new_group = malloc(aa->total_size);
    if(!new_group) {
        goto err;
    }

    if(!velo_arr_push(aa->groups, new_group)) {
        goto err;
    }
    aa->current_offset = 0;
    aa->remaining_size = aa->total_size;
    
    return 1;
err:
    free(new_group);
    return 0;
}

velo_arena_allocator_t *velo_aa_new(size_t total_size, velo_arena_allocator_flag_t flags) {
    void *data = NULL;
    velo_arena_allocator_t *aa = malloc(sizeof(velo_arena_allocator_t));
    if(!aa) {
        goto err;
    }

    *aa = (velo_arena_allocator_t){
        .groups = NULL,
        .flags = flags,
        .total_size = total_size,
        .remaining_size = total_size,
        .current_offset = 0,
    };

    //allocate the arenasize * nmemb
    data = malloc(total_size);
    if(!data) {
        goto err;
    }

    if(!velo_arr_push(aa->groups, data)) {
        goto err;
    }
    
    return aa;
err:
    free(data);
    velo_aa_free(aa);
    return NULL;
}

void *velo_aa_alloc(velo_arena_allocator_t *aa, size_t size) {
    
    //a value larger than any group can never be allocated
    if(size > aa->total_size) {
        return NULL;
    }
    
    if(aa->remaining_size < size) {
        if((aa->flags & VELO_AA_FLAG_DYNAMIC) == VELO_AA_FLAG_DYNAMIC) {
            if(!_allocate_new_group(aa)) {
                return NULL;
            }
        } else {
            return NULL;
        }
    }
    
    //give memory
    uint8_t *current_group = aa->groups[velo_arr_len(aa->groups) - 1];
    aa->remaining_size -= size;
    void *new_ptr = current_group + aa->current_offset;
    aa->current_offset += size;
    return new_ptr;
}

void *velo_aa_calloc(velo_arena_allocator_t *aa, size_t nmemb, size_t size) {
    size_t total = size * nmemb;
    void *ptr = velo_aa_alloc(aa, total);
    if(ptr) {
        memset(ptr, 0, total);
    }
    return ptr;
}

void velo_aa_free(velo_arena_allocator_t *aa) {
    if(!aa) {
        return;
    }

    for(size_t i = 0; i < velo_arr_len(aa->groups); i++) {
        free(aa->groups[i]);
    }
    free(aa);
}
