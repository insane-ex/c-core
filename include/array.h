#pragma once

#include <stddef.h>
#include <stdlib.h>

constexpr size_t ARRAY_INITIAL_CAPACITY = 8;
constexpr size_t ARRAY_GROWTH_FACTOR = 2;

#define _ARRAY_FUNC_IMPL(FUNC_PREFIX, FUNC_NAME) FUNC_PREFIX##_##FUNC_NAME
#define _ARRAY_FUNC(FUNC_PREFIX, FUNC_NAME) _ARRAY_FUNC_IMPL(FUNC_PREFIX, FUNC_NAME)

#define DEFINE_ARRAY(ARRAY_NAME, ARRAY_TYPE, FUNC_PREFIX)                                          \
    typedef struct ARRAY_NAME {                                                                    \
        ARRAY_TYPE *data;                                                                          \
        size_t capacity;                                                                           \
        size_t length;                                                                             \
    } ARRAY_NAME;                                                                                  \
                                                                                                   \
    static inline ARRAY_NAME _ARRAY_FUNC(FUNC_PREFIX, init)(void) {                                \
        return (ARRAY_NAME){                                                                       \
            .data = nullptr,                                                                       \
            .capacity = 0,                                                                         \
            .length = 0,                                                                           \
        };                                                                                         \
    }                                                                                              \
                                                                                                   \
    static inline bool _ARRAY_FUNC(FUNC_PREFIX, free)(ARRAY_NAME * array) {                        \
        if (array == nullptr) return false;                                                        \
                                                                                                   \
        free(array->data);                                                                         \
                                                                                                   \
        array->data = nullptr;                                                                     \
        array->capacity = 0;                                                                       \
        array->length = 0;                                                                         \
                                                                                                   \
        return true;                                                                               \
    }                                                                                              \
                                                                                                   \
    /* Do not use it directly. Automatically managed by array operations. */                       \
    static inline bool _ARRAY_FUNC(FUNC_PREFIX, grow)(ARRAY_NAME * array) {                        \
        if (array == nullptr) return false;                                                        \
                                                                                                   \
        size_t new_capacity =                                                                      \
            array->capacity == 0 ? ARRAY_INITIAL_CAPACITY : array->capacity * ARRAY_GROWTH_FACTOR; \
                                                                                                   \
        ARRAY_TYPE *new_data = realloc(array->data, new_capacity * sizeof(*array->data));          \
                                                                                                   \
        if (new_data == nullptr) return false;                                                     \
                                                                                                   \
        array->data = new_data;                                                                    \
        array->capacity = new_capacity;                                                            \
                                                                                                   \
        return true;                                                                               \
    }                                                                                              \
                                                                                                   \
    static inline bool _ARRAY_FUNC(FUNC_PREFIX, push)(ARRAY_NAME * array, ARRAY_TYPE value) {      \
        if (array == nullptr) return false;                                                        \
                                                                                                   \
        if (array->length == array->capacity) {                                                    \
            if (!_ARRAY_FUNC(FUNC_PREFIX, grow)(array)) return false;                              \
        }                                                                                          \
                                                                                                   \
        array->data[array->length++] = value;                                                      \
                                                                                                   \
        return true;                                                                               \
    }                                                                                              \
                                                                                                   \
    static inline bool _ARRAY_FUNC(FUNC_PREFIX, pop)(ARRAY_NAME * array, ARRAY_TYPE * out) {       \
        if (array == nullptr || out == nullptr || array->length == 0) return false;                \
                                                                                                   \
        *out = array->data[array->length - 1];                                                     \
        array->length--;                                                                           \
                                                                                                   \
        return true;                                                                               \
    }
