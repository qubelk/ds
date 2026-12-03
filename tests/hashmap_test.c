#define HASHMAP_IMPLEMENTATION
#include "hashmap.h"

void test_hashmap__hash_to_index(void) {
	MapBase_ base = {
		.buckets       = NULL,
		.buckets_count = 10,
		.nodes_count   = 0,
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
}

int main(void) {
	test_hashmap__hash_to_index();
	test_hashmap__alloc_node();
	return 0;
}

