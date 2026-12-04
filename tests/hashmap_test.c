#define HASHMAP_IMPLEMENTATION
#include "hashmap.h"

void test_hashmap__hash_to_index(void) {
	MapBase_ base = {
		.buckets       = NULL,
		.capacity = 10,
		.length   = 0,
	};

	size_t hash = hashmap__hash("Hello, World!");
	size_t index = hashmap__hash_to_index(&base, hash);
	assert(index < 10);
}

void test_hashmap__alloc_node(void) {
	int value = 5;
	MapNode_* node = hashmap__alloc_node("Hello, World!", &value, sizeof(value));
	size_t hash = hashmap__hash("Hello, World!");

	assert(node->hash == hash);
	assert(*((int*)node->value) == value);

	free(node->value);
	free(node);
}

void test_hashmap__push_node(void) {
	MapBase_ base = {
		.buckets = calloc(10, sizeof(*base.buckets)),
		.capacity = 10,
		.length = 0,
	};

	int value = 5;
	const char* key = "Hello, World!";
	MapNode_* node = hashmap__alloc_node(key, &value, sizeof(value));
	hashmap__push_node(&base, node);
	size_t index = hashmap__hash_to_index(&base, hashmap__hash(key));

	assert(base.buckets[index] != NULL);
	hashmap__free(&base);
}

void test_hashmap__get(void) {
	MapBase_ base = {
		.buckets = calloc(10, sizeof(*base.buckets)),
		.capacity = 10,
		.length = 0,
	};

	int value = 5;
	const char* key = "Hello, World!";
	MapNode_* node = hashmap__alloc_node(key, &value, sizeof(value));
	hashmap__push_node(&base, node);

	int* v = hashmap__get(&base, key);
	assert(v != NULL);
	assert(*v == 5);
	hashmap__free(&base);
}

void test_hashmap__set(void) {
	MapBase_ base = {0};

	int value = 5;
	const char* key = "Hello, World!";
	hashmap__set(&base, key, &value, sizeof(value));

	int* v = hashmap__get(&base, key);
	assert(v != NULL);
	assert(*v == 5);
	assert(base.length == 1);
	assert(base.capacity == HASHMAP_INIT_CAPACITY);

	value = 15;
	hashmap__set(&base, key, &value, sizeof(value));

	v = hashmap__get(&base, key);
	assert(v != NULL);
	assert(*v == 15);
	assert(base.length == 1);
	hashmap__free(&base);
}

void test_hashmap__resize(void) {
	MapBase_ base = {0, .capacity = 2};
	int value = 15;
	hashmap__set(&base, "A", &value, sizeof(value));
	assert(base.length == 1);
	assert(base.capacity == 2);

	hashmap__set(&base, "B", &value, sizeof(value));
	assert(base.length == 2);
	assert(base.capacity == 2);

	hashmap__set(&base, "C", &value, sizeof(value));
	assert(base.length == 3);
	assert(base.capacity == 4);

	int* v = hashmap__get(&base, "A");
	assert(v != NULL);
	assert(*v == 15);

	hashmap__free(&base);
}

void test_hashmap_get(void) {
	HashMap(int) map = {0};
	int value = 15;
	hashmap__set(&map.base, "A", &value, sizeof(value));

	int* v = hashmap_get(map, "A");
	assert(v != NULL);
	assert(*v == 15);

	hashmap_free(map);
}

void test_hashmap_set(void) {
	HashMap(int) map = {0};
	hashmap_set(map, "A", 15);

	int* v = hashmap_get(map, "A");
	assert(v != NULL);
	assert(*v == 15);

	hashmap_free(map);
}

void test_hashmap_free_on_null(void) {
	HashMap(int) map = {0};
	hashmap_free(map);
}

void test_hashmap_delete(void) {
	HashMap(int) map = {0};
	hashmap_set(map, "A", 15);
	hashmap_delete(map, "A");

	int* v = hashmap_get(map, "A");
	assert(v == NULL);

	hashmap_free(map);
}

void test_hashmap_length(void) {
	HashMap(int) map = {0};
	hashmap_set(map, "A", 15);
	
	assert(hashmap_length(map) == 1);

	hashmap_free(map);
}

void test_hashmap_capacity(void) {
	HashMap(int) map = {0};
	hashmap_set(map, "A", 15);

	assert(hashmap_capacity(map) == HASHMAP_INIT_CAPACITY);

	hashmap_free(map);
}

int main(void) {
	test_hashmap__hash_to_index();
	test_hashmap__alloc_node();
	test_hashmap__push_node();
	test_hashmap__get();
	test_hashmap__set();
	test_hashmap__resize();
	test_hashmap_get();
	test_hashmap_set();
	test_hashmap_free_on_null();
	test_hashmap_delete();
	test_hashmap_length();
	test_hashmap_capacity();

	return 0;
}

