#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p build-core
c++ -std=c++17 -O2 -Iinclude src/algorithms.cpp src/engine.cpp tests/test_core.cpp -o build-core/restaurant_tests
./build-core/restaurant_tests
