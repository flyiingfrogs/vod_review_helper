#!/bin/bash
# Create build directory safely
mkdir -p build

# Move into build directory
cd build || { echo "Failed to enter build directory"; exit 1; }

# Run CMake with MinGW Makefiles
cmake -G "MinGW Makefiles" ..

# Build the project
mingw32-make

# Pause so you can see output if double-clicking the script
read -p "Build finished. Press Enter to exit..."