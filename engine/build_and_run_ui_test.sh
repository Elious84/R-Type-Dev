#!/bin/bash

# UI Test Build and Run Script

echo "==================================="
echo "UI Menu & Input Control Test"
echo "==================================="
echo ""

# Create build directory if it doesn't exist
if [ ! -d "build" ]; then
    echo "Creating build directory..."
    mkdir build
fi

cd build

# Run CMake
echo "Running CMake..."
cmake .. || { echo "CMake failed!"; exit 1; }

# Build the ui_test target
echo ""
echo "Building ui_test..."
make ui_test || { echo "Build failed!"; exit 1; }

echo ""
echo "==================================="
echo "Build successful!"
echo "==================================="
echo ""
echo "Starting UI test..."
echo "Press F1 in the application for help"
echo ""

# Run the test
./ui_test

echo ""
echo "Test ended."
