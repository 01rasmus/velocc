#include <stdlib.h>
#include "arr.h"

void *velo_arr_maybe_realloc(void *array, size_t item_size) {

    //it's a new vector, allocate one
    if(!array) {
        size_t new_size = sizeof(velo_vec_t) + item_size * VELO_ARR_DEF_CAP;
        velo_vec_t *new_header = malloc(new_size);
        if(!new_header) {
            return NULL;
        }

        *new_header = (velo_vec_t){
            .capacity = VELO_ARR_DEF_CAP,
            .length = 0
        };
        return new_header + 1;
    }

    velo_vec_t *header = velo_arr_head(array);
    if((header->length + 1) < header->capacity) {
        return array;
    }

    size_t new_cap = header->capacity * 2;
    velo_vec_t *new_header = realloc(header, sizeof(velo_vec_t) + item_size * new_cap);
    if(!new_header) {
        return array;
    }
    new_header->capacity = new_cap;
    return new_header + 1;
}

void velo_arr_free(void *array) {
    if(!array) {
        return;
    }

    free(velo_arr_head(array));
}