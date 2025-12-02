#!/bin/bash

# Build script for network examples
# Usage: ./build.sh [server|client|all]

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ENGINE_DIR="$SCRIPT_DIR/../.."

echo "Building network examples..."
echo "Engine directory: $ENGINE_DIR"

INCLUDES="-I $ENGINE_DIR/components/include \
          -I $ENGINE_DIR/entity/include \
          -I $ENGINE_DIR/global/include \
          -I $ENGINE_DIR/registry/include \
          -I $ENGINE_DIR/sparse_array/include \
          -I $ENGINE_DIR/systems/include"

SOURCES="$ENGINE_DIR/entity/src/Entity.cpp \
         $ENGINE_DIR/global/src/Exceptions.cpp \
         $ENGINE_DIR/systems/src/net_transport.cpp"

CXXFLAGS="-std=c++17 -Wall -Wextra -Werror -g"

build_server() {
    echo "Building server..."
    g++ $CXXFLAGS $INCLUDES \
        $SCRIPT_DIR/server_moving_blocks.cpp \
        $SOURCES \
        -o $SCRIPT_DIR/server_moving_blocks
    echo "✅ Server built: server_moving_blocks"
}

build_client() {
    echo "Building client..."
    g++ $CXXFLAGS $INCLUDES \
        $SCRIPT_DIR/client_moving_blocks.cpp \
        $SOURCES \
        -o $SCRIPT_DIR/client_moving_blocks
    echo "✅ Client built: client_moving_blocks"
}

case "${1:-all}" in
    server)
        build_server
        ;;
    client)
        build_client
        ;;
    all)
        build_server
        build_client
        ;;
    *)
        echo "Usage: $0 [server|client|all]"
        exit 1
        ;;
esac

echo ""
echo "Build complete!"
echo ""
echo "To run:"
echo "  Server: ./server_moving_blocks [port]"
echo "  Client: ./client_moving_blocks [server_ip] [port]"
