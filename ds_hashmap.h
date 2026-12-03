#ifndef DS_HASHMAP_H_
#define DS_HASHMAP_H_

#include <stdlib.h>

#ifndef DSAPI
#define DSAPI static inline
#endif // DSAPI

/*
 * Private Linked List node for buckets.
 */
struct Ds__MapNode;
typedef struct Ds__MapNode Ds__MapNode;

/*
 * Base for map which is vector of linked lists.
 */
typedef struct {
	Ds__MapNode** buckets;
	size_t        buckets_count;
	size_t        nodes_count;
} Ds__MapBase;

/*
 * tmp value need for store V type data, and use it in functions.
 */
#define Ds_HashMap(V) struct { Ds__MapBase base; V tmp; }

DSAPI void* ds__hashmap_get(Ds__MapBase* base, const char* key);
DSAPI void  ds__hashmap_set(Ds__MapBase* base, const char* key, void* value, size_t value_size);

// Implementation of hash map.
#ifdef DS_HASHMAP_IMPLEMENTATION

struct Ds__MapNode {
	size_t       hash;
	void*        value;
	Ds__MapNode* next;
};


#endif // DS_HASHMAP_IMPLEMENTATION
#endif // DS_HASHMAP_H_

