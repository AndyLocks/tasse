# SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
#
# SPDX-License-Identifier: GPL-3.0-or-later

cmake_minimum_required(VERSION 3.20)

project(tasse C)

set(CMAKE_C_COMPILER gcc)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_EXTENSIONS ON)


file(GLOB_RECURSE SOURCES
  "${CMAKE_SOURCE_DIR}/src/*.c"
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_compile_definitions(tasse PRIVATE
  $<$<CONFIG:Debug>:APP_NAME="${PROJECT_NAME}">
  $<$<CONFIG:Debug>:DEBUG>

  $<$<CONFIG:Release>:APP_NAME="${PROJECT_NAME}">

  $<$<CONFIG:DRelease>:APP_NAME="${PROJECT_NAME}">
  $<$<CONFIG:DRelease>:DEBUG>
)

target_compile_options(tasse PRIVATE
  $<$<CONFIG:Debug>:
  -g
  -O0
  -Wall
  -Wextra
  -Wpedantic
  -Wstringop-overflow
  -Wuninitialized
  -Wunused
  -Wmismatched-dealloc
  -Wfree-nonheap-object
  -fsanitize=address
  -fsanitize=undefined
  >

  $<$<CONFIG:Release>:
  -O3
  >

  $<$<CONFIG:DRelease>:
  -g
  -O3
  -Wall
  -Wextra
  -Wpedantic
  -Wstringop-overflow
  -Wuninitialized
  -Wunused
  -Wmismatched-dealloc
  -Wfree-nonheap-object
  -fsanitize=address
  -fsanitize=undefined
  >
)

target_link_options(tasse PRIVATE
  $<$<CONFIG:Debug>:
  -fsanitize=address
  -fsanitize=undefined
  >

  $<$<CONFIG:DRelease>:
  -fsanitize=address
  -fsanitize=undefined
  >
)

option(BUILD_TESTS "Build tests" OFF)

if(BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
