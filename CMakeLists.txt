cmake_minimum_required(VERSION 3.16)
project(MEMENTONativeAccess LANGUAGES C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_subdirectory(native/rift)
add_subdirectory(native/function_access)

# Three-layer framework contract, composition and evidence core.
add_subdirectory(frameworks/scale3)
