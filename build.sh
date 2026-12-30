#!/bin/sh
# Simple build without meson. Uses $CXX (default g++), needs X11 + OpenGL dev headers.
set -e
CXX=${CXX:-g++}
CC=${CC:-gcc}
$CC -O2 -c src/tigr.c -o tigr.o
$CXX -std=c++17 -Ofast -march=native -fopenmp rtod.cpp src/*.cpp tigr.o -o rtod -lGL -lX11 -pthread
rm -f tigr.o
