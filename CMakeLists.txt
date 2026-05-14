# Copyright 2026 Michael Hope <michaelh@juju.nz>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 4.2)
project(ch81 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -ggdb3")

set(TOP ${CMAKE_CURRENT_SOURCE_DIR})
set(THIRD_PARTY ${TOP}/third_party)

find_package(Python3 REQUIRED COMPONENTS Interpreter)
find_program(CLANG_FORMAT clang-format REQUIRED)

enable_testing()

add_subdirectory(cores)
add_subdirectory(apple1)
