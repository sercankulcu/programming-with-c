#ifndef INTARRAY_H
#define INTARRAY_H

#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {                          /* week 46: C++ callers */
#endif

#define INTARRAY_VERSION_MAJOR 2
#define INTARRAY_VERSION_MINOR 3
#define INTARRAY_VERSION_PATCH 0

/* Exported functions. The library is built with -fvisibility=hidden, so each
   public declaration says it is visible; -DINTARRAY_BUILD marks the library's
   own build. Other compilers (and users of the header) see an empty macro. */
#if defined(INTARRAY_BUILD) && defined(__GNUC__)
#define INTARRAY_API __attribute__((visibility("default")))
#else
#define INTARRAY_API
#endif

typedef struct IntArray IntArray;     /* opaque: no layout promised */

INTARRAY_API IntArray *intarray_create(size_t initial_capacity);
INTARRAY_API void      intarray_destroy(IntArray *a);
INTARRAY_API bool      intarray_push(IntArray *a, int value);
INTARRAY_API size_t    intarray_count(const IntArray *a);

INTARRAY_API const char *intarray_version_string(void);

#ifdef __cplusplus
}
#endif

#endif /* INTARRAY_H */
