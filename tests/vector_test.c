#include "vector.h"
#include <assert.h>
#include <stdio.h>

void test_vector_push(void) {
	Vector(int) vec = {0};
	vector_push(vec, 1);
	assert(vec.data[0] == 1);

	vector_free(vec);
}

void test_vector_push_with_realloc(void) {
	Vector(int) vec = {0};
	for (size_t i = 0; i < VECTOR_INIT_CAPACITY + 1; ++i) {
		vector_push(vec, i+1);
	}

	assert(vec.data[VECTOR_INIT_CAPACITY] == VECTOR_INIT_CAPACITY + 1);
	vector_free(vec);
}

void test_vector_pop(void) {
	Vector(int) vec = {0};
	vector_push(vec, 1);
	assert(vec.length == 1);
	assert(vec.capacity == VECTOR_INIT_CAPACITY);

	int value = vector_pop(vec);
	assert(value == 1);
	assert(vec.length == 0);
	assert(vec.capacity == VECTOR_INIT_CAPACITY);

	vector_free(vec);
}

void test_vector_insert(void) {
	Vector(int) vec = {0};
	vector_insert(vec, 0, 1);

	assert(vec.data[0] == 1);
	assert(vec.length == 1);
	assert(vec.capacity == VECTOR_INIT_CAPACITY);
	vector_free(vec);
}

void test_vector_reserve(void) {
	Vector(int) vec = {0};
	vector_reserve(vec, 128);

	assert(vec.data[0] == 0);
	assert(vec.length == 0);
	assert(vec.capacity == 128);
	vector_free(vec);
}

void test_vector_find(void) {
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

void test_vector_delete(void) {
	Vector(int) vec = {0};
	for (size_t i = 0; i < 5; ++i) {
		vector_push(vec, i + 1);
	}

	vector_delete(vec, 1);
	assert(vec.data[0] == 1);
	assert(vec.data[1] == 3);
	assert(vec.data[2] == 4);
	assert(vec.data[3] == 5);
	assert(vec.length == 4);

	vector_free(vec);
}

int compare(const void* a, const void* b) {
	int arg1 = *(const int*)a;
	int arg2 = *(const int*)b;
	return (arg1 > arg2) - (arg1 < arg2);
}

void test_vector_sort(void) {
	Vector(int) vec = {0};
	vector_push(vec, 6);
	vector_push(vec, 3);
	vector_push(vec, 5);

	vector_sort(vec, compare);

	assert(vec.data[0] == 3);
	assert(vec.data[1] == 5);
	assert(vec.data[2] == 6);
}

int main(void) {
	test_vector_push();
	test_vector_push_with_realloc();
	test_vector_pop();
	test_vector_insert();
	test_vector_reserve();
	test_vector_find();
	test_vector_delete();
	test_vector_sort();

	return 0;
}

