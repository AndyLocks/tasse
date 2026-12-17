
#pragma once

#include <stddef.h>

typedef struct LTJar LTJar;
typedef void (*Destructor)(void *);

#define ltjar_alloct(ltjar, T) ((T *)ltjar_alloc(ltjar, sizeof(T)))

#define LTJAR_ALL_METHODS(X)                                                   \
  LTJAR_METHODS(X)                                                             \
  LTJAR_OWNERSHIP_METHODS(X)

#define LTJAR_METHODS(X)                                                       \
  X(alloc, void *, (LTJar * ltjar, size_t size))                               \
  X(addp, int, (LTJar * ltjar, void *ptr, Destructor free))

#define LTJAR_OWNERSHIP_METHODS(X)                                             \
  X(new, LTJar *, (void))                                                      \
  X(destroy, void, (LTJar * ltjar))

extern int ltjar_addpd(LTJar *ltjar, void *ptr);
extern void clean_ltjar(LTJar **ltjar);
extern void *ltjar_addpr(LTJar *jar, void *ptr);

#define LTJAR_DEFAULT_IMPL(name, ret, args) extern ret ltjar_##name args;

LTJAR_ALL_METHODS(LTJAR_DEFAULT_IMPL)

#undef LTJAR_DEFAULT_IMPL
