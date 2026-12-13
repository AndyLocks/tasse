# SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
#
# SPDX-License-Identifier: GPL-3.0-or-later

file(GLOB_RECURSE TESTS CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
)

message(STATUS "Adding tests:")
foreach(TEST IN LISTS TESTS)
  get_filename_component(TEST_NAME "${TEST}" NAME_WE)
  add_executable("${TEST_NAME}" "${TEST}")
  target_compile_definitions("${TEST_NAME}" PRIVATE
    DEBUG
    APP_NAME="${PROJECT_NAME}${TEST_NAME}"
  )
  add_test(
    NAME "${TEST_NAME}"
    COMMAND $<TARGET_FILE:${TEST_NAME}>
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/data"
  )

  message(STATUS "|   ${TEST_NAME}: ${TEST}")
endforeach()
