#ifndef _COMM_ARRAY_INCLUDED
#define _COMM_ARRAY_INCLUDED
#define T Array

typedef struct T T;

T *array_new(int length, int size);
void array_free(T **self);
int array_length(T *self);
int array_size(T *self);
void *array_get(T *self, int i);
void *array_put(T *self, int i, void *elem);
void array_resize(T *self, int length);
T *array_copy(T *self, int length);
#undef T
#endif
