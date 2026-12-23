# The portable part, for the host.
option(SANITIZE "Check memory use and undefined behaviour" OFF)

add_compile_options(-g -Wall -Wextra)
if(SANITIZE)
    set(sanitizers -fsanitize=address,undefined -fno-sanitize-recover=all)
    add_compile_options(-O1 ${sanitizers})
    add_link_options(${sanitizers})
else()
    add_compile_options(-O2)
endif()

add_executable(test_core tests/test_core.c ${SOURCES})
target_include_directories(test_core PRIVATE ${INCLUDES})
add_test(NAME core COMMAND test_core)
