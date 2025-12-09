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

# Determine the target stage based on platform
BINARIES_TARGET="binaries-linux"
if [ "$PLATFORM" = "windows" ]; then
    BINARIES_TARGET="binaries-windows"
fi

case $BUILD_TARGET in
    server|client|engine|all)
        echo "Building ${BUILD_TARGET} for ${PLATFORM}..."
        docker build -f build-scripts/Dockerfile --target "${BINARIES_TARGET}" --output "build/docker-output/${PLATFORM}" \
            --build-arg BUILD_TYPE="${BUILD_TYPE}" .
        ;;
    
    *)
        echo "Usage: $0 [server|client|engine|all] [linux|windows] [Debug|Release]"
        echo ""
        echo "Examples:"
        echo "  $0                    # Build everything for Linux (Release)"
        echo "  $0 server linux       # Build server for Linux"
        echo "  $0 all linux          # Build all for Linux"
        echo "  $0 all linux Debug    # Build all for Linux in Debug mode"
        exit 1
        ;;
esac

echo ""
echo "=== Build Complete! ==="
echo ""
echo "Executables are in: build/docker-output/${PLATFORM}/bin/"
echo ""
echo "Available binaries:"
ls -1 "build/docker-output/${PLATFORM}/bin/" 2>/dev/null || echo "  (none found)"
echo ""
