cmake_minimum_required(VERSION 3.20)
project(csys-os VERSION 0.0.1 LANGUAGES C ASM_NASM)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_ASM_NASM_OBJECT_FORMAT elf64)
set(CMAKE_ASM_NASM_FLAGS_DEBUG "-g -F dwarf")

option(CSYS_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" ON)
option(CSYS_ENABLE_ANALYZER "Enable GCC -fanalyzer static analysis" OFF)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(CompilerWarnings)

add_subdirectory(proj/kernel)