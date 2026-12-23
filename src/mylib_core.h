#ifndef MYLIB_CORE_H
#define MYLIB_CORE_H
/* The functions as the library's own code sees them: ordinary C functions, with their
 * arguments on the stack. gates.c, made from the SFD, calls them from the vectors. */
#include <stddef.h>
#include "mylib.h"

uint32_t MyLibChecksum(const void *data, uint32_t size);
int32_t MyLibReverse(const char *text, char **result);
void MyLibFree(void *memory);

/* All memory comes from here: library/memory.c on the Amiga, and tests/test_core.c on
 * the host. malloc() needs the C library's startup code, which a library lacks. */
void *mylib_alloc(size_t size);
void mylib_free(void *memory);

#endif
