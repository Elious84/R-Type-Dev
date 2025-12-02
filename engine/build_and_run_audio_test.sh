#!/bin/bash

# Build and run audio test
# Usage: ./build_and_run_audio_test.sh

echo "=== Building Audio Test ==="

# Create build directory if it doesn't exist
mkdir -p build
cd build

# Configure and build
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build . --target audio_test -j$(nproc)

if [ $? -eq 0 ]; then
    echo ""
    echo "=== Build Successful ==="
    echo "=== Running Audio Test ==="
    echo ""

    # Create assets directory structure if it doesn't exist
    mkdir -p ../assets/sounds
    mkdir -p ../assets/music

    echo ""
    echo "Note: Audio test requires audio files in assets/ directory"
    echo "See engine/assets/README.md for instructions on getting audio files"
    echo ""
    echo "The test will run without audio files (no sounds will play)"
    echo ""

    # Run the test
    ./audio_test
else
    echo ""
    echo "=== Build Failed ==="
    exit 1
fi
