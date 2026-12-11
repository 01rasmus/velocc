#pragma once
#include <stddef.h>

#ifdef __TINYC__
#define __MAX_ALIGN _Alignof(velo_max_align_t)
typedef union velo_max_align_t {
    long long ll;
    long double ld;
    void *p;
    void (*fn)();
} velo_max_align_t;
#else
typedef max_align_t velo_max_align_t;
#endif