#ifndef DS_VECTOR_H_
#define DS_VECTOR_H_

#include <stdlib.h>
#include <string.h>

/*
 * Macro for "generic" vector.
 */
#define Ds_Vector(T) struct { T* data; size_t length; size_t capacity; }

#define DS_VECTOR_INIT_CAPACITY 64

/*
 * Reserve capacity by reallocating vector data if it not NULL,
 *	and just alloc if it NULL.
 * Data is set to zero.
 */
#define ds_vector_reserve(vec, cap)                                   \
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
 *		Ds_Vector(int) vec = {0};
 *		for (size_t i = 0; i < 5; ++i) {
 *			ds_vector_push(vec, i + 1);
 *		}
 *	```
 */
#define ds_vector_push(vec, item)                                             \
	do {                                                                  \
		if ((vec).data == NULL) {                                     \
			ds_vector_reserve(vec, DS_VECTOR_INIT_CAPACITY);      \
			(vec).length = 0;                                     \
		}                                                             \
                                                                              \
		if ((vec).length >= (vec).capacity) {                         \
			(vec).capacity *= 2;                                  \
			(vec).data = realloc(                                 \
				(vec).data,                                   \
				(vec).capacity *                              \
				sizeof(*(vec).data)                           \
			);                                                    \
		}                                                             \
                                                                              \
		(vec).data[(vec).length++] = (item);                          \
	} while (0)

/*
 * Vector pop in this case is just decrement a length,
 * that vector_push() can reuse allocated memory.
 * Example:
 *	```c
 *		Vector(int) vec = {0};
 *
 *		ds_vector_push(vec, 1);
 *		int value = ds_vector_pop(vec);
 *	```
 */
#define ds_vector_pop(vec) (vec).data[--((vec).length)]

/*
 * Free vector data, nothing to say.  
 */
#define ds_vector_free(vec)                                                            \
	do {                                                                           \
		assert((vec).data != NULL &&                                           \
			"Get NULL vector data in vector_free()");                      \
		free((vec).data);                                                      \
	} while (0)

/*
 * Insert value into index in vector,
 * its init vector by default capacity if data is NULL.
 * abort() if index >= capacity.
 */
#define ds_vector_insert(vec, index, value)                                   \
	do {                                                                  \
		if ((vec).data == NULL) {                                     \
			ds_vector_reserve(vec, DS_VECTOR_INIT_CAPACITY);      \
			(vec).length = 0;                                     \
		}                                                             \
                                                                              \
		assert((index) < (vec).capacity && "Index out of bound");     \
		(vec).data[(index)] = (value);                                \
		(vec).length++;                                               \
	} while (0)

/*
 * Find element in vector.
 * Modify `index` by valid index if `value` exists, else -1.
 */
#define ds_vector_find(vec, value, index)                                           \
	do {                                                                        \
		assert((vec).data != NULL &&                                        \
			"Get NULL vector data in ds_vector_find()");                \
                                                                                    \
		bool found = false;                                                 \
		for (size_t i = 0; i < vec.length; ++i) {                           \
			if (vec.data[i] == value) {                                 \
				index = i;                                          \
				found = true;                                       \
			}                                                           \
		}                                                                   \
                                                                                    \
		if (!found) {                                                       \
			index = -1;                                                 \
		}                                                                   \
	} while (0)

/*
 * Strip `ds` prefix of api if you want.
 * Striped only "public" api.
 */
#ifdef DS_VECTOR_STRIP_PREFIX

#define Vector         Ds_Vector
#define vector_reserve ds_vector_reserve
#define vector_push    ds_vector_push
#define vector_pop     ds_vector_pop
#define vector_free    ds_vector_free
#define vector_insert  ds_vector_insert
#define vector_find    ds_vector_find

#endif // DS_VECTOR_STRIP_PREFIX

#endif // DS_VECTOR_H_

