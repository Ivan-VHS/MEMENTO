cmake_minimum_required(VERSION 3.16)
project(MEMENTONativeAccess LANGUAGES C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

include(CTest)
add_subdirectory(native/rift)
add_subdirectory(native/function_access)
