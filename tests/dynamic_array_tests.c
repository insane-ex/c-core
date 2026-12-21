#include <stddef.h>
#include <assert.h>
#include <stdio.h>

#include "dynamic_array.h"

typedef struct IntArray {
    int *items;
    size_t capacity;
    size_t count;
} IntArray;

static void test_da_append(void) {
    IntArray numbers = {0};

    da_append(&numbers, 1);

    assert(numbers.items[0] == 1);
    assert(numbers.capacity == 8);
    assert(numbers.count == 1);

    da_free(&numbers);
}

static void test_da_growth(void) {
    IntArray numbers = {0};

    for (size_t i = 0; i < 9; i++) {
        da_append(&numbers, i + 1);
    }

    for (size_t i = 0; i < 9; i++) {
        assert(numbers.items[i] == (int)i + 1);
    }

    assert(numbers.capacity == 16);
    assert(numbers.count == 9);

    da_free(&numbers);
}

static void test_da_remove_single_item(void) {
    IntArray numbers = {0};

    da_append(&numbers, 1);
    da_append(&numbers, 2);
    da_remove(&numbers, 0);

    assert(numbers.items[0] == 2);
    assert(numbers.capacity == 8);
    assert(numbers.count == 1);

    da_free(&numbers);
}

static void test_da_remove_many_items(void) {
    IntArray numbers = {0};

    for (size_t i = 0; i < 5; i++) {
        da_append(&numbers, i + 1);
    }

    da_remove(&numbers, 0);
    da_remove(&numbers, numbers.count - 1);
    da_remove(&numbers, 1);

    assert(numbers.items[0] == 2);
    assert(numbers.items[1] == 4);
    assert(numbers.capacity == 8);
    assert(numbers.count == 2);

    da_free(&numbers);
}

static void test_da_free(void) {
    IntArray numbers = {0};

    da_append(&numbers, 1);
    da_free(&numbers);

    assert(numbers.items == NULL);
    assert(numbers.capacity == 0);
    assert(numbers.count == 0);
}

int main(void) {
    test_da_append();
    test_da_growth();
    test_da_free();
    test_da_remove_single_item();
    test_da_remove_many_items();

    printf("[DEBUG] All tests passed!\n");

    return 0;
}
