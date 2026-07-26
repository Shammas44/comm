#include "stack.h"
#include "assert.h"
#include "mem.h"
#include <stddef.h>
#define T Stack

struct T {
  int count;
  struct elem {
    void *x;
    struct elem *link;
  } *head;
};

T Stack_new(void) {
  /*#region*/
  T stk;
  NEW(stk);
  stk->count = 0;
  stk->head = NULL;
  return stk;
  /*#endregion*/
}

int Stack_empty(T stk) {
  /*#region*/
  assert(stk);
  return stk->count == 0;
  /*#endregion*/
}
void Stack_push(T stk, void *x) {
  /*#region*/
  struct elem *t;
  assert(stk);
  NEW(t);
  t->x = x;
  t->link = stk->head;
  stk->head = t;
  stk->count++;
  /*#endregion*/
}

void *Stack_pop(T stk) {
  /*#region*/
  void *x;
  struct elem *t;
  assert(stk);
  assert(stk->count > 0);
  t = stk->head;
  stk->head = t->link;
  stk->count--;
  x = t->x;
  FREE(t);
  return x;
  /*#endregion*/
}

void Stack_free(T *stk) {
  /*#region*/
  struct elem *t, *u;
  assert(stk && *stk);
  for (t = (*stk)->head; t; t = u) {
    u = t->link;
    FREE(t);
  }
  FREE(*stk);
  /*#endregion*/
}
