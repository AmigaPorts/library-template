/* The library on the Amiga, used as a program uses it. */
#include <stdio.h>
#include <string.h>
#include <exec/memory.h>
#include <proto/exec.h>
#include <proto/mylib.h>
#include "version.h"

struct Library *MyLibBase;

static int checks, failures;
#define CHECK(x) do { checks++; if (!(x)) { failures++; printf("FAIL line %d: %s\n", __LINE__, #x); } } while (0)

static void test_functions(void)
{
    char *text = NULL, *big;

    CHECK(MyLibChecksum("", 0) == 1);
    CHECK(MyLibChecksum("Wikipedia", 9) == 0x11E60398);
    CHECK(MyLibChecksum("xWikipedia" + 1, 9) == 0x11E60398);       /* at an odd address */

    CHECK(MyLibReverse("Amiga", &text) == MYLIB_OK);
    CHECK(text && !strcmp(text, "agimA"));
    MyLibFree(text);
    MyLibFree(NULL);

    /* A string that takes over half of the largest free block: no room for a copy. */
    ULONG size = (AvailMem(MEMF_LARGEST) / 2 + 65536) & ~7UL;
    big = AllocMem(size, MEMF_ANY);
    CHECK(big != NULL);
    if (big) {
        if (AvailMem(MEMF_LARGEST) < size) {
            memset(big, 'x', size);
            big[size - 1] = 0;
            CHECK(MyLibReverse(big, &text) == MYLIB_NO_MEMORY && !text);
        } else printf("There is too much memory to test running out of it\n");
        FreeMem(big, size);
    }
}

int main(void)
{
    CHECK(OpenLibrary("mylib.library", LIB_VERSION + 1) == NULL);
    MyLibBase = OpenLibrary("mylib.library", LIB_VERSION);
    if (!MyLibBase) {
        printf("FAIL: mylib.library %d does not open\n", LIB_VERSION);
        return 20;
    }
    printf("%s", (const char *)MyLibBase->lib_IdString);
    CHECK(MyLibBase->lib_Version == LIB_VERSION && MyLibBase->lib_Revision == LIB_REVISION);
    CHECK(!strncmp(MyLibBase->lib_IdString, "mylib.library ", sizeof("mylib.library ") - 1));
    test_functions();

    /* A second opener gets the same base, and closing it leaves the library open. */
    struct Library *again = OpenLibrary("mylib.library", 0);
    CHECK(again == MyLibBase && again->lib_OpenCnt == 2);
    CloseLibrary(again);
    CHECK(MyLibBase->lib_OpenCnt == 1);

    /* The library works after it has been thrown out and loaded again. */
    CloseLibrary(MyLibBase);
    Forbid();
    struct Library *left = (struct Library *)FindName(&SysBase->LibList, "mylib.library");
    if (left) RemLibrary(left);
    CHECK(FindName(&SysBase->LibList, "mylib.library") == NULL);
    Permit();
    MyLibBase = OpenLibrary("mylib.library", LIB_VERSION);
    CHECK(MyLibBase != NULL);
    if (MyLibBase) {
        CHECK(MyLibChecksum("Wikipedia", 9) == 0x11E60398);
        CloseLibrary(MyLibBase);
    }

    printf("library: %d checks, %d failures\n", checks, failures);
    return failures ? 20 : 0;
}
