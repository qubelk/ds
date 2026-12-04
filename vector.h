#ifndef VECTOR_H_
#define VECTOR_H_

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/*
 * Macro for "generic" vector.
 */
#define Vector(T) struct { T* data; size_t length; size_t capacity; }

#define VECTOR_INIT_CAPACITY 64

/*
 * Reserve capacity by reallocating vector data if it not NULL,
 *	and just alloc if it NULL.
 * Data is set to zero.
 */
#define vector_reserve(vec, cap)                                      \
	do {                                                          \
		size_t vec_data_size = (cap) * sizeof(*(vec).data);   \
		(vec).data = realloc((vec).data, vec_data_size);      \
		assert((vec).data != NULL && "Not enough memory :("); \
                                                                      \
		memset((vec).data, 0, vec_data_size);                 \
		(vec).capacity = (cap);                               \
	} while (0)

/*
 * Push item to vector back.
 * It auto initialize vector if it NULL.
 * Example:
 *	```c
 *		Vector(int) vec = {0};
 *		for (size_t i = 0; i < 5; ++i) {
 *			vector_push(vec, i + 1);
 *		}
 *	```
 */
#define vector_push(vec, item)                             \
	do {                                               \
		if ((vec).data == NULL) {                  \
			size_t cap = (vec).capacity != 0   \
				? (vec).capacity           \
				: VECTOR_INIT_CAPACITY;    \
                                                           \
			vector_reserve(vec, cap);          \
			(vec).length = 0;                  \
		}                                          \
                                                           \
		if ((vec).length >= (vec).capacity) {      \
			(vec).capacity *= 2;               \
			(vec).data = realloc(              \
				(vec).data,                \
				(vec).capacity *           \
				sizeof(*(vec).data)        \
			);                                 \
		}                                          \
                                                           \
		(vec).data[(vec).length++] = (item);       \
	} while (0)

/*
 * Vector pop in this case is just decrement a length,
 * that vector_push() can reuse allocated memory.
 * Example:
 *	```c
 *		Vector(int) vec = {0};
 *
 *		vector_push(vec, 1);
 *		int value = vector_pop(vec);
 *	```
 */
#define vector_pop(vec) (vec).data[--((vec).length)]

/*
 * Delete value by index, shift all values from right to minus one.
 */
#define vector_delete(vec, index)                                      \
	do {                                                           \
		assert(index < (vec).length && "Index out of bounds"); \
		for (size_t i = index; i < (vec).length - 1; ++i) {    \
			(vec).data[i] = (vec).data[i + 1];             \
		}                                                      \
		(vec).length--;                                        \
	} while (0)

/*
 * Free vector data, nothing to say.  
 */
#define vector_free(vec)                                          \
	do {                                                      \
		assert((vec).data != NULL &&                      \
			"Get NULL vector data in vector_free()"); \
		free((vec).data);                                 \
	} while (0)

/*
 * Insert value into index in vector,
 * its init vector by default capacity if data is NULL.
 * abort() if index >= capacity.
 */
#define vector_insert(vec, index, value)                                  \
	do {                                                              \
		if ((vec).data == NULL) {                                 \
			vector_reserve(vec, VECTOR_INIT_CAPACITY);        \
			(vec).length = 0;                                 \
		}                                                         \
                                                                          \
		assert((index) < (vec).capacity && "Index out of bound"); \
		(vec).data[(index)] = (value);                            \
		(vec).length++;                                           \
	} while (0)

/*
 * Find element in vector.
 * Modify `index` by valid index if `value` exists, else -1.
 */
#define vector_find(vec, value, index)                               \
	do {                                                         \
		assert((vec).data != NULL &&                         \
			"Get NULL vector data in ds_vector_find()"); \
                                                                     \
		bool found = false;                                  \
		for (size_t i = 0; i < (vec).length; ++i) {          \
			if ((vec).data[i] == (value)) {              \
				index = i;                           \
				found = true;                        \
			}                                            \
		}                                                    \
                                                                     \
		if (!found) {                                        \
			index = -1;                                  \
		}                                                    \
	} while (0)

/*
 * Quick sort vector.
 * comp_fn must be qsort() compatible.
 */
#define vector_sort(vec, comp_fn) \
	qsort((vec).data, (vec).length, sizeof(*(vec).data), comp_fn)

#endif // VECTOR_H_

