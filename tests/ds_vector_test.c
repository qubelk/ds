#define DS_VECTOR_STRIP_PREFIX
#include "ds_vector.h"
#include <assert.h>
#include <stdio.h>

void test_vector_push(void) {
	Vector(int) vec = 0;
	vector_push(vec, 1);
	assert(vec[0] == 1);

	vector_free(vec);
}

void test_vector_push_with_realloc(void) {
	Vector(int) vec = 0;
	for (size_t i = 0; i < DS_VECTOR_INIT_CAPACITY + 1; ++i) {
		vector_push(vec, i+1);
	}

	assert(vec[DS_VECTOR_INIT_CAPACITY] == DS_VECTOR_INIT_CAPACITY + 1);
	vector_free(vec);
}

void test_vector_pop(void) {
	Vector(int) vec = 0;
	vector_push(vec, 1);
	assert(vector_length(vec) == 1);
	assert(vector_capacity(vec) == DS_VECTOR_INIT_CAPACITY);

	int value = vector_pop(vec);
	assert(value == 1);
	assert(vector_length(vec) == 0);
	assert(vector_capacity(vec) == DS_VECTOR_INIT_CAPACITY);

	vector_free(vec);
}

void test_vector_length(void) {
	Vector(int) vec = 0;
	vector_push(vec, 1);

	assert(vector_length(vec) == 1);
	vector_free(vec);
}

void test_vector_capacity(void) {
	Vector(int) vec = 0;
	vector_push(vec, 1);
	assert(vector_capacity(vec) == DS_VECTOR_INIT_CAPACITY);

	for (size_t i = 0; i < DS_VECTOR_INIT_CAPACITY+1; ++i) {
		vector_push(vec, i+1);
	}

	assert(vector_capacity(vec) == DS_VECTOR_INIT_CAPACITY * 2);
	vector_free(vec);
}

int main(void) {
	test_vector_push();
	test_vector_push_with_realloc();
	test_vector_pop();
	test_vector_length();
	test_vector_capacity();

	return 0;
}

