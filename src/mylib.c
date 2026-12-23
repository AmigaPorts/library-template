/* The portable part of the library. It makes no AmigaOS calls, so it can be tested on
 * any system. Every task shares one copy of the data: keep writable variables out. */
#include <string.h>
#include "mylib_core.h"

uint32_t MyLibChecksum(const void *data, uint32_t size)
{
    const unsigned char *p = data;
    uint32_t a = 1, b = 0;
    while (size--) {
        a += *p++;
        if (a >= 65521) a -= 65521;
        b += a;
        if (b >= 65521) b -= 65521;
    }
    return b << 16 | a;
}

int32_t MyLibReverse(const char *text, char **result)
{
    size_t i, length = strlen(text);
    char *copy = mylib_alloc(length + 1);
    *result = copy;
    if (!copy) return MYLIB_NO_MEMORY;
    for (i = 0; i < length; i++) copy[i] = text[length - 1 - i];
    copy[length] = 0;
    return MYLIB_OK;
}

void MyLibFree(void *memory) { mylib_free(memory); }
