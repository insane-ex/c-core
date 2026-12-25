#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <assert.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

#define DA_INITIAL_CAPACITY 8
#define DA_GROWTH_FACTOR 2

#define DA_GROW_IMPL(da, expected_capacity)                                                                            \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
                                                                                                                       \
        if ((expected_capacity) > (da)->capacity) {                                                                    \
            size_t da_new_capacity_ = (da)->capacity == 0 ? DA_INITIAL_CAPACITY : (da)->capacity;                      \
                                                                                                                       \
            while ((expected_capacity) > da_new_capacity_) {                                                           \
                if (da_new_capacity_ > (SIZE_MAX / DA_GROWTH_FACTOR)) {                                                \
                    abort();                                                                                           \
                }                                                                                                      \
                                                                                                                       \
                da_new_capacity_ *= DA_GROWTH_FACTOR;                                                                  \
            }                                                                                                          \
                                                                                                                       \
            if (da_new_capacity_ > (SIZE_MAX / sizeof(*(da)->items))) {                                                \
                abort();                                                                                               \
            }                                                                                                          \
                                                                                                                       \
            void *da_items_ = realloc((da)->items, da_new_capacity_ * sizeof(*(da)->items));                           \
                                                                                                                       \
            if (da_items_ == NULL) {                                                                                   \
                abort();                                                                                               \
            }                                                                                                          \
                                                                                                                       \
            (da)->items = da_items_;                                                                                   \
            (da)->capacity = da_new_capacity_;                                                                         \
        }                                                                                                              \
    } while (0)

#define DA_APPEND(da, item)                                                                                            \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
                                                                                                                       \
        if ((da)->count >= (da)->capacity) {                                                                           \
            DA_GROW_IMPL((da), (da)->count + 1);                                                                       \
        }                                                                                                              \
                                                                                                                       \
        (da)->items[(da)->count++] = (item);                                                                           \
    } while (0)

#define DA_FREE(da)                                                                                                    \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
                                                                                                                       \
        if ((da)->items != NULL) {                                                                                     \
            free((da)->items);                                                                                         \
            (da)->items = NULL;                                                                                        \
            (da)->capacity = 0;                                                                                        \
            (da)->count = 0;                                                                                           \
        }                                                                                                              \
    } while (0)

#define DA_REMOVE(da, index)                                                                                           \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
        assert((index) < (da)->count);                                                                                 \
                                                                                                                       \
        size_t da_elements_to_move_ = (da)->count - (index) - 1;                                                       \
                                                                                                                       \
        if (da_elements_to_move_ > 0) {                                                                                \
            memmove(&(da)->items[(index)], &(da)->items[(index) + 1], da_elements_to_move_ * sizeof(*(da)->items));    \
        }                                                                                                              \
                                                                                                                       \
        (da)->count--;                                                                                                 \
    } while (0)

#define DA_INSERT(da, index, item)                                                                                     \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
        assert((index) <= (da)->count);                                                                                \
                                                                                                                       \
        if ((da)->count >= (da)->capacity) {                                                                           \
            DA_GROW_IMPL((da), (da)->count + 1);                                                                       \
        }                                                                                                              \
                                                                                                                       \
        size_t da_elements_to_move_ = (da)->count - (index);                                                           \
                                                                                                                       \
        if (da_elements_to_move_ > 0) {                                                                                \
            memmove(&(da)->items[(index) + 1], &(da)->items[(index)], da_elements_to_move_ * sizeof(*(da)->items));    \
        }                                                                                                              \
                                                                                                                       \
        (da)->items[(index)] = (item);                                                                                 \
        (da)->count++;                                                                                                 \
    } while (0)

#define DA_RESERVE(da, expected_capacity)                                                                              \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
                                                                                                                       \
        if ((expected_capacity) > (da)->capacity) {                                                                    \
            DA_GROW_IMPL((da), (expected_capacity));                                                                   \
        }                                                                                                              \
    } while (0)

#define DA_APPEND_MANY(da, items, items_count)                                                                         \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
        assert((items) != NULL && (items_count) > 0);                                                                  \
                                                                                                                       \
        if ((da)->count + (items_count) > (da)->capacity) {                                                            \
            DA_RESERVE((da), (da)->count + (items_count));                                                             \
        }                                                                                                              \
                                                                                                                       \
        memcpy((da)->items + (da)->count, (items), (items_count) * sizeof(*(items)));                                  \
                                                                                                                       \
        (da)->count += (items_count);                                                                                  \
    } while (0)

#define DA_SWAP_REMOVE(da, index)                                                                                      \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
        assert((index) >= 0 && (index) < (da)->count);                                                                 \
                                                                                                                       \
        (da)->items[(index)] = (da)->items[(da)->count - 1];                                                           \
        (da)->count--;                                                                                                 \
    } while (0)

#define DA_FOREACH(da, type, item) for (type *item = (da)->items; item < (da)->items + (da)->count; ++item)

#define DA_SHRINK_TO_FIT(da)                                                                                           \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
                                                                                                                       \
        void *da_new_items_ = realloc((da)->items, (da)->count * sizeof(*(da)->items));                                \
                                                                                                                       \
        if (da_new_items_ == NULL) {                                                                                   \
            abort();                                                                                                   \
        }                                                                                                              \
                                                                                                                       \
        (da)->items = da_new_items_;                                                                                   \
        (da)->capacity = (da)->count;                                                                                  \
    } while (0)

#endif
