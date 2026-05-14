# Copyright 2026 Michael Hope <michaelh@juju.nz>
# SPDX-License-Identifier: MIT

find_program(CA65 ca65 REQUIRED)
find_program(LD65 ld65 REQUIRED)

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

add_custom_command(
  OUTPUT rom.bin
  COMMAND
  ${Python3_EXECUTABLE} ${TOP}/tools/mixrom.py
  DEPENDS a1basic.bin wozmon.bin
  VERBATIM
)
add_custom_target(rom DEPENDS rom.bin)

add_executable(apple1
        main.cc apple1.cc apple1.h
        ${THIRD_PARTY}/linux_conio/linux_conio.cpp
)
add_dependencies(apple1 rom)
target_include_directories(apple1 PRIVATE
        ${TOP}
        ${CMAKE_CURRENT_BINARY_DIR}
)
target_link_libraries(apple1 PRIVATE w65c02v1)
