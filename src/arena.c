#include "arena.h"
#include "assert.h"
#include "except.h"
#include <stdlib.h>
#include <string.h>
#define T Arena
const Except_T Arena_NewFailed = {"Arena creation failed"};
const Except_T Arena_Failed = {"Arena allocation failed"};
#define THRESHOLD 10

struct T {
  T prev;
  char *avail;
  char *limit;
};

union align {
#ifdef MAXALIGN
  char pad[MAXALIGN];
#else
  int i;
  long l;
  long *lp;
  void *p;
  void (*fp)(void);
  float f;
  double d;
  long double ld;
#endif
};

union header {
  struct T b;
  union align a;
};

static T freechunks;
static int nfree;

T Arena_new(void) {
  /*#region*/
  T arena = malloc(sizeof(*arena));
  if (arena == NULL)
    RAISE(Arena_NewFailed);
  arena->prev = NULL;
  arena->limit = arena->avail = NULL;
  return arena;
  /*#endregion*/
}

void Arena_dispose(T *ap) {
  /*#region*/
  assert(ap && *ap);
  Arena_free(*ap);
  free(*ap);
  *ap = NULL;
  /*#endregion*/
}

void *Arena_alloc(T arena, long nbytes, const char *file, int line) {
  /*#region*/
  assert(arena);
  assert(nbytes > 0);
  nbytes = ((nbytes + sizeof(union align) - 1) / (sizeof(union align))) *
           (sizeof(union align));
  while (nbytes > arena->limit - arena->avail) {
    T ptr;
    char *limit;
    if ((ptr = freechunks) != NULL) {
      freechunks = freechunks->prev;
      nfree--;
      limit = ptr->limit;
    } else {
      long m = sizeof(union header) + nbytes + 10 * 1024;
      ptr = malloc(m);
      if (ptr == NULL) {
        if (file == NULL)
          RAISE(Arena_Failed);
        else
          Except_raise(&Arena_Failed, file, line);
      }
      limit = (char *)ptr + m;
    }
    *ptr = *arena;
    arena->avail = (char *)((union header *)ptr + 1);
    arena->limit = limit;
    arena->prev = ptr;
  }
  arena->avail += nbytes;
  return arena->avail - nbytes;
  /*#endregion*/
}

void *Arena_calloc(T arena, long count, long nbytes, const char *file,
                   int line) {
  /*#region*/
  void *ptr;
  assert(count > 0);
  ptr = Arena_alloc(arena, count * nbytes, file, line);
  memset(ptr, '\0', count * nbytes);
  return ptr;
  /*#endregion*/
}

void Arena_free(T arena) {
  /*#region*/
  assert(arena);
  while (arena->prev) {
    struct T tmp = *arena->prev;
    if (nfree < THRESHOLD) {
      arena->prev->prev = freechunks;
      freechunks = arena->prev;
      nfree++;
      freechunks->limit = arena->limit;
    } else
      free(arena->prev);
    *arena = tmp;
  }
  assert(arena->limit == NULL);
  assert(arena->avail == NULL);
  /*#endregion*/
}
