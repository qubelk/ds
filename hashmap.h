/*
 * Hashmap for string keys, and generic values.
 * Library under Public domain, and use C99.
 * Quick api reference:
 *	HashMap(Value_Type) - Macro for generate Map structure,
 *		Which is actualy MapBase_ and tmp values for type info.
 *		You don't need to init map or something like this,
 *			just use HashMap(V) map = {0};
 *
 *	hashmap_length(map) - Macro
 *		Params:
 *			map - HashMap(Value_Type);
 *
 *		Docs: Get length of buckets.
 *		Return: size_t length.
 *
 *	hashmap_capacity(map) - Macro
 *		Params:
 *			map - HashMap(Value_Type);
 *
 *		Docs: Get capacity of buckets.
 *		Return: size_t capacity.
 *
 *	hashmap_set(map, key, value) - Macro-reference to private hashmap__set,
 *		Params:
 *			map - HashMap(Value_Type);
 *			key - const char*;
 *			value - Value_Type;
 *
 *		Docs:
 *			Set value by key into map.
 *
 *		Note:
 *			it auto init map if base are NULL,
 *				so you need declare map like:
 *				HashMap(V) map = {0};
 *
 *		Return: Nothing.
 *
 *	hashmap_get(map, key) - Macro-reference to private hashmap__get(),
 *		Params:
 *			map - HashMap(Value_Type);
 *			key - const char*;
 *
 *		Docs:
 *			Get value by key, NULL if key doens't exists.
 *
 *		Note: It return NULL if map base are NULL.
 *		Return: Value_Type*, if key doesn't exists, return NULL.
 *
 *	hashmap_delete(map, key) - Macro-reference to private hashmap__delete(),
 *		Params:
 *			map - HashMap(Value_Type);
 *			key - const char*;
 *
 *		Docs:
 *			Delete node and value by key.
 *
 *		Note: Because in hashmap_get() pointer to value is malloced,
 *			After hashmap_delete() value by key, is hanging pointer.
 *			Also its macro doesn't return deleted value.
 *
 *		Return: Nothing.
 *
 *	hashmap_free(map) - Macro-reference to private hashmap__free(),
 *		Params:
 *			map - HashMap(Value_Type);
 *		
 *		Docs:
 *			Free map memory.
 *
 *		Return: Nothing.
 *
 * Notes about library:
 *	This library use github.com/nothings/stb style,
 *		with single header file and *_IMPLEMENTATION.
 *
 *	For use it just include hashmap.h
 *		and define HASHMAP_IMPLEMENTATION somewhere.
 *
 *	Also you can define HMAPI macro with storage type specs,
 *		like inline or static,
 *		all functions use HMAPI macro as storage type.
 *
 *	Also you can't have HashMap as function param,
 *		because HashMap macro generete anonymus structure.
 *		For C compiler type of HashMap(int) != type of HashMap(int);
 */
#ifndef HASHMAP_H_
#define HASHMAP_H_

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#ifndef HMAPI
#define HMAPI 
#endif // HMAPI

#define HASHMAP_INIT_CAPACITY 64

typedef struct MapNode_ MapNode_;
struct MapNode_ {
	size_t hash;

	/*
	 * Key need for strcmp if hash has collision.
	 * I really couldn't come up anything better.
	 */
	const char* key;
	void*       value;
	MapNode_*   next;
};

/*
 * Base for map which is vector of linked lists.
 */
typedef struct {
	MapNode_** buckets;
	size_t     length;
	size_t     capacity;
} MapBase_;

/*
 * tmp and tmpref value need for store V type data, and use it in functions.
 */
#define HashMap(V) struct { MapBase_ base; V tmp; V* tmpref; }

#define hashmap_length(map) ((map).base.length)
#define hashmap_capacity(map) ((map).base.capacity)

#define hashmap_free(map) \
	hashmap__free(&(map).base);

#define hashmap_get(map, key) \
	((map).tmpref = hashmap__get(&(map).base, (key)))

#define hashmap_set(map, key, value)      \
	do {                              \
		(map).tmp = value;        \
		hashmap__set(             \
			&(map).base,      \
			(key),            \
			&(map).tmp,       \
			sizeof((map).tmp) \
		);                        \
	} while (0)

#define hashmap_delete(map, key) hashmap__delete(&(map).base, (key))

#ifdef __cplusplus
extern "C" {
#endif

HMAPI void* hashmap__get(MapBase_* base, const char* key);
HMAPI void  hashmap__set(
	MapBase_* base,
	const char* key,
	void* value,
	size_t value_size
);
HMAPI void hashmap__delete(MapBase_* base, const char* key);
HMAPI void hashmap__free(MapBase_* base);

#ifdef __cplusplus
}
#endif

