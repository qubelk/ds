#define HASHMAP_IMPLEMENTATION
#include "hashmap.h"

// hashmap__hash_to_index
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

int main(void) {
	test_hashmap__hash_to_index();
	return 0;
}

