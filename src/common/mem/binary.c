#include <stdint.h>
#include "binary.h"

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
