#!/bin/bash

# Docker build script for R-Type project
# Works on Linux and macOS

set -e

echo "=== R-Type Docker Build Script ==="
echo ""

# Parse arguments
BUILD_TARGET="${1:-all}"
BUILD_TYPE="${2:-Release}"

case $BUILD_TARGET in
    server)
        echo "Building server only..."
        docker build --target server -t r-type-server:latest .
        ;;
    
    client)
        echo "Building client only..."
        docker build --target client -t r-type-client:latest .
        ;;
    
    all)
        echo "Building both server and client..."
        docker build --target server -t r-type-server:latest .
        docker build --target client -t r-type-client:latest .
        ;;
    
    *)
        echo "Usage: $0 [server|client|all] [Debug|Release]"
        echo ""
        echo "Examples:"
        echo "  $0              # Build everything (Release)"
        echo "  $0 server       # Build server only"
        echo "  $0 client       # Build client only"
        echo "  $0 all Debug    # Build everything in Debug mode"
        exit 1
        ;;
esac

echo ""
echo "=== Build Complete! ==="
echo ""
echo "To run the containers:"
echo "  docker-compose up          # Start all services"
echo "  docker-compose up server   # Start server only"
echo ""
echo "To run manually:"
echo "  docker run -p 8080:8080 r-type-server:latest"
echo "  docker run r-type-client:latest"
echo ""
