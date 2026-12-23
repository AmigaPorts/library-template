# Tests the release archive: the program is built with the headers in it alone, and run
# with the libraries in it.
#   cmake -G Ninja -S tests/dist -B build/dist-test
cmake_minimum_required(VERSION 3.21)
# For the toolchain file: the programs have their own flags for these.
foreach(var M68K_CPU M68K_FPU M68K_CRT)
    set(${var} custom CACHE STRING "")
endforeach()
project(mylib_library_test LANGUAGES C)
enable_testing()
set(CMAKE_C_FLAGS_RELEASE "")

cmake_path(SET ROOT NORMALIZE ${PROJECT_SOURCE_DIR}/../..)
include(${ROOT}/cmake/CPM-init.cmake)
set(ARCHIVE ${ROOT}/build/amiga/dist/mylib_library.lha CACHE FILEPATH "The release archive")
amiga_unpack_archive(${ARCHIVE} DIST)

# library/ has version.h.
amiga_program(test_library CPU 68000 OUTPUT test_library SOURCES ${ROOT}/tests/test_library.c
    INCLUDES ${DIST}/Developer/include ${ROOT}/library)
foreach(cpu 68000 68020)
    amiga_test(library-${cpu} CPU ${cpu} LIBS ${DIST}/Libs-${cpu}
        COMMAND ${PROJECT_BINARY_DIR}/test_library)
endforeach()
