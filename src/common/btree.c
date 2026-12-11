#include <stdlib.h>
#include <string.h>
#include "btree.h"

void *bsearch_lower(const void *__key, const void *__base, size_t __nmemb, size_t __size, int (*comp)(const void *, const void *)) {
    ptrdiff_t mid;
    ptrdiff_t low = 0;
    ptrdiff_t high = __nmemb;
    uint8_t *bytes = (uint8_t *)__base;

    while(low < high) {
        mid = low + (high - low) / 2;

        if(comp(__key, &bytes[mid * __size]) <= 0) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }

    if(low < __nmemb && comp(&bytes[low * __size], __key) < 0) {
        low++;
    }

    return bytes + (low * __size);
}

void *bsearch_upper(const void *__key, const void *__base, size_t __nmemb, size_t __size, int (*comp)(const void *, const void *)) {
    ptrdiff_t mid;
    ptrdiff_t low = 0;
    ptrdiff_t high = __nmemb;
    uint8_t *bytes = (uint8_t *)__base;

    while(low < high) {
        mid = low + (high - low) / 2;

        if(comp(__key, &bytes[mid * __size]) >= 0) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }

    if(low < __nmemb && comp(&bytes[low * __size], __key) <= 0) {
        low++;
    }

    return bytes + (low * __size);
}


void *_velo_btree_insert_impl(void *btree, void *item, size_t item_size, int (*comp)(const void *, const void *)) {
    size_t len = velo_btree_len(btree);
    void *lower = bsearch_lower(item, btree, len, item_size, comp);
    ptrdiff_t lower_offset = lower ? ((uint8_t *)lower - (uint8_t *)btree) : 0;
    ptrdiff_t lower_index = lower_offset / item_size;
    int32_t is_new = lower_index >= len || comp(item, lower) != 0;

    if(is_new) {
        void *new_btree = _velo_btree_maybe_realloc(btree, item_size);
        if(!new_btree) {
            return NULL;
        }
        btree = new_btree;

        //move the end if lower is not null
        if(lower_index < len) {
            size_t last_parts = len - lower_index;
            memmove((uint8_t *)btree + lower_offset + item_size, (uint8_t *)btree + lower_offset, item_size * last_parts);
        }
        velo_btree_head(btree)->length++;
    }

    void *insertion_point = (uint8_t *)btree + lower_offset;
    memcpy(insertion_point, item, item_size);

    return btree;
}

int32_t _velo_btree_delete_impl(void *btree, void *key, size_t item_size, int (*comp)(const void *, const void *)) {
    size_t len = velo_btree_len(btree);
    void *lower = bsearch(key, btree, len, item_size, comp);
    if(!lower) {
        return 0;
    }

    uint8_t *end = (uint8_t *)btree + len * item_size;
    size_t n = (end - (uint8_t *)btree) - item_size;
    memmove(lower, (uint8_t *)lower + item_size, n);
    velo_btree_head(btree)->length--;
    return 1;
}

void *_velo_btree_maybe_realloc(void *btree, size_t item_size) {

    //it's a new btree, allocate a new one
    if(!btree) {
        size_t new_size = sizeof(velo_btree_t) + item_size * VELO_BTREE_DEF_CAP;
        velo_btree_t *new_header = malloc(new_size);
        if(!new_header) {
            return NULL;
        }

        *new_header = (velo_btree_t){
            .capacity = VELO_BTREE_DEF_CAP,
            .item_size = item_size,
            .length = 0,
        };

        return new_header + 1;
    }

    //check if we need to allocate
    velo_btree_t *header = velo_btree_head(btree);
    if((header->length + 1) < header->capacity) {
        return btree;
    }

    //we need more capacity
    size_t new_cap = header->capacity * 2;
    velo_btree_t *new_header = realloc(header, sizeof(velo_btree_t) + item_size * new_cap);
    if(!new_header) {
        return btree;
    }
    new_header->capacity = new_cap;
    return new_header + 1;
}

void velo_btree_free(void *btree) {
    if(!btree) {
        return;
    }

    free(velo_btree_head(btree));
}