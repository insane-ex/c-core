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

static inline void test_sv_chop_from_left(void) {
    StringView sv = sv_from_cstr("Hello, World!");

    sv_chop_from_left(&sv, 1);

    assert(strncmp(sv.data, "ello, World!", sv.count) == 0);
    assert(sv.count == 12);
}

static inline void test_sv_chop_from_right(void) {
    StringView sv = sv_from_cstr("Hello, World!");

    sv_chop_from_right(&sv, 1);

    assert(strncmp(sv.data, "Hello, World", sv.count) == 0);
    assert(sv.count == 12);
}

static inline void test_sv_chop_passing_zero(void) {
    StringView sv = sv_from_cstr("Hello, World!");

    sv_chop_from_left(&sv, 0);
    sv_chop_from_right(&sv, 0);

    assert(strncmp(sv.data, "Hello, World!", sv.count) == 0);
    assert(sv.count == 13);
}

static inline void test_sv_chop_left_amount_greater_than_count(void) {
    StringView sv = sv_from_cstr("Hello, World!");

    sv_chop_from_left(&sv, 14);

    assert(strncmp(sv.data, "", sv.count) == 0);
    assert(sv.count == 0);
}

static inline void test_sv_chop_right_amount_greater_than_count(void) {
    StringView sv = sv_from_cstr("Hello, World!");

    sv_chop_from_right(&sv, 14);

    assert(strncmp(sv.data, "", sv.count) == 0);
    assert(sv.count == 0);
}

static inline void test_sv_trim_left_empty(void) {
    StringView sv = sv_from_cstr("");

    sv_trim_from_left(&sv);

    assert(sv.count == 0);
}

static inline void test_sv_trim_right_empty(void) {
    StringView sv = sv_from_cstr("");

    sv_trim_from_right(&sv);

    assert(sv.count == 0);
}

static inline void test_sv_trim_empty(void) {
    StringView sv = sv_from_cstr("");

    sv_trim(&sv);

    assert(sv.count == 0);
}

static inline void test_sv_trim_left(void) {
    StringView sv = sv_from_cstr("   Hello, World!");

    sv_trim_from_left(&sv);

    assert(strncmp(sv.data, "Hello, World!", sv.count) == 0);
    assert(sv.count == 13);
}

static inline void test_sv_trim_right(void) {
    StringView sv = sv_from_cstr("Hello, World!   ");

    sv_trim_from_right(&sv);

    assert(strncmp(sv.data, "Hello, World!", sv.count) == 0);
    assert(sv.count == 13);
}

static inline void test_sv_trim(void) {
    StringView sv = sv_from_cstr("   Hello, World!   ");

    sv_trim(&sv);

    assert(strncmp(sv.data, "Hello, World!", sv.count) == 0);
    assert(sv.count == 13);
}

int main(void) {
    test_sv_from_parts();
    test_sv_from_cstr();
    test_sv_chop_from_left();
    test_sv_chop_from_right();
    test_sv_chop_passing_zero();
    test_sv_chop_left_amount_greater_than_count();
    test_sv_chop_right_amount_greater_than_count();
    test_sv_trim_left_empty();
    test_sv_trim_right_empty();
    test_sv_trim_empty();
    test_sv_trim_left();
    test_sv_trim_right();
    test_sv_trim();

    printf("[DEBUG] All 'string_view.h' tests passed!\n");

    return 0;
}