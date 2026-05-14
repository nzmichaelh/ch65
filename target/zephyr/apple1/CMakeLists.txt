# Copyright 2026 Michael Hope <michaelh@juju.nz>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.13.1)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(app LANGUAGES C CXX)

set(TOP ${CMAKE_CURRENT_SOURCE_DIR}/../../..)
set(THIRD_PARTY ${TOP}/third_party)

find_program(CA65 ca65 REQUIRED)
find_program(LD65 ld65 REQUIRED)

add_subdirectory(${TOP}/cores ${CMAKE_CURRENT_BINARY_DIR}/cores)

add_custom_command(
  OUTPUT wozmon.o
  COMMAND
  ${CA65} -g -l wozmon.lst -o wozmon.o ${THIRD_PARTY}/6502/asm/wozmon/wozmon.s
  DEPENDS ${THIRD_PARTY}/6502/asm/wozmon/wozmon.s
  VERBATIM
)

add_custom_command(
  OUTPUT wozmon.bin
  COMMAND
  ${LD65} -C ${THIRD_PARTY}/cc65/cfg/none.cfg
  -vm -m wozmon.map -o wozmon.bin wozmon.o
  DEPENDS wozmon.o
  VERBATIM
)
add_custom_target(wozmon DEPENDS wozmon.bin)

add_custom_command(
  OUTPUT a1basic.o
  COMMAND
  ${CA65} -g -l a1basic.lst -o a1basic.o ${THIRD_PARTY}/6502/asm/a1basic/a1basic.s
  DEPENDS ${THIRD_PARTY}/6502/asm/a1basic/a1basic.s
  VERBATIM
)

add_custom_command(
  OUTPUT a1basic.bin
  COMMAND
  ${LD65} -C ${THIRD_PARTY}/cc65/cfg/none.cfg
  -vm -m a1basic.map -o a1basic.bin a1basic.o
  DEPENDS a1basic.o
  VERBATIM
)
add_custom_target(a1basic DEPENDS a1basic.bin)

add_custom_command(
  OUTPUT rom.bin
  COMMAND
  ${Python3_EXECUTABLE} ${TOP}/tools/mixrom.py
  DEPENDS a1basic.bin wozmon.bin
  VERBATIM
)
add_custom_target(rom DEPENDS rom.bin)

target_sources(app PRIVATE
  main.cc
  ${TOP}/apple1/apple1.h
  ${TOP}/apple1/apple1.cc
)
add_dependencies(app w65c02v1 rom)

target_include_directories(app PRIVATE
  ${TOP}
  ${CMAKE_CURRENT_BINARY_DIR}
)

target_link_libraries(app PRIVATE w65c02v1)
