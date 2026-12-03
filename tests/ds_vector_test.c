#define DS_VECTOR_STRIP_PREFIX
#include "ds_vector.h"
#include <assert.h>
#include <stdio.h>

static void test_vector_push(void) {
	Vector(int) vec = {0};
	vector_push(vec, 1);
	assert(vec.data[0] == 1);

	vector_free(vec);
}

static void test_vector_push_with_realloc(void) {
	Vector(int) vec = {0};
	for (size_t i = 0; i < DS_VECTOR_INIT_CAPACITY + 1; ++i) {
		vector_push(vec, i+1);
	}

	assert(vec.data[DS_VECTOR_INIT_CAPACITY] == DS_VECTOR_INIT_CAPACITY + 1);
	vector_free(vec);
}

static void test_vector_pop(void) {
	Vector(int) vec = {0};
	vector_push(vec, 1);
	assert(vec.length == 1);
	assert(vec.capacity == DS_VECTOR_INIT_CAPACITY);

	int value = vector_pop(vec);
	assert(value == 1);
	assert(vec.length == 0);
	assert(vec.capacity == DS_VECTOR_INIT_CAPACITY);

	vector_free(vec);
}

static void test_vector_insert(void) {
	Vector(int) vec = {0};
	vector_insert(vec, 0, 1);

	assert(vec.data[0] == 1);
	assert(vec.length == 1);
	assert(vec.capacity == DS_VECTOR_INIT_CAPACITY);
	vector_free(vec);
}

static void test_vector_reserve(void) {
	Vector(int) vec = {0};
	vector_reserve(vec, 128);

	assert(vec.data[0] == 0);
	assert(vec.length == 0);
	assert(vec.capacity == 128);
	vector_free(vec);
}

static void test_vector_find(void) {
	Vector(int) vec = {0};
	for (size_t i = 0; i < 10; ++i) {
		vector_push(vec, i+1);
	}

	int index;
	vector_find(vec, 1, index);
	assert(index == 0);

	vector_find(vec, 89, index);
	assert(index == -1);

	vector_free(vec);
}

int main(void) {
	test_vector_push();
	test_vector_push_with_realloc();
	test_vector_pop();
	test_vector_insert();
	test_vector_reserve();
	test_vector_find();

	return 0;
}

