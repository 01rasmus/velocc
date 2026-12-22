#pragma once
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include "align.h"

#define VELO_BTREE_DEF_CAP       16

typedef union velo_btree_t {
    struct {
        size_t item_size;
        size_t capacity;
        size_t length;
    };
    velo_max_align_t _;
} velo_btree_t;

#define velo_btree_head(BTREE) \
    ((velo_btree_t *)(BTREE) - 1)

#define velo_btree_len(BTREE) \
    ((BTREE) ? velo_btree_head(BTREE)->length : 0)

#define velo_btree_cap(BTREE) \
    ((BTREE) ? velo_btree_head(BTREE)->capacity : 0)

#define velo_btree_item_size(BTREE) \
    ((BTREE) ? velo_btree_head(BTREE)->item_size : 0)

#define velo_btree_find(BTREE, KEY, CMPR) \
    ((BTREE) ? bsearch((KEY), (BTREE), velo_btree_len(BTREE), sizeof(*(KEY)), (CMPR)) : NULL)

#define velo_btree_ins(BTREE, ITEM, CMPR) \
    ((BTREE) = _velo_btree_insert_impl((BTREE), (void *)(ITEM), sizeof(*(ITEM)), (CMPR)))

#define velo_btree_del(BTREE, KEY, CMPR) \
    _velo_btree_delete_impl((BTREE), (KEY), sizeof(*(KEY)), (CMPR))

/**
 * c standard lib styled bsearch functions for upper and lower bounds
 */
void *bsearch_lower(const void *__key, const void *__base, size_t __nmemb, size_t __size, int (*comp)(const void *, const void *));
void *bsearch_upper(const void *__key, const void *__base, size_t __nmemb, size_t __size, int (*comp)(const void *, const void *));

/**
 * velo functions
 */
void velo_btree_free(void *btree);
void *_velo_btree_insert_impl(void *btree, void *item, size_t item_size, int (*comp)(const void *, const void *));
int32_t _velo_btree_delete_impl(void *btree, void *key, size_t item_size, int (*comp)(const void *, const void *));
void *_velo_btree_maybe_realloc(void *btree, size_t item_size);
