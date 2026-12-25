/*
 * dynamic_array.h - Simple type-generic dynamic array for C.
 *
 * Example:
 *   typedef struct {
 *       int *items;
 *       size_t count;
 *       size_t capacity;
 *   } IntArray;
 *
 *   IntArray arr = {0};
 *   DA_APPEND(&arr, 42);
 *   DA_FREE(&arr);
 *
 * You can override DA_REALLOC, DA_DEALLOC, DA_ASSERT, and DA_INITIAL_CAPACITY
 * before including this file.
 *
 * Notes:
 * - Calls abort() on OOM or size_t overflow.
 * - Growing or shrinking may reallocate `items` and invalidate element pointers.
 * - Macro arguments may be evaluated multiple times, so avoid side effects (like `i++`).
 */
#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifndef DA_REALLOC
#define DA_REALLOC realloc
#endif

#ifndef DA_DEALLOC
#define DA_DEALLOC free
#endif

#ifndef DA_ASSERT
#define DA_ASSERT assert
#endif

#ifndef DA_INITIAL_CAPACITY
#define DA_INITIAL_CAPACITY 8
#endif

#define DA_GROWTH_FACTOR 2

#define DA_GROW_(da, expected_capacity)                                                                                \
    do {                                                                                                               \
        DA_ASSERT((da) != NULL);                                                                                       \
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
            void *da_items_ = DA_REALLOC((da)->items, da_new_capacity_ * sizeof(*(da)->items));                        \
                                                                                                                       \
            if (da_items_ == NULL) {                                                                                   \
                abort();                                                                                               \
            }                                                                                                          \
                                                                                                                       \
            (da)->items = da_items_;                                                                                   \
            (da)->capacity = da_new_capacity_;                                                                         \
        }                                                                                                              \
    } while (0)

#define DA_RESERVE(da, expected_capacity)                                                                              \
    do {                                                                                                               \
        DA_ASSERT((da) != NULL);                                                                                       \
                                                                                                                       \
        if ((expected_capacity) > (da)->capacity) {                                                                    \
            DA_GROW_((da), (expected_capacity));                                                                       \
        }                                                                                                              \
    } while (0)

#define DA_SHRINK_TO_FIT(da)                                                                                           \
    do {                                                                                                               \
        DA_ASSERT((da) != NULL);                                                                                       \
                                                                                                                       \
        if ((da)->count == 0) {                                                                                        \
            DA_FREE((da));                                                                                             \
        } else if ((da)->count < (da)->capacity) {                                                                     \
            void *da_new_items_ = DA_REALLOC((da)->items, (da)->count * sizeof(*(da)->items));                         \
                                                                                                                       \
            if (da_new_items_ == NULL) {                                                                               \
                abort();                                                                                               \
            }                                                                                                          \
                                                                                                                       \
            (da)->items = da_new_items_;                                                                               \
            (da)->capacity = (da)->count;                                                                              \
        }                                                                                                              \
    } while (0)

#define DA_FREE(da)                                                                                                    \
    do {                                                                                                               \
        DA_ASSERT((da) != NULL);                                                                                       \
                                                                                                                       \
        if ((da)->items != NULL) {                                                                                     \
            DA_DEALLOC((da)->items);                                                                                   \
            (da)->items = NULL;                                                                                        \
            (da)->capacity = 0;                                                                                        \
            (da)->count = 0;                                                                                           \
        }                                                                                                              \
    } while (0)

#define DA_APPEND(da, item)                                                                                            \
    do {                                                                                                               \
        DA_ASSERT((da) != NULL);                                                                                       \
                                                                                                                       \
        if ((da)->count >= (da)->capacity) {                                                                           \
            DA_GROW_((da), (da)->count + 1);                                                                           \
        }                                                                                                              \
                                                                                                                       \
        (da)->items[(da)->count++] = (item);                                                                           \
    } while (0)

#define DA_APPEND_MANY(da, new_items, new_items_count)                                                                 \
    do {                                                                                                               \
        DA_ASSERT((da) != NULL);                                                                                       \
        DA_ASSERT((new_items) != NULL && (new_items_count) > 0);                                                       \
                                                                                                                       \
        if ((da)->count + (new_items_count) > (da)->capacity) {                                                        \
            DA_RESERVE((da), (da)->count + (new_items_count));                                                         \
        }                                                                                                              \
                                                                                                                       \
        memcpy((da)->items + (da)->count, (new_items), (new_items_count) * sizeof(*(new_items)));                      \
                                                                                                                       \
        (da)->count += (new_items_count);                                                                              \
    } while (0)

#define DA_INSERT(da, index, item)                                                                                     \
    do {                                                                                                               \
        DA_ASSERT((da) != NULL);                                                                                       \
        DA_ASSERT((index) <= (da)->count);                                                                             \
                                                                                                                       \
        if ((da)->count >= (da)->capacity) {                                                                           \
            DA_GROW_((da), (da)->count + 1);                                                                           \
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

#define DA_REMOVE(da, index)                                                                                           \
    do {                                                                                                               \
        DA_ASSERT((da) != NULL);                                                                                       \
        DA_ASSERT((index) < (da)->count);                                                                              \
                                                                                                                       \
        size_t da_elements_to_move_ = (da)->count - (index) - 1;                                                       \
                                                                                                                       \
        if (da_elements_to_move_ > 0) {                                                                                \
            memmove(&(da)->items[(index)], &(da)->items[(index) + 1], da_elements_to_move_ * sizeof(*(da)->items));    \
        }                                                                                                              \
                                                                                                                       \
        (da)->count--;                                                                                                 \
    } while (0)

#define DA_SWAP_REMOVE(da, index)                                                                                      \
    do {                                                                                                               \
        DA_ASSERT((da) != NULL);                                                                                       \
        DA_ASSERT((index) >= 0 && (index) < (da)->count);                                                              \
                                                                                                                       \
        (da)->items[(index)] = (da)->items[(da)->count - 1];                                                           \
        (da)->count--;                                                                                                 \
    } while (0)

#define DA_FOREACH(da, type, item) for (type *item = (da)->items; item < (da)->items + (da)->count; ++item)

#endif
