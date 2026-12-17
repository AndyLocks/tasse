#include "ltjar.h"
#include <stddef.h>
#include <stdlib.h>

#define DCAPACITY 8
#define GCAPACITY(x) (x * 2)

typedef struct LTJarUnit {
  void *ptr;
  Destructor free;
} LTJarUnit;

struct LTJar {
  size_t count;
  size_t capacity;
  LTJarUnit *array;
};

static void unit_free(LTJarUnit *unit)
{
  if (unit == nullptr)
    return;

  if (unit->free == nullptr)
    free(unit->ptr);
  else
    unit->free(unit->ptr);
}

static void gcapacity(LTJar *jar)
{
  size_t new_capacity = GCAPACITY(jar->capacity);
  LTJarUnit *array = reallocarray(jar->array, new_capacity, sizeof(LTJarUnit));

  if (array == nullptr)
    return;

  jar->array = array;
  jar->capacity = new_capacity;
}

static bool ogcapacity(LTJar *jar)
{
  if (jar->count >= jar->capacity) {
    size_t capacity = jar->capacity;

    gcapacity(jar);

    return capacity >= jar->capacity;
  }

  return false;
}

static void aadd(LTJar *jar, LTJarUnit unit)
{
  jar->array[jar->count++] = unit;
}

LTJar *ltjar_new(void)
{
  LTJar *ltjar = malloc(sizeof(LTJar));

  if (ltjar == nullptr)
    return nullptr;

  LTJarUnit *array = calloc(DCAPACITY, sizeof(LTJarUnit));

  if (array == nullptr) {
    free(ltjar);
    return nullptr;
  }

  ltjar->array = array;
  ltjar->count = 0;
  ltjar->capacity = DCAPACITY;

  return ltjar;
}

void *ltjar_alloc(LTJar *ltjar, size_t size)
{
  if (ltjar == nullptr || ogcapacity(ltjar))
    return nullptr;

  void *ptr = malloc(size);

  aadd(ltjar, (LTJarUnit){ .ptr = ptr, .free = nullptr });

  return ptr;
}

int ltjar_addp(LTJar *ltjar, void *ptr, Destructor free)
{
  if (ltjar == nullptr || ptr == nullptr || ogcapacity(ltjar))
    return -1;

  aadd(ltjar, (LTJarUnit){ .ptr = ptr, .free = free });

  return 0;
}

void ltjar_destroy(LTJar *ltjar)
{
  if (ltjar == nullptr)
    return;

  for (size_t i = 0; i < ltjar->count; i++)
    unit_free(&ltjar->array[i]);

  free(ltjar->array);
  free(ltjar);
}
