#!/bin/bash

# Docker build script for R-Type project
# Builds executables for Linux and Windows

set -e

echo "=== R-Type Docker Build Script ==="
echo ""

# Parse arguments
BUILD_TARGET="${1:-all}"
PLATFORM="${2:-linux}"
BUILD_TYPE="${3:-Release}"

# Create output directory
mkdir -p "build/docker-output/${PLATFORM}"

# Build engine (only target available)
case $BUILD_TARGET in
    engine|all)
        echo "Building engine for ${PLATFORM}..."
        docker build -f build-scripts/Dockerfile --target engine-binary --output "build/docker-output/${PLATFORM}" \
            --build-arg BUILD_TYPE="${BUILD_TYPE}" .
        ;;
    
    server|client)
        echo "Warning: ${BUILD_TARGET} is not available. Only 'engine' target is supported."
        echo "Building engine instead..."
        docker build -f build-scripts/Dockerfile --target engine-binary --output "build/docker-output/${PLATFORM}" \
            --build-arg BUILD_TYPE="${BUILD_TYPE}" .
        ;;
    
    *)
        echo "Usage: $0 [engine|all] [linux|windows] [Debug|Release]"
        echo ""
        echo "Examples:"
        echo "  $0                    # Build engine for Linux (Release)"
        echo "  $0 engine linux       # Build engine for Linux"
        echo "  $0 engine linux Debug # Build engine for Linux in Debug mode"
        exit 1
        ;;
esac

echo ""
echo "=== Build Complete! ==="
echo ""
echo "Engine executable is in: build/docker-output/${PLATFORM}/bin/engine"
echo ""
if [ -f "build/docker-output/${PLATFORM}/bin/engine" ]; then
    echo "Engine binary found!"
    ls -lh "build/docker-output/${PLATFORM}/bin/engine"
else
    echo "Warning: Engine binary not found at expected location"
    echo "Checking build output directory:"
    ls -la "build/docker-output/${PLATFORM}/" 2>/dev/null || echo "  (directory not found)"
fi
echo ""
