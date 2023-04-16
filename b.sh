#!/bin/bash

clang++ rtod.cpp src/*.cpp -o rtod -lGL -lX11 -pthread -march=native -mtune=native -std=c++17 -fopenmp -Ofast  src/tigr.c -lGL -lX11
