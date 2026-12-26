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

static inline void sv_chop_from_left(StringView *sv, size_t amount) {
    assert(sv != NULL);

    if (sv->count == 0 || amount == 0) {
        return;
    }

    if (sv->count < amount) {
        amount = sv->count;
    }

    sv->data += amount;
    sv->count -= amount;
}

static inline void sv_chop_from_right(StringView *sv, size_t amount) {
    assert(sv != NULL);

    if (sv->count == 0 || amount == 0) {
        return;
    }

    if (sv->count < amount) {
        amount = sv->count;
    }

    sv->count -= amount;
}

#endif
