cmake_minimum_required(VERSION 3.21)

project(MEMENTODesktop VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets)

add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../native/rift"
                 "${CMAKE_CURRENT_BINARY_DIR}/memento-rift")

add_executable(memento-desktop WIN32 src/main.cpp)
target_include_directories(memento-desktop PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/../../native/rift/include")
target_link_libraries(memento-desktop PRIVATE memento_rift Qt6::Widgets)

if(MSVC)
    target_compile_options(memento-desktop PRIVATE /W4 /permissive- /EHsc /utf-8)
else()
    target_compile_options(memento-desktop PRIVATE
        -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif()

if(BUILD_TESTING)
    add_test(NAME memento-desktop-rift-persistence-smoke
             COMMAND memento-desktop --self-test)
    add_test(NAME memento-desktop-ui-smoke
             COMMAND memento-desktop --ui-smoke-test)
    set_tests_properties(memento-desktop-ui-smoke PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 15
    )
endif()
