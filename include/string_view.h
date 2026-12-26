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

static inline void sv_chop_left(StringView *sv, size_t amount) {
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

static inline void sv_chop_right(StringView *sv, size_t amount) {
    assert(sv != NULL);

    if (sv->count == 0 || amount == 0) {
        return;
    }

    if (sv->count < amount) {
        amount = sv->count;
    }

    sv->count -= amount;
}

static inline StringView sv_chop_by_delimiter(StringView *sv, const char delimiter) {
    assert(sv != NULL);

    if (sv->count == 0) {
        return sv_from_cstr("");
    }

    size_t index = 0;

    while (index < sv->count && sv->data[index] != delimiter) {
        index++;
    }

    StringView result = sv_from_parts(sv->data, index);

    if (index < sv->count) {
        sv_chop_left(sv, index + 1);
    } else {
        sv_chop_left(sv, sv->count);
    }

    return result;
}

static inline void sv_trim_left(StringView *sv) {
    assert(sv != NULL);

    if (sv->count == 0) {
        return;
    }

    while (sv->count > 0 && isspace((unsigned char)sv->data[0])) {
        sv_chop_left(sv, 1);
    }
}

static inline void sv_trim_right(StringView *sv) {
    assert(sv != NULL);

    if (sv->count == 0) {
        return;
    }

    while (sv->count > 0 && isspace((unsigned char)sv->data[sv->count - 1])) {
        sv_chop_right(sv, 1);
    }
}

static inline void sv_trim(StringView *sv) {
    assert(sv != NULL);

    if (sv->count == 0) {
        return;
    }

    sv_trim_left(sv);
    sv_trim_right(sv);
}

#endif
