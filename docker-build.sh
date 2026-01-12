#!/bin/bash

# Docker build script for R-Type Engine
# Builds engine executable for Linux

set -e

echo "=== R-Type Engine Docker Build Script ==="
echo ""

# Parse arguments
BUILD_TYPE="${1:-Release}"

# Create output directory
mkdir -p "build/docker-output"

echo "Building engine for Linux (${BUILD_TYPE})..."

# Build the engine executable using Docker
docker build -f build-scripts/Dockerfile --target engine-binary --output "build/docker-output" \
    --build-arg BUILD_TYPE="${BUILD_TYPE}" .

# Make the executable... executable
chmod +x "build/docker-output/engine"

echo ""
echo "=== Build Complete! ==="
echo ""
echo "Engine executable is at: build/docker-output/engine"
echo ""
echo "To run the engine:"
echo "  ./build/docker-output/engine"
echo ""

# Show file info
if [ -f "build/docker-output/engine" ]; then
    echo "File info:"
    ls -lh "build/docker-output/engine"
    echo ""
    echo "File type:"
    file "build/docker-output/engine"
fi
