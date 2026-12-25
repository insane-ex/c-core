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

    DA_APPEND(&numbers, 1);

    assert(numbers.items[0] == 1);
    assert(numbers.capacity == 8);
    assert(numbers.count == 1);

    DA_FREE(&numbers);
}

static void test_da_growth(void) {
    IntArray numbers = {0};

    for (size_t i = 0; i < 9; i++) {
        DA_APPEND(&numbers, i + 1);
    }

    for (size_t i = 0; i < 9; i++) {
        assert(numbers.items[i] == (int)i + 1);
    }

    assert(numbers.capacity == 16);
    assert(numbers.count == 9);

    DA_FREE(&numbers);
}

static void test_da_remove_single_item(void) {
    IntArray numbers = {0};

    DA_APPEND(&numbers, 1);
    DA_APPEND(&numbers, 2);
    DA_REMOVE(&numbers, 0);

    assert(numbers.items[0] == 2);
    assert(numbers.capacity == 8);
    assert(numbers.count == 1);

    DA_FREE(&numbers);
}

static void test_da_remove_many_items(void) {
    IntArray numbers = {0};

    for (size_t i = 0; i < 5; i++) {
        DA_APPEND(&numbers, i + 1);
    }

    DA_REMOVE(&numbers, 0);
    DA_REMOVE(&numbers, numbers.count - 1);
    DA_REMOVE(&numbers, 1);

    assert(numbers.items[0] == 2);
    assert(numbers.items[1] == 4);
    assert(numbers.capacity == 8);
    assert(numbers.count == 2);

    DA_FREE(&numbers);
}

static void test_da_free(void) {
    IntArray numbers = {0};

    DA_APPEND(&numbers, 1);
    DA_FREE(&numbers);

    assert(numbers.items == NULL);
    assert(numbers.capacity == 0);
    assert(numbers.count == 0);
}

static void test_da_insert_single_item(void) {
    IntArray numbers = {0};

    DA_APPEND(&numbers, 1);
    DA_INSERT(&numbers, 0, 2);

    assert(numbers.items[0] == 2);
    assert(numbers.items[1] == 1);
    assert(numbers.capacity == 8);
    assert(numbers.count == 2);

    DA_FREE(&numbers);
}

static void test_da_insert_many_items(void) {
    IntArray numbers = {0};

    for (size_t i = 0; i < 5; i++) {
        DA_INSERT(&numbers, i, i);
    }

    for (size_t i = 0; i < 5; i++) {
        if (i % 2 == 1) {
            DA_INSERT(&numbers, i, i + 1);
        }
    }

    assert(numbers.count == 7);
    assert(numbers.capacity == 8);

    int expected[] = {0, 2, 1, 4, 2, 3, 4};

    for (size_t i = 0; i < numbers.count; i++) {
        assert(numbers.items[i] == expected[i]);
    }

    DA_FREE(&numbers);
}

static void test_da_reserve(void) {
    IntArray numbers = {0};

    DA_RESERVE(&numbers, 2000);

    assert(numbers.items != NULL);
    assert(numbers.capacity >= 1000);
    assert(numbers.count == 0);

    DA_FREE(&numbers);
}

static void test_da_append_many(void) {
    IntArray numbers = {0};

    DA_APPEND(&numbers, 1);
    DA_APPEND(&numbers, 2);
    DA_APPEND(&numbers, 3);

    int items[] = {4, 5, 6};

    DA_APPEND_MANY(&numbers, items, sizeof(items) / sizeof(items[0]));

    for (size_t i = 0; i < numbers.count; i++) {
        assert(numbers.items[i] == (int)i + 1);
    }

    assert(numbers.capacity == 8);
    assert(numbers.count == 6);

    DA_FREE(&numbers);
}

static void test_da_swap_remove(void) {
    IntArray numbers = {0};
    int items[] = {1, 2, 3, 4, 5};

    DA_APPEND_MANY(&numbers, items, sizeof(items) / sizeof(items[0]));
    DA_SWAP_REMOVE(&numbers, 1);

    int expected[] = {1, 5, 3, 4};

    for (size_t i = 0; i < numbers.count; i++) {
        assert(numbers.items[i] == expected[i]);
    }

    assert(numbers.capacity == 8);
    assert(numbers.count == 4);

    DA_FREE(&numbers);
}

static void test_da_foreach(void) {
    IntArray numbers = {0};
    int items[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    size_t items_count = sizeof(items) / sizeof(items[0]);

    DA_APPEND_MANY(&numbers, items, items_count);

    int sum = 0;

    DA_FOREACH(&numbers, int, item) {
        sum += *item;
        *item *= 2;
    }

    assert(sum == 55);
    assert(numbers.count == items_count);

    for (size_t i = 0; i < numbers.count; i++) {
        assert(numbers.items[i] == items[i] * 2);
    }

    DA_FREE(&numbers);
}

static void test_da_shrink_to_fit(void) {
    IntArray numbers = {0};
    int items[] = {1, 2, 3, 4, 5};
    size_t items_count = sizeof(items) / sizeof(items[0]);

    DA_APPEND_MANY(&numbers, items, items_count);
    DA_REMOVE(&numbers, numbers.count - 1);
    DA_SHRINK_TO_FIT(&numbers);

    assert(numbers.count == 4);
    assert(numbers.capacity == 4);

    DA_FREE(&numbers);
}

int main(void) {
    test_da_append();
    test_da_growth();
    test_da_free();
    test_da_remove_single_item();
    test_da_remove_many_items();
    test_da_insert_single_item();
    test_da_insert_many_items();
    test_da_reserve();
    test_da_append_many();
    test_da_swap_remove();
    test_da_foreach();
    test_da_shrink_to_fit();

    printf("[DEBUG] All 'dynamic_array.h' tests passed!\n");

    return 0;
}
