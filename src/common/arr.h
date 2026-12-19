#pragma once
#include <stddef.h>
#include "align.h"

#define VELO_ARR_DEF_CAP        16

typedef union velo_vec_t {
    struct {
        size_t capacity;
        size_t length;
    };
    velo_max_align_t _;
} velo_vec_t;

#define velo_arr_head(ARR) \
    ((velo_vec_t *)(ARR) - 1)

#define velo_arr_push(ARR, ITEM) \
    ((ARR) = velo_arr_maybe_realloc((ARR), sizeof(*(ARR))), velo_arr_len(ARR) < velo_arr_cap(ARR) ? ((ARR)[velo_arr_head(ARR)->length++] = (ITEM), 1) : 0)

#define velo_arr_pop(ARR) \
    ((ARR)[--(velo_arr_head(ARR)->length)])

#define velo_arr_len(ARR) \
    ((ARR) ? velo_arr_head(ARR)->length : 0)

#define velo_arr_cap(ARR) \
    ((ARR) ? velo_arr_head(ARR)->capacity : 0)

#define velo_arr_last(ARR) \
    (&(ARR)[velo_arr_len((ARR)) - 1])

void *velo_arr_maybe_realloc(void *array, size_t item_size);
void velo_arr_free(void *array);
