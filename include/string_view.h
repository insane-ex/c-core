#ifndef STRING_VIEW_H
#define STRING_VIEW_H

#include <stddef.h>
#include <string.h>

typedef struct {
    const char *data;
    size_t count;
} StringView;

static inline StringView sv_from_parts(const char *data, size_t count) {
    return (StringView){
        .data = data,
        .count = count,
    };
}

static inline StringView sv_from_cstr(const char *data) {
    return (StringView){
        .data = data,
        .count = strlen(data),
    };
}

#endif
