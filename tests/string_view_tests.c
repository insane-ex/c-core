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

static inline void test_sv_chop_left(void) {
    StringView sv = sv_from_cstr("Hello, World!");

    sv_chop_left(&sv, 1);

    assert(strncmp(sv.data, "ello, World!", sv.count) == 0);
    assert(sv.count == 12);
}

static inline void test_sv_chop_right(void) {
    StringView sv = sv_from_cstr("Hello, World!");

    sv_chop_right(&sv, 1);

    assert(strncmp(sv.data, "Hello, World", sv.count) == 0);
    assert(sv.count == 12);
}

static inline void test_sv_chop_empty(void) {
    StringView sv = sv_from_cstr("Hello, World!");

    sv_chop_left(&sv, 0);
    sv_chop_right(&sv, 0);

    assert(strncmp(sv.data, "Hello, World!", sv.count) == 0);
    assert(sv.count == 13);
}

static inline void test_sv_chop_left_out_of_bounds(void) {
    StringView sv = sv_from_cstr("Hello, World!");

    sv_chop_left(&sv, 14);

    assert(strncmp(sv.data, "", sv.count) == 0);
    assert(sv.count == 0);
}

static inline void test_sv_chop_right_out_of_bounds(void) {
    StringView sv = sv_from_cstr("Hello, World!");

    sv_chop_right(&sv, 14);

    assert(strncmp(sv.data, "", sv.count) == 0);
    assert(sv.count == 0);
}

static inline void test_sv_trim_left_empty(void) {
    StringView sv = sv_from_cstr("");

    sv_trim_left(&sv);

    assert(sv.count == 0);
}

static inline void test_sv_trim_right_empty(void) {
    StringView sv = sv_from_cstr("");

    sv_trim_right(&sv);

    assert(sv.count == 0);
}

static inline void test_sv_trim_empty(void) {
    StringView sv = sv_from_cstr("");

    sv_trim(&sv);

    assert(sv.count == 0);
}

static inline void test_sv_trim_left(void) {
    StringView sv = sv_from_cstr("   Hello, World!");

    sv_trim_left(&sv);

    assert(strncmp(sv.data, "Hello, World!", sv.count) == 0);
    assert(sv.count == 13);
}

static inline void test_sv_trim_right(void) {
    StringView sv = sv_from_cstr("Hello, World!   ");

    sv_trim_right(&sv);

    assert(strncmp(sv.data, "Hello, World!", sv.count) == 0);
    assert(sv.count == 13);
}

static inline void test_sv_trim(void) {
    StringView sv = sv_from_cstr("   Hello, World!   ");

    sv_trim(&sv);

    assert(strncmp(sv.data, "Hello, World!", sv.count) == 0);
    assert(sv.count == 13);
}

static inline void test_sv_chop_by_delimiter(void) {
    StringView sv = sv_from_cstr("Hello, World!");
    StringView chopped = sv_chop_by_delimiter(&sv, ',');

    assert(strncmp(sv.data, " World!", sv.count) == 0);
    assert(sv.count == 7);

    assert(strncmp(chopped.data, "Hello", chopped.count) == 0);
    assert(chopped.count == 5);
}

static inline void test_sv_chop_by_delimiter_not_found(void) {
    StringView sv = sv_from_cstr("Hello World!");
    StringView chopped = sv_chop_by_delimiter(&sv, ',');

    assert(strncmp(sv.data, "", sv.count) == 0);
    assert(sv.count == 0);

    assert(strncmp(chopped.data, "Hello World!", chopped.count) == 0);
    assert(chopped.count == 12);
}

static inline void test_sv_equals_returns_true(void) {
    StringView left = sv_from_cstr("Hello, World!");
    StringView right = sv_from_cstr("Hello, World!");

    assert(sv_equals(left, right));
}

static inline void test_sv_equals_returns_false(void) {
    StringView left = sv_from_cstr("Hello, World!");
    StringView right = sv_from_cstr("Hello World!");

    assert(!sv_equals(left, right));
}

static inline void test_sv_starts_with_returns_true(void) {
    StringView sv = sv_from_cstr("Hello World!");

    assert(sv_starts_with(sv, "Hello"));
}

static inline void test_sv_starts_with_returns_false(void) {
    StringView sv = sv_from_cstr("Hello World!");

    assert(!sv_starts_with(sv, "Hello,"));
}

static inline void test_sv_ends_with_returns_true(void) {
    StringView sv = sv_from_cstr("Hello World!");

    assert(sv_ends_with(sv, "!"));
}

static inline void test_sv_ends_with_returns_false(void) {
    StringView sv = sv_from_cstr("Hello World!");

    assert(!sv_ends_with(sv, "@"));
}

int main(void) {
    test_sv_from_parts();
    test_sv_from_cstr();
    test_sv_chop_left();
    test_sv_chop_right();
    test_sv_chop_empty();
    test_sv_chop_left_out_of_bounds();
    test_sv_chop_right_out_of_bounds();
    test_sv_trim_left_empty();
    test_sv_trim_right_empty();
    test_sv_trim_empty();
    test_sv_trim_left();
    test_sv_trim_right();
    test_sv_trim();
    test_sv_chop_by_delimiter();
    test_sv_chop_by_delimiter_not_found();
    test_sv_starts_with_returns_true();
    test_sv_starts_with_returns_false();
    test_sv_ends_with_returns_true();
    test_sv_ends_with_returns_false();
    test_sv_equals_returns_true();
    test_sv_equals_returns_false();

    printf("[DEBUG] All 'string_view.h' tests passed!\n");

    return 0;
}