cmake_minimum_required(VERSION 3.16)
project(IVHFunctionAccess LANGUAGES C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(ivh_function_access STATIC
    src/registry.c
    src/project_catalog.c
    src/project_actions.c
)
target_include_directories(ivh_function_access PUBLIC include)
target_include_directories(ivh_function_access PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../rift/include)
if(MSVC)
    target_compile_options(ivh_function_access PRIVATE /W4 /sdl /utf-8)
else()
    target_compile_options(ivh_function_access PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif()
if(TARGET memento_rift)
    target_link_libraries(ivh_function_access PUBLIC memento_rift)
else()
    # The focused function-access workflow configures this directory alone.
    # Compile the same C RIFT core into that standalone target.
    target_sources(ivh_function_access PRIVATE ../rift/src/rift.c ../rift/src/capsule.c)
endif()

add_executable(function_access src/main.c)
target_link_libraries(function_access PRIVATE ivh_function_access)
if(WIN32)
    add_executable(function_access_gui WIN32 src/win32_main.c)
    target_link_libraries(function_access_gui PRIVATE ivh_function_access user32 gdi32)
    if(MSVC)
        target_compile_options(function_access_gui PRIVATE /W4 /sdl /utf-8)
    else()
        target_compile_options(function_access_gui PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
    endif()
endif()

include(CTest)
if(BUILD_TESTING)
    # The repository-root build already defines this test in native/rift.
    # Keep an independently named copy only for the focused directory build.
    if(NOT TARGET memento_capsule_tests)
        if(TARGET memento_rift)
            add_executable(function_access_capsule_tests ../rift/tests/test_capsule.c)
            target_link_libraries(function_access_capsule_tests PRIVATE memento_rift)
        else()
            add_executable(function_access_capsule_tests
                ../rift/tests/test_capsule.c
                ../rift/src/rift.c
                ../rift/src/capsule.c
            )
            target_include_directories(function_access_capsule_tests PRIVATE ../rift/include)
            if(UNIX)
                target_link_libraries(function_access_capsule_tests PRIVATE m)
            endif()
        endif()
        add_test(NAME memento_capsule_contracts COMMAND function_access_capsule_tests)
    endif()
    add_executable(function_access_tests tests/test_registry.c)
    target_link_libraries(function_access_tests PRIVATE ivh_function_access)
    add_test(NAME function_access_registry COMMAND function_access_tests)
endif()
