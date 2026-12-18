cmake_minimum_required(VERSION 3.16)
project(MEMENTORiftNative LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(memento_rift STATIC src/rift.c src/lifecycle.c src/capsule.c include/memento/rift.h)
target_include_directories(memento_rift PUBLIC include)
if(UNIX)
    target_link_libraries(memento_rift PUBLIC m)
endif()
if(MSVC)
    target_compile_options(memento_rift PRIVATE /W4 /sdl /utf-8)
else()
    target_compile_options(memento_rift PRIVATE
        -Wall -Wextra -Wpedantic -Wconversion -Wshadow
    )
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(memento_rift_tests tests/test_rift.c)
    add_executable(memento_capsule_tests tests/test_capsule.c)
    target_link_libraries(memento_rift_tests PRIVATE memento_rift)
    add_test(NAME memento_rift_contracts COMMAND memento_rift_tests)
    target_link_libraries(memento_capsule_tests PRIVATE memento_rift)
    add_test(NAME memento_capsule_contracts COMMAND memento_capsule_tests)
endif()
