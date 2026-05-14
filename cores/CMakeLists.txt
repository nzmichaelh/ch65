# Copyright 2026 Michael Hope <michaelh@juju.nz>
# SPDX-License-Identifier: MIT

find_program(CLANG_FORMAT clang-format REQUIRED)

add_custom_command(
  OUTPUT w65c02v1-run.h
  COMMAND
  ${Python3_EXECUTABLE} ${TOP}/tools/gendispatch.py
  --opcodes=${TOP}/third_party/c64ref/src/6502/cpu_6502.txt
  --opcodes=${TOP}/third_party/c64ref/src/6502/cpu_65c02.txt
  --out=w65c02v1-run.h &&
  ${CLANG_FORMAT} -i w65c02v1-run.h
  DEPENDS
  ${TOP}/tools/gendispatch.py
  ${TOP}//third_party/c64ref/src/6502/cpu_6502.txt
  ${TOP}//third_party/c64ref/src/6502/cpu_65c02.txt
  VERBATIM
)

add_library(w65c02v1 INTERFACE w65c02v1.h w65c02v1-run.h)
target_include_directories(w65c02v1 INTERFACE
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_CURRENT_BINARY_DIR}
)
