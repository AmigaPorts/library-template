# Working on the library

## Adding a function

1. Write it in `src/`, as an ordinary C function, and declare it in `src/mylib_core.h`.
2. Add it at the end of `library/sfd/mylib_lib.sfd`, with its registers.
3. Describe it in `autodocs/mylib.txt`. The build fails if a function or an argument is
   missing there.
4. Test it in `tests/test_core.c` and `tests/test_library.c`. The test `vectors` fails if the
   second does not call it.

## The interface can't change after the first release

A program calls a function by its position in the table, and passes arguments in registers. So
in the SFD, never remove, move or change a released function. Add at the end, under a new
`==version` line, and raise `LIB_VERSION` to match.

`tests/released.sfd` guards this. At each release, copy `==bias` and all function lines into it.

Don't use `==alias` or `==reserve` in the SFD: sfdc's function table does not match them.

Programs also have your structures and constants compiled in. If a structure may grow, start it
with its size, or let the library allocate it.

## Versions

| Change | `LIB_VERSION` | `LIB_REVISION` |
|---|---|---|
| New functions | goes up by 1 | back to 0 |
| Anything else | stays | goes up by 1 |

`OpenLibrary("mylib.library", 2)` then means "with the functions of version 2". Versions are two
whole numbers: 1.10 comes after 1.9.

The version is in `library/version.h`, `release/README.txt` and `release/mylib_library.readme`.

## Registers and types

- Pointers go in a0 to a3 and numbers in d0 to d7. a6 is the library base. Don't use a4 and a5,
  where a program may have its small data base and frame pointer.
- A 64-bit integer goes in a pair such as d0-d1, with the high half first. Few Amiga programs
  use these, so explain them in the autodoc. If a function returns one, or a `double`, the build
  stops: with the macros in `inline/macros.h` the compiler can take the wrong value for the
  second half. `zstd.library` has a macro that works, in `zstd_amiga.h`.
- Avoid functions that return a structure, or take one other than by address.

## Code in a library

- All tasks share one copy of the variables. Keep data that can change out of `static` and
  global variables, or protect it with a semaphore.
- The caller's stack may have only 4 KB. The tests run with that. Allocate large tables.
- There is no C startup code, so newlib's `malloc()`, `printf()` and `exit()` don't work.
  `memcpy()` and `strlen()` do. The build stops if `malloc()` or `exit()` is linked in.
- Tasks that are not processes may call you. If you use dos.library, say so in the autodoc.
- Floating point of the compiler can depend on the FPU, so that results differ between
  machines. If they must not, see `core/softfp.c` in `brotli.library`.
- A 68000 can't read a word from an odd address. Tests on a 68000 find that.
- The init runs on any CPU, so only `lib_main.c` and `noexec.c` are compiled for a 68000 in the
  68020 build.

## CPUs

There is a build for the 68000 and one for the 68020 and up. If yours makes no sense on a 68000,
still build and test for one: it finds mistakes in alignment. Just don't install it in the
archive.

The code for a 68020 is compiled so that it also suits a 68060, which lacks some instructions.

## The compiler

`tools/crosstools` and `.github/workflows/ci.yml` name one build of the container, so that the
compiler changes only when you say so. Time your library before you change it. Two builds of the
same GCC version have differed by 27% in the speed of `lz4.library`.

## Making a release

1. Set the version and the date in `library/version.h`, and the version in the two readmes.
2. Update `tests/released.sfd`.
3. Let CI pass, then tag the commit `v1.0` and make a GitHub release of it. Attach
   `mylib_library.lha` and `mylib_library.readme` from CI.
4. For Aminet, first make an environment `aminet` in the repository's settings, with yourself as
   the required reviewer. Then start the workflow `aminet` with the tag, and approve it.
