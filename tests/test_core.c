/* The portable part, on the host. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mylib_core.h"

static int checks, failures, no_memory;
#define CHECK(x) do { checks++; if (!(x)) { failures++; printf("FAIL line %d: %s\n", __LINE__, #x); } } while (0)

void *mylib_alloc(size_t size) { return no_memory ? NULL : malloc(size); }
void mylib_free(void *memory) { free(memory); }

int main(void)
{
    char *text = NULL;
    CHECK(MyLibChecksum("", 0) == 1);
    CHECK(MyLibChecksum("Wikipedia", 9) == 0x11E60398);

    CHECK(MyLibReverse("Amiga", &text) == MYLIB_OK);
    CHECK(text && !strcmp(text, "agimA"));
    MyLibFree(text);
    CHECK(MyLibReverse("", &text) == MYLIB_OK && text && !*text);
    MyLibFree(text);
    MyLibFree(NULL);

    no_memory = 1;
    CHECK(MyLibReverse("Amiga", &text) == MYLIB_NO_MEMORY && !text);

    printf("core: %d checks, %d failures\n", checks, failures);
    return failures != 0;
}
