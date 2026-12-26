#ifndef STRING_VIEW_H
#define STRING_VIEW_H

#include <stddef.h>
#include <string.h>
#include <ctype.h>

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

static inline void sv_trim_from_left(StringView *sv) {
    assert(sv != NULL);

    if (sv->count == 0) {
        return;
    }

    while (sv->count > 0 && isspace((unsigned char)sv->data[0])) {
        sv_chop_from_left(sv, 1);
    }
}

static inline void sv_trim_from_right(StringView *sv) {
    assert(sv != NULL);

    if (sv->count == 0) {
        return;
    }

    while (sv->count > 0 && isspace((unsigned char)sv->data[sv->count - 1])) {
        sv_chop_from_right(sv, 1);
    }
}

static inline void sv_trim(StringView *sv) {
    assert(sv != NULL);

    if (sv->count == 0) {
        return;
    }

    sv_trim_from_left(sv);
    sv_trim_from_right(sv);
}

#endif
