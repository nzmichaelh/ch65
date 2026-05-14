# Copyright 2026 Michael Hope <michaelh@juju.nz>
# SPDX-License-Identifier: MIT

add_library(linux_conio
    ${CMAKE_SOURCE_DIR}/third_party/linux_conio/linux_conio.cpp
    ${CMAKE_SOURCE_DIR}/third_party/linux_conio/linux_conio.h
)
target_include_directories(linux_conio PUBLIC ${CMAKE_SOURCE_DIR}/third_party/linux_conio)

add_library(console INTERFACE console.h)

add_library(keyboard keyboard.cc keyboard.h)
target_include_directories(keyboard PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_library(display display.cc display.h)
target_include_directories(display PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_library(std_console INTERFACE std_console.h)
target_link_libraries(std_console INTERFACE linux_conio)
target_include_directories(std_console INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
