#pragma once
#include <stddef.h>

/**
  * the following macros assumes that the structs
  * given as inputs have two pointers `prev` and `next`.
  *
  * it is also assumed that the poitners used as inputs
  * are never NULL or used in other lists.
  **/

#define velo_list_insert_after(TO, ITEM) \
    do { \
        (ITEM)->prev = (TO); \
        (ITEM)->next = (TO)->next; \
        if((TO)->next) { \
            (TO)->next->prev = (ITEM); \
        } \
        (TO)->next = (ITEM); \
    } while(0)
    
#define velo_list_insert_before(TO, ITEM) \
    do { \
        (ITEM)->next = (TO); \
        (ITEM)->prev = (TO)->prev; \
        if((TO)->prev) { \
            (TO)->prev->next = (ITEM);\
        } \
        (TO)->prev = (ITEM); \
    } while(0)

#define velo_list_next(ITEM) \
    (ITEM)->next
    
#define velo_list_prev(ITEM) \
    (ITEM)->prev

#define velo_list_append(FIRST, LAST, NEW) \
    do { \
        if((LAST)) { \
            velo_list_insert_after((LAST), (NEW)); \
            (LAST) = (NEW); \
        } else { \
            (NEW)->next = NULL; \
            (NEW)->prev = NULL; \
            (LAST) = (NEW); \
            (FIRST) = (NEW); \
        } \
    } while(0)
