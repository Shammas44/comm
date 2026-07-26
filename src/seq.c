#include <stdarg.h>
#include <string.h>
#include "assert.h"
#include "seq.h"
#include "array.h"
#include "arrayrep.h"
#include "mem.h"
#define T Seq

struct T {
	struct Array array;
	int length;
	int head;
};

static void expand(T seq) {
/*#region*/
	int n = seq->array.length;
	array_resize(&seq->array, 2*n);
	if (seq->head > 0)
		{
			void **old = &((void **)seq->array.array)[seq->head];
			memcpy(old+n, old, (n - seq->head)*sizeof (void *));
			seq->head += n;
		}
/*#endregion*/
}

T Seq_new(int hint) {
/*#region*/
	T seq;
	assert(hint >= 0);
	NEW0(seq);
	if (hint == 0)
		hint = 16;
	arrayRep_init(&seq->array, hint, sizeof (void *),
		ALLOC(hint*sizeof (void *)));
	return seq;
/*#endregion*/
}

T Seq_seq(void *x, ...) {
/*#region*/
	va_list ap;
	T seq = Seq_new(0);
	va_start(ap, x);
	for ( ; x; x = va_arg(ap, void *))
		Seq_addhi(seq, x);
	va_end(ap);
	return seq;
/*#endregion*/
}
void Seq_free(T *seq) {
/*#region*/
	assert(seq && *seq);
	assert((void *)*seq == (void *)&(*seq)->array);
	// FIX: initial code the repo
	// array_free((Array *)seq);
  Array *a = (Array*)seq;
	array_free(&a);
/*#endregion*/
}

int Seq_length(T seq) {
/*#region*/
	assert(seq);
	return seq->length;
/*#endregion*/
}

void *Seq_get(T seq, int i) {
/*#region*/
	assert(seq);
	assert(i >= 0 && i < seq->length);
	return ((void **)seq->array.array)[
	       	(seq->head + i)%seq->array.length];
/*#endregion*/
}

void *Seq_put(T seq, int i, void *x) {
/*#region*/
	void *prev;
	assert(seq);
	assert(i >= 0 && i < seq->length);
	prev = ((void **)seq->array.array)[
	       	(seq->head + i)%seq->array.length];
	((void **)seq->array.array)[
		(seq->head + i)%seq->array.length] = x;
	return prev;
/*#endregion*/
}

void *Seq_remhi(T seq) {
/*#region*/
	int i;
	assert(seq);
	assert(seq->length > 0);
	i = --seq->length;
	return ((void **)seq->array.array)[
	       	(seq->head + i)%seq->array.length];
/*#endregion*/
}

void *Seq_remlo(T seq) {
/*#region*/
	int i = 0;
	void *x;
	assert(seq);
	assert(seq->length > 0);
	x = ((void **)seq->array.array)[
	    	(seq->head + i)%seq->array.length];
	seq->head = (seq->head + 1)%seq->array.length;
	--seq->length;
	return x;
/*#endregion*/
}

void *Seq_addhi(T seq, void *x) {
/*#region*/
	int i;
	assert(seq);
	if (seq->length == seq->array.length)
		expand(seq);
	i = seq->length++;
	return ((void **)seq->array.array)[
	       	(seq->head + i)%seq->array.length] = x;
/*#endregion*/
}

void *Seq_addlo(T seq, void *x) {
/*#region*/
	int i = 0;
	assert(seq);
	if (seq->length == seq->array.length)
		expand(seq);
	if (--seq->head < 0)
		seq->head = seq->array.length - 1;
	seq->length++;
	return ((void **)seq->array.array)[
	       	(seq->head + i)%seq->array.length] = x;
/*#endregion*/
}
