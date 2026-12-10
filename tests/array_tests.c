#undef NDEBUG
#include <assert.h>
#include <stdio.h>

#include "../include/array.h"

DEFINE_ARRAY(IntArray, int, int_array)

static void test_array_init(void) {
    IntArray array = int_array_init();

    assert(array.data == nullptr);
    assert(array.capacity == 0);
    assert(array.length == 0);

    assert(int_array_free(&array) == true);
}

static void test_array_free(void) {
    IntArray array = int_array_init();

    assert(int_array_push(&array, 1) == true);
    assert(int_array_free(&array) == true);

    assert(array.data == nullptr);
    assert(array.capacity == 0);
    assert(array.length == 0);
}

static void test_array_grow(void) {
    IntArray array = int_array_init();

    assert(int_array_grow(&array) == true);
    assert(array.data != nullptr);
    assert(array.capacity == 8);
    assert(array.length == 0);

    assert(int_array_grow(&array) == true);
    assert(array.data != nullptr);
    assert(array.capacity == 16);
    assert(array.length == 0);

    assert(int_array_free(&array) == true);
}

static void test_array_push(void) {
    IntArray array = int_array_init();

    assert(int_array_push(&array, 1) == true);

    assert(array.data[0] == 1);
    assert(array.capacity == 8);
    assert(array.length == 1);
    assert(int_array_free(&array) == true);
}

static void test_array_push_when_full(void) {
    IntArray array = int_array_init();

    for (size_t i = 0; i < 9; i++) {
        assert(int_array_push(&array, (int)(i + 1)) == true);
    }

    for (size_t i = 0; i < array.length; i++) {
        assert(array.data[i] == (int)(i + 1));
    }

    assert(array.capacity == 16);
    assert(array.length == 9);
    assert(int_array_free(&array) == true);
}

static void test_array_pop(void) {
    IntArray array = int_array_init();

    assert(int_array_push(&array, 1) == true);

    int value = {};

    assert(int_array_pop(&array, &value) == true);

    assert(array.capacity == 8);
    assert(array.length == 0);
    assert(value == 1);
    assert(int_array_free(&array) == true);
}

static void test_array_edge_cases(void) {
    IntArray array = int_array_init();
    int value = 99;

    assert(int_array_free(nullptr) == false);
    assert(int_array_grow(nullptr) == false);
    assert(int_array_push(nullptr, 1) == false);
    assert(int_array_pop(nullptr, &value) == false);

    assert(int_array_pop(&array, &value) == false);
    assert(value == 99);

    assert(int_array_push(&array, 10) == true);
    assert(int_array_pop(&array, nullptr) == false);
    assert(array.length == 1);

    assert(int_array_free(&array) == true);
}

int main(void) {
    test_array_init();
    test_array_free();
    test_array_grow();
    test_array_push();
    test_array_push_when_full();
    test_array_pop();
    test_array_edge_cases();

    printf("All array tests passed!\n");
    return 0;
}