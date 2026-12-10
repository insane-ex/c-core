#undef NDEBUG
#include <assert.h>

#include "../include/array.h"

DEFINE_ARRAY(IntArray, int, int_array)

static void test_array_init(void) {
    IntArray array = int_array_init();

    assert(array.data == nullptr);
    assert(array.capacity == 0);
    assert(array.length == 0);

    int_array_free(&array);
}

static void test_array_free(void) {
    IntArray array = int_array_init();

    int_array_free(&array);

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

    int_array_free(&array);
}

int main(void) {
    test_array_init();
    test_array_free();
    test_array_grow();

    return 0;
}