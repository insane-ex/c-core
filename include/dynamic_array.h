#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <assert.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

#define DA_INITIAL_CAPACITY 8
#define DA_GROWTH_FACTOR 2

#define _da_grow(da)                                                                                                   \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
                                                                                                                       \
        size_t _new_capacity = (da)->capacity == 0 ? DA_INITIAL_CAPACITY : (da)->capacity * DA_GROWTH_FACTOR;          \
                                                                                                                       \
        void *_new_items = realloc((da)->items, _new_capacity * sizeof(*(da)->items));                                 \
                                                                                                                       \
        if (_new_items == NULL) {                                                                                      \
            abort();                                                                                                   \
        }                                                                                                              \
                                                                                                                       \
        (da)->items = _new_items;                                                                                      \
        (da)->capacity = _new_capacity;                                                                                \
    } while (0)

#define da_append(da, item)                                                                                            \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
                                                                                                                       \
        if ((da)->count >= (da)->capacity) {                                                                           \
            _da_grow((da));                                                                                            \
        }                                                                                                              \
                                                                                                                       \
        (da)->items[(da)->count++] = (item);                                                                           \
    } while (0)

#define da_free(da)                                                                                                    \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
                                                                                                                       \
        if ((da)->items != NULL) {                                                                                     \
            free((da)->items);                                                                                         \
                                                                                                                       \
            (da)->items = NULL;                                                                                        \
            (da)->capacity = 0;                                                                                        \
            (da)->count = 0;                                                                                           \
        }                                                                                                              \
    } while (0)

#define da_remove(da, index)                                                                                           \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
                                                                                                                       \
        size_t _index = (size_t)(index);                                                                               \
                                                                                                                       \
        assert(_index >= 0 && _index < (da)->count);                                                                   \
                                                                                                                       \
        size_t _elements_to_move = (da)->count - _index - 1;                                                           \
                                                                                                                       \
        if (_elements_to_move > 0) {                                                                                   \
            memmove(&(da)->items[_index], &(da)->items[_index + 1], _elements_to_move * sizeof(*(da)->items));         \
        }                                                                                                              \
                                                                                                                       \
        (da)->count--;                                                                                                 \
    } while (0)

#define da_insert(da, index, item)                                                                                     \
    do {                                                                                                               \
        assert((da) != NULL);                                                                                          \
                                                                                                                       \
        size_t _index = (size_t)(index);                                                                               \
                                                                                                                       \
        assert(_index >= 0 && _index <= (da)->count);                                                                  \
                                                                                                                       \
        if ((da)->count >= (da)->capacity) {                                                                           \
            _da_grow((da));                                                                                            \
        }                                                                                                              \
                                                                                                                       \
        size_t _elements_to_move = (da)->count - _index;                                                               \
                                                                                                                       \
        if (_elements_to_move > 0) {                                                                                   \
            memmove(&(da)->items[_index + 1], &(da)->items[_index], _elements_to_move * sizeof(*(da)->items));         \
        }                                                                                                              \
                                                                                                                       \
        (da)->items[_index] = (item);                                                                                  \
        (da)->count++;                                                                                                 \
    } while (0)

#endif
