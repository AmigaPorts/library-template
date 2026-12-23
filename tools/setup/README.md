# mylib.library

What the library does, in a sentence or two.

- `Libs-68000/mylib.library` runs on any Amiga with Kickstart 2.0 or later.
  `Libs-68020/mylib.library` is faster, and is for a 68020, 68030, 68040 or 68060.
- The functions are described in the autodoc, which the build makes from
  `library/sfd/mylib_lib.sfd` and `autodocs/mylib.txt`: `build/amiga/gen/mylib.doc`.

[docs/library-guide.md](docs/library-guide.md) says how to add a function and make a release.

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
