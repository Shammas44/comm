#ifndef _COMM_STACK_INCLUDED
#define _COMM_STACK_INCLUDED
#define T Stack
typedef struct T *T;
extern T     Stack_new  (void);
extern int   Stack_empty(T stk);
extern void  Stack_push (T stk, void *x);
extern void *Stack_pop  (T stk);
extern void  Stack_free (T *stk);
#undef T
#endif
