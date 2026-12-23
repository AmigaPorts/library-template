/* Run on a 68000 beside the 68020 build, which must not open. */
#include <stdio.h>
#include <proto/exec.h>

int main(void)
{
    struct Library *lib = OpenLibrary("mylib.library", 0);
    if (!lib) return 0;
    printf("FAIL: the 68020 build opens on a 68000\n");
    CloseLibrary(lib);
    return 20;
}
