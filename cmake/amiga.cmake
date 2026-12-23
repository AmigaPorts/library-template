# mylib.library, its tests and the release archive. The functions that start with amiga_
# are AmigaPorts' common ones: their README.md is in external/ after the first run.
include(${PROJECT_SOURCE_DIR}/cmake/CPM-init.cmake)

amiga_sfd(mylib_sfd SFD library/sfd/mylib_lib.sfd
    NOTICE "See the file LICENSE"
    AUTODOC autodocs/mylib.txt AUTODOC_OPTIONS "--names=MyLib.*")

# ---- The library ----

# Both are released. The 68020 build is also for the 68030, 68040 and 68060.
foreach(cpu 68000 68020)
    # noexec.c first: it is what runs if somebody starts the library as a program. INIT
    # compiles for any CPU, so that the 68020 build can refuse to open on a 68000.
    amiga_objects(init-${cpu} CPU ${cpu} INIT SFD mylib_sfd INCLUDES ${INCLUDES}
        SOURCES library/noexec.c library/lib_main.c)
    amiga_objects(code-${cpu} CPU ${cpu} SFD mylib_sfd INCLUDES ${INCLUDES}
        SOURCES ${PROJECT_BINARY_DIR}/gen/mylib/gates.c ${SOURCES} library/memory.c)
    amiga_library(mylib-${cpu} CPU ${cpu} OUTPUT ${cpu}/mylib.library OBJECTS init-${cpu} code-${cpu})
    amiga_install(mylib-${cpu} STRIP DESTINATION Libs-${cpu})
endforeach()

# ---- Programs that use it ----

amiga_program(test_library CPU 68000 OUTPUT test_library SOURCES tests/test_library.c
    SFD mylib_sfd INCLUDES ${INCLUDES} library)
amiga_program(test_oldcpu CPU 68000 OUTPUT test_oldcpu SOURCES tests/test_oldcpu.c)

# ---- The release archive ----

amiga_install_sdk(mylib_sfd)
install(FILES include/mylib.h DESTINATION Developer/include)
install(FILES LICENSE release/README.txt release/mylib_library.readme DESTINATION .)
amiga_archive(dist NAME mylib_library README release/mylib_library.readme)

# ---- Tests ----

# Every function is tested, and those of earlier releases are where they were.
amiga_check_vectors(vectors mylib_sfd CALLED_IN tests/test_library.c FROZEN tests/released.sfd)

set(bin ${PROJECT_BINARY_DIR})
foreach(pair 68000/68000 68020/68020 68020/68030 68020/68040 68020/68060)
    string(REPLACE "/" ";" pair ${pair})
    list(GET pair 0 build)
    list(GET pair 1 cpu)
    amiga_test(${build}-on-${cpu}.library CPU ${cpu} LIBS ${bin}/${build} COMMAND ${bin}/test_library)
endforeach()
foreach(build 68000 68020)
    # Started as a program, the library does nothing.
    amiga_test(${build}.execute CPU ${build} LIBS ${bin}/${build} PLAIN RC 255
        COMMAND ${bin}/${build}/mylib.library)
endforeach()
# The 68020 build on a 68000 does not open, and nothing crashes.
amiga_test(68020-on-68000.refuses CPU 68000 LIBS ${bin}/68020 PLAIN COMMAND ${bin}/test_oldcpu)
