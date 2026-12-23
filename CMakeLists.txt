# With an Amiga toolchain file this builds the library, its tests and the release
# archive. Without one it builds the portable part and tests it on the host.
# See "Building" in README.md, and CMakePresets.json.
cmake_minimum_required(VERSION 3.21)

# library/version.h has the version, for the library as well.
file(STRINGS library/version.h version_lines REGEX "^#define LIB_(VERSION|REVISION) ")
list(TRANSFORM version_lines REPLACE "^#define LIB_[A-Z]+ +([0-9]+).*" "\\1")
list(JOIN version_lines "." version)

if(DEFINED M68K_CPU AND NOT CMAKE_TOOLCHAIN_FILE AND NOT DEFINED ENV{CMAKE_TOOLCHAIN_FILE})
    message(FATAL_ERROR "The Amiga build needs a toolchain file. Run this with tools/crosstools.")
endif()
project(mylib.library VERSION ${version} LANGUAGES C)

enable_testing()

# CMake's own -O3 and -DNDEBUG are not wanted: the targets have their own flags.
set(CMAKE_C_FLAGS_RELEASE "")

# The portable part.
set(SOURCES src/mylib.c)
set(INCLUDES ${PROJECT_SOURCE_DIR}/include ${PROJECT_SOURCE_DIR}/src)

if(AMIGA)
    include(cmake/amiga.cmake)
else()
    include(cmake/host.cmake)
endif()
