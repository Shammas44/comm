#ifndef _COMM_ARRAYREP_INCLUDED
#define _COMM_ARRAYREP_INCLUDED
#define T Array
struct T {
	int length;
	int size;
	char *array;
};
void arrayRep_init(struct T* array, int length,
	int size, void *ary);
#undef T
#endif
