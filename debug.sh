#!/usr/bin/env bash
set -euo pipefail

# Conan (Debug)
uvx conan install . -of build-debug -s build_type=Debug --build=missing

# CMake configure + build (Preset 사용)
cmake --preset debug
cmake --build --preset debug

./build-debug/tetris