#!/usr/bin/env bash
set -e
cd "$(dirname "$0")"
cmake -S src -B build_ninja -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build_ninja
