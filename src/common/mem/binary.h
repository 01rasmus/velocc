#pragma once
#include <stddef.h>

/**
 * c standard lib styled bsearch functions for upper and lower bounds
 */

void *bsearch_lower(const void *__key, const void *__base, size_t __nmemb, size_t __size, int (*comp)(const void *, const void *));
void *bsearch_upper(const void *__key, const void *__base, size_t __nmemb, size_t __size, int (*comp)(const void *, const void *));
