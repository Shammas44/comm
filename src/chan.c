// #include <string.h>
// #include "assert.h"
// #include "mem.h"
// #include "chan.h"
// #include "sem.h"
// #define T Chan

// struct T {
// 	const void *ptr;
// 	int *size;
// 	Sem send, recv, sync;
// };

// T Chan_new(void) {
// /*#region*/
// 	T c;
// 	NEW(c);
// 	Sem_init(&c->send, 1);
// 	Sem_init(&c->recv, 0);
// 	Sem_init(&c->sync, 0);
// 	return c;
// /*#endregion*/
// }

// int Chan_send(Chan c, const void *ptr, int size) {
// /*#region*/
// 	assert(c);
// 	assert(ptr);
// 	assert(size >= 0);
// 	Sem_wait(&c->send);
// 	c->ptr = ptr;
// 	c->size = &size;
// 	Sem_signal(&c->recv);
// 	Sem_wait(&c->sync);
// 	return size;
// /*#endregion*/
// }

// int Chan_receive(Chan c, void *ptr, int size) {
// /*#region*/
// 	int n;
// 	assert(c);
// 	assert(ptr);
// 	assert(size >= 0);
// 	Sem_wait(&c->recv);
// 	n = *c->size;
// 	if (size < n)
// 		n = size;
// 	*c->size = n;
// 	if (n > 0)
// 		memcpy(ptr, c->ptr, n);
// 	Sem_signal(&c->sync);
// 	Sem_signal(&c->send);
// 	return n;
// /*#endregion*/
// }
