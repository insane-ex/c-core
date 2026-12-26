#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "string_view.h"

static inline void test_sv_from_parts(void) {
    StringView sv = sv_from_parts("Hello, World!", 13);

    assert(strncmp(sv.data, "Hello, World!", sv.count) == 0);
    assert(sv.count == 13);
}

static inline void test_sv_from_cstr(void) {
    StringView sv = sv_from_cstr("Hello, World!");

    assert(strncmp(sv.data, "Hello, World!", sv.count) == 0);
    assert(sv.count == 13);
}

int main(void) {
    test_sv_from_parts();
    test_sv_from_cstr();

    printf("[DEBUG] All 'string_view.h' tests passed!\n");

    return 0;
}