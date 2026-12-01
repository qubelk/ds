#ifndef DS_VECTOR_H_
#define DS_VECTOR_H_

#include <stdlib.h>

/*
 * Meta data for vector, where vector is just a pointer.
 * Meta data stores before actual data in memory, it's look like this.
 * [Count, Capacity][Data]
 *                  ^ -- your pointer.
 * To do this trick, need to cast data pointer to pointer to MetaData,
 *	and do pointer arithmetic.
 */ 
typedef struct {
	size_t count;
	size_t capacity;
} Ds__VectorMeta_;

/*
 * Macro for code readability.
 *	Ds_Vector(int) vec;, more readable than int* vec;
 */
#define Ds_Vector(T) T*

#define DS_VECTOR_INIT_CAPACITY 64

/*
 * Push item to vector back.
 * It auto initialize vector if it NULL.
 * Example:
 *	```c
 *		Ds_Vector(int) vec;
 *		for (size_t i = 0; i < 5; ++i) {
 *			ds_vector_push(vec, i + 1);
 *		}
 *	```
 */
#define ds_vector_push(vec, item)                                       \
	do {                                                            \
		if (vec == NULL) {                                      \
			Ds__VectorMeta_* meta = calloc(                 \
				1,                                      \
				sizeof(Ds__VectorMeta_) *               \
				DS_VECTOR_INIT_CAPACITY *               \
				sizeof(*vec)                            \
			);                                              \
			assert(meta != NULL && "Not enough memory :("); \
                                                                        \
			meta->count    = 0;                             \
			meta->capacity = DS_VECTOR_INIT_CAPACITY;       \
			vec            = (void*)(meta + 1);             \
		}                                                       \
                                                                        \
		Ds__VectorMeta_* meta = (Ds__VectorMeta_*)(vec) - 1;    \
		if (meta->count >= meta->capacity) {                    \
			meta->capacity *= 2;                            \
			meta = realloc(                                 \
				meta,                                   \
				sizeof(*meta) *                         \
				meta->capacity *                        \
				sizeof(*vec)                            \
			);                                              \
			vec = (void*)(meta + 1);                        \
		}                                                       \
                                                                        \
		(vec)[meta->count++] = (item);                          \
	} while (0)

/*
 * Vector pop in this case is just decrement a count,
 * that vector_push() can reuse allocated memory.
 * Example:
 *	```c
 *		Vector(int) vec = 0;
 *
 *		ds_vector_push(vec, 1);
 *		int value = ds_vector_pop(vec);
 *	```
 */
#define ds_vector_pop(vec) \
	(vec)[--(((Ds__VectorMeta_*)(vec) - 1)->count)]

/*
 * So if we can't get length or capacity as field, we use macro.
 * Example:
 *	```c
 *		Ds_Vector(int) vec = NULL;
 *
 *		// Some pushing...
 *
 *		for (size_t i = 0; i < ds_vector_length(vec); ++i) {
 *			printf("%d\n", vec[i]);
 *		}
 *	```
 */
#define ds_vector_length(vec)   ((Ds__VectorMeta_*)(vec) - 1)->count
#define ds_vector_capacity(vec) ((Ds__VectorMeta_*)(vec) - 1)->capacity

/*
 * Free vector data, nothing to say.  
 */
#define ds_vector_free(vec)                                                \
	do {                                                               \
		assert(vec != NULL && "Get NULL vector in vector_free()"); \
		Ds__VectorMeta_* meta = ((Ds__VectorMeta_*)(vec) - 1);     \
		free(meta);                                                \
	} while (0)

/*
 * Strip `ds` prefix of api if you want.
 * Striped only "public" api.
 */
#ifdef DS_VECTOR_STRIP_PREFIX

#define Vector          Ds_Vector
#define vector_push     ds_vector_push
#define vector_pop      ds_vector_pop
#define vector_length   ds_vector_length
#define vector_capacity ds_vector_capacity
#define vector_free     ds_vector_free

#endif // DS_VECTOR_STRIP_PREFIX

#endif // DS_VECTOR_H_