#endif // DS_HASHMAP_H_


/**************************************************************
 *                                                            *
 * Implementation                                             *
 *                                                            *
 **************************************************************/
#ifdef HASHMAP_IMPLEMENTATION

HMAPI size_t hashmap__hash(const char* s) {
	size_t hash = 5381;
	while (*s != '\0') {
		hash = ((hash << 5) + hash) ^ *s++;
	}

	return hash;
}

HMAPI size_t hashmap__hash_to_index(const MapBase_* base, size_t hash) {
	return hash % (base->capacity - 1);
}

HMAPI MapNode_* hashmap__alloc_node(const char* key, void* value, size_t value_size) {
	MapNode_* node = malloc(sizeof(*node));
	assert(node != NULL && "Not enough memory :(");

	node->value = malloc(value_size);
	assert(node->value != NULL && "Not enough memory :(");

	node->key = key;

	size_t hash = hashmap__hash(key);
	node->hash = hash;
	memcpy(node->value, value, value_size);
	node->next = NULL;

	return node;
}

HMAPI void hashmap__push_node(MapBase_* base, MapNode_* node) {
	size_t index = hashmap__hash_to_index(base, node->hash);
	node->next = base->buckets[index];
	base->buckets[index] = node;
}

HMAPI MapNode_* hashmap__chain(MapBase_* base) {
	MapNode_* chain = NULL;
	for (size_t i = 0; i < base->capacity; ++i) {
		MapNode_* curr = base->buckets[i];
		while (curr != NULL) {
			MapNode_* next = curr->next;
			curr->next = chain;
			chain = curr;
			curr = next;
		}
	}

	return chain;
}

HMAPI void hashmap__resize(MapBase_* base, size_t capacity) {
	MapNode_* data = hashmap__chain(base);

	base->buckets = realloc(base->buckets, sizeof(*base->buckets) * capacity);
	assert(base->buckets != NULL && "Not enough memory :(");

	memset(base->buckets, 0, sizeof(*base->buckets) * capacity);
	base->capacity = capacity;

	MapNode_* curr = data;
	while (curr != NULL) {
		MapNode_* next = curr->next;
		hashmap__push_node(base, curr);
		curr = next;
	}
}

HMAPI MapNode_* hashmap__get_node(MapBase_* base, const char* key) {
	if (base->buckets == NULL) {
		return NULL;
	}

	size_t hash = hashmap__hash(key);
	size_t index = hashmap__hash_to_index(base, hash);

	MapNode_* node = base->buckets[index];
	while (node != NULL) {
		if (node->hash == hash && strcmp(node->key, key) == 0) {
			return node;
		}

		node = node->next;
	}

	return NULL;
}

HMAPI void* hashmap__get(MapBase_* base, const char* key) {
	MapNode_* node = hashmap__get_node(base, key);
	return node != NULL ? node->value : NULL;
}

HMAPI void hashmap__init(MapBase_* base) {
	size_t cap = base->capacity != 0
		? base->capacity
		: HASHMAP_INIT_CAPACITY;
	
	base->buckets = calloc(cap, sizeof(*base->buckets));
	base->capacity = cap;
	base->length = 0;
}

HMAPI void hashmap__set(
	MapBase_* base, const char* key, void* value, size_t value_size
) {
	if (base->buckets == NULL) {
		hashmap__init(base);
	}

	MapNode_* node = hashmap__get_node(base, key);
	if (node != NULL) {
		memcpy(node->value, value, value_size);
		return;
	}

	if (base->length >= base->capacity) {
		size_t capacity = base->capacity * 2;
		hashmap__resize(base, capacity);
	}

	node = hashmap__alloc_node(key, value, value_size);
	hashmap__push_node(base, node);
	base->length++;
}

HMAPI void hashmap__delete(MapBase_* base, const char* key) {
	size_t hash = hashmap__hash(key);
	size_t index = hashmap__hash_to_index(base, hash);

	MapNode_* curr = hashmap__get_node(base, key);
	base->buckets[index] = curr->next;

	free(curr->value);
	free(curr);
	base->length--;
}

HMAPI void hashmap__free(MapBase_* base) {
	for (size_t i = 0; i < base->capacity; ++i) {
		MapNode_* curr = base->buckets[i];
		while (curr != NULL) {
			MapNode_* next = curr->next;
			free(curr->value);
			free(curr);
			curr = next;
		}
	}

	free(base->buckets);
	base->capacity = 0;
	base->length = 0;
}

#endif // DS_HASHMAP_IMPLEMENTATION

