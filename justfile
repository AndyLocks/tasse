# SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
#
# SPDX-License-Identifier: GPL-3.0-or-later

alias b := build
alias i := init
alias c := clean
alias clear := clean
alias s := start
alias r := redo
alias t := test

# Builds all targets if no argument is passed
[group('cmake')]
[arg("target", pattern="|debug|release|test-release|debug-release")]
build target='': (init)
  if [[ -z "{{target}}" || "{{target}}" = "release" ]]; then cmake --build --preset release; fi
  if [[ -z "{{target}}" || "{{target}}" = "debug-release" ]]; then cmake --build --preset debug-release; fi
  if [[ -z "{{target}}" || "{{target}}" = "debug" ]]; then cmake --build --preset debug; fi
  if [[ -z "{{target}}" || "{{target}}" = "test-release" ]]; then cmake --build --preset test-release; fi

# Builds all targets and runs all tests if no argument is passed
[group('cmake')]
[arg("target", pattern="|debug|test-release|debug-release")]
test target='': (build target)
  if [[ -z "{{target}}" || "{{target}}" = "debug" ]]; then ctest --output-on-failure --preset debug; fi
  if [[ -z "{{target}}" || "{{target}}" = "test-release" ]]; then ctest --output-on-failure --preset test-release; fi
  if [[ -z "{{target}}" || "{{target}}" = "debug-release" ]]; then ctest --output-on-failure --preset debug-release; fi

# Init the build directory and all presets
[group('cmake')]
init:
  cmake -B build -S .
  cmake --preset release
  cmake --preset debug-release
  cmake --preset debug
  cmake --preset test-release

# Remove the build directory
[group('cmake')]
clean:
  rm -rf build

# Add the binary to PATH: source <(just env)
[arg("target", pattern="debug|release|test-release|debug-release")]
env target='release':
  if [[ "{{target}}" = "release" || "{{target}}" = "debug-release" || "{{target}}" = "debug" || "{{target}}" = "test-release" ]]; then echo 'export PATH="{{justfile_directory()}}/build/{{target}}:$PATH"'; fi

# Just init it, build, and test it
[group('cmake')]
start: init test
# Just clear all, init, build, and test it
[default]
[group('cmake')]
redo: clean init test
