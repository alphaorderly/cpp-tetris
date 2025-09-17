#!/usr/bin/env bash
set -euo pipefail

# Conan (Release)
uvx conan install . -of build-release -s build_type=Release --build=missing

# CMake configure + build (Preset 사용)
cmake --preset release
cmake --build --preset release

./build-release/tetris