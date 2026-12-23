/* Memory for the portable part. AllocMem() rather than AllocVec(), which needs
 * Kickstart 2.0. The header keeps the caller's block on Exec's 8-byte alignment. */
#include <exec/memory.h>
#include <proto/exec.h>
#include "mylib_core.h"

#define HEADER 8UL

void *mylib_alloc(size_t size)
{
    ULONG *p;
    if (size > 0x7FFFFFFFUL - HEADER) return NULL;
    p = AllocMem(size + HEADER, MEMF_PUBLIC);
    if (!p) return NULL;
    p[0] = size + HEADER;
    return (char *)p + HEADER;
}

void mylib_free(void *memory)
{
    if (memory) {
        ULONG *p = (ULONG *)((char *)memory - HEADER);
        FreeMem(p, p[0]);
    }
}
