#!/bin/bash

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ENGINE_DIR="$SCRIPT_DIR/../.."

echo "Building simple network examples..."

INCLUDES="-I $ENGINE_DIR/components/include \
          -I $ENGINE_DIR/entity/include \
          -I $ENGINE_DIR/global/include \
          -I $ENGINE_DIR/registry/include \
          -I $ENGINE_DIR/sparse_array/include \
          -I $ENGINE_DIR/systems/include"

SOURCES="$ENGINE_DIR/systems/src/net_transport.cpp"

CXXFLAGS="-std=c++17 -Wall -Wextra -g"

echo "Building simple server..."
g++ $CXXFLAGS $INCLUDES \
    $SCRIPT_DIR/simple_server.cpp \
    $SOURCES \
    -o $SCRIPT_DIR/simple_server

echo "✅ Server built: simple_server"

# Try to build with raylib if available
if pkg-config --exists raylib 2>/dev/null; then
    echo "Building simple client with Raylib..."
    RAYLIB_FLAGS=$(pkg-config --cflags --libs raylib)
    g++ $CXXFLAGS $INCLUDES \
        $SCRIPT_DIR/simple_client_raylib.cpp \
        $SOURCES \
        $RAYLIB_FLAGS \
        -o $SCRIPT_DIR/simple_client_raylib
    echo "✅ Client built: simple_client_raylib"
else
    echo "⚠️  Raylib not found, skipping client build"
    echo "   Install with: sudo apt-get install libraylib-dev"
fi

echo ""
echo "Build complete!"
echo ""
echo "To run:"
echo "  Server: ./simple_server [port]"
if [ -f "$SCRIPT_DIR/simple_client_raylib" ]; then
    echo "  Client: ./simple_client_raylib [server_ip] [port]"
fi
