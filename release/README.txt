mylib.library 1.0

Reverses strings, and sums bytes.

Installation

Copy one of the two to LIBS:

  Libs-68000/mylib.library    for any Amiga
  Libs-68020/mylib.library    faster, for a 68020, 68030, 68040 or 68060

Then restart, or type "Avail FLUSH" if an older version was in use.

For programmers

Developer has the headers, the SFD and an autodoc. Open the library with the
version that has the functions you need:

  struct Library *MyLibBase = OpenLibrary("mylib.library", 1);

The file LICENSE has the licence.
Source: https://github.com/OWNER/REPOSITORY
