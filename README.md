# Template for an AmigaOS shared library

A small library that works, for AmigaOS on 68k, to start your own from. It opens, closes and
expunges, has three functions, passes its tests and makes a release archive. From one SFD file
the build makes the function table, the headers for programs and the autodoc.

## Starting a library

1. Choose "Use this template" on GitHub, and clone your new repository.
2. Give the library its name. This needs Python 3:

       tools/new-library foo --prefix Foo --author "Your Name" --email you@example.org --repo you/foo.library

   It makes `foo.library`, with `FooBase` and functions that start with `Foo`. It also puts a
   README and a BSD 2-Clause licence in place, and removes itself. Look at the result with
   `git status`, then commit it.
3. Build it, as below, and replace the three functions with yours.
   [docs/library-guide.md](docs/library-guide.md) says how, and what to look out for.

## What is where

| | |
|---|---|
| `library/sfd/mylib_lib.sfd` | The functions, their registers and their order |
| `library/lib_main.c` | The Resident, and init, open, close and expunge |
| `library/memory.c`, `library/noexec.c` | Memory, and what happens if it is run as a program |
| `library/version.h` | The version, which the build also reads |
| `src/`, `include/mylib.h` | The functions themselves, and the header for programs |
| `tests/` | Tests on the host, under [volamos](https://github.com/sidick/volamos), and of the archive |
| `autodocs/mylib.txt` | The text of the autodoc |
| `release/` | The readmes of the release archive |
| `cmake/` | The build. Most of it is in [AmigaPorts' common CMake functions](https://github.com/AmigaPorts/cmake-amiga-common-library) |
| `.github/workflows/` | CI, and an upload of a release to Aminet |

[lz4.library](https://github.com/sidick/lz4.library) is a larger library built the same way.
[brotli.library](https://github.com/AmigaPorts/brotli.library) shows a second library that the
first one opens, and floating point without a maths library.

## Building

The build uses CMake 3.21 or later and Ninja. On the host it builds and tests the portable
part, `src/`:

    cmake --preset host
    cmake --build --preset host
    ctest --preset host

The preset `asan` does the same with memory checking.

The library needs a cross compiler, GCC 16.2. `tools/crosstools` runs a command in
AmigaPorts' `amigadev/crosstools` container, which has it, and needs Docker:

    tools/crosstools cmake --preset amiga
    tools/crosstools cmake --build --preset amiga
    ctest --preset amiga

The first command fetches
[AmigaPorts' common CMake functions](https://github.com/AmigaPorts/cmake-amiga-common-library)
into `external`. The tests run outside the container and need
[volamos](https://github.com/sidick/volamos) 0.28 or later. The libraries end up in
`build/amiga/68000` and `build/amiga/68020`.

This makes the release archive, `build/amiga/dist/mylib_library.lha`, and tests it:

    tools/crosstools cmake --build --preset dist
    tools/crosstools cmake -G Ninja -S tests/dist -B build/dist-test
    tools/crosstools cmake --build build/dist-test
    ctest --test-dir build/dist-test

## Licence

The template is under the BSD Zero Clause License: do what you like with it, and choose any
licence for your library.
