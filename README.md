# ds

Single header Data Structures in C99.

## vector

`ds_vector.h` - Implementation of dynamic array aka vector, with generic api by using macros.
Where "vector" is just a pointer, but for readability i provide `Ds_Vector(T)`
macro, which preprocess to `T*`.

Current vector api is:

```c
Ds_Vector(Type); // Macro for readability.
ds_vector_free(vec); // Free all vector data.

ds_vector_push(vec, value); // Push back value into vec, its auto init vec of its NULL.
ds_vector_pop(vec); // Pop value from back of vec, return poped value.

// Macros for get length and capacity
ds_vector_length(vec);
ds_vector_capacity(vec);
```

You can define `DS_VECTOR_STRIP_PREFIX` to string `ds_` prefix of all vector api.

Example:

```c
#define DS_VECTOR_STRIP_PREFIX
#include "ds_vector.h"

// Ds_Vector(Type) -> Vector(Type)
// ds_vector_*() -> vector_*()

int main(void) {
	Vector(int) vec = NULL;
	vector_push(vec, 1);
	return 0;
}
```

## LICENSE
Public domain.
