#include <stdlib.h>
#include <string.h>
#include "assert.h"
#include "array.h"
#include "arrayrep.h"
#include "mem.h"
#define T Array

T* array_new(int length, int size) {
/*#region*/
	T* array;
	NEW(array);
	if (length > 0)
		arrayRep_init(array, length, size,
			CALLOC(length, size));
	else
		arrayRep_init(array, length, size, NULL);
	return array;
/*#endregion*/
}

void arrayRep_init(T* array, int length, int size,
	void *ary) {
/*#region*/
	assert(array);
	assert(ary && length>0 || length==0 && ary==NULL);
	assert(size > 0);
	array->length = length;
	array->size   = size;
	if (length > 0)
		array->array = ary;
	else
		array->array = NULL;
/*#endregion*/
}

void array_free(T **array) {
/*#region*/
	assert(array && *array);
	FREE((*array)->array);
	FREE(*array);
/*#endregion*/
}

void *array_get(T *array, int i) {
/*#region*/
	assert(array);
	assert(i >= 0 && i < array->length);
	return array->array + i*array->size;
/*#endregion*/
}

void *array_put(T *array, int i, void *elem) {
/*#region*/
	assert(array);
	assert(i >= 0 && i < array->length);
	assert(elem);
	memcpy(array->array + i*array->size, elem,
		array->size);
	return elem;
/*#endregion*/
}

int array_length(T *array) {
/*#region*/
	assert(array);
	return array->length;
/*#endregion*/
}

int array_size(T *array) {
/*#region*/
	assert(array);
	return array->size;
/*#endregion*/
}

void array_resize(T *array, int length) {
/*#region*/
	assert(array);
	assert(length >= 0);
	if (length == 0)
		FREE(array->array);
	else if (array->length == 0)
		array->array = ALLOC(length*array->size);
	else
		RESIZE(array->array, length*array->size);
	array->length = length;
/*#endregion*/
}

T* array_copy(T *array, int length) {
/*#region*/
	T* copy;
	assert(array);
	assert(length >= 0);
	copy = array_new(length, array->size);
	if (copy->length >= array->length
	&& array->length > 0)
		memcpy(copy->array, array->array,
			array->length*array->size);
	else if (array->length > copy->length
	&& copy->length > 0)
		memcpy(copy->array, array->array,
			copy->length*array->size);
	return copy;
/*#endregion*/
}
