#!/bin/bash

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ENGINE_DIR="$SCRIPT_DIR/../.."

echo "Building network examples (NO external dependencies)..."

INCLUDES="-I $ENGINE_DIR/components/include \
          -I $ENGINE_DIR/entity/include \
          -I $ENGINE_DIR/global/include \
          -I $ENGINE_DIR/registry/include \
          -I $ENGINE_DIR/sparse_array/include \
          -I $ENGINE_DIR/systems/include"

# Ne pas inclure Entity.cpp et Exceptions.cpp car ils dépendent de SFML
SOURCES="$ENGINE_DIR/systems/src/net_transport.cpp"

CXXFLAGS="-std=c++17 -Wall -Wextra -g"

echo "Building server..."
g++ $CXXFLAGS $INCLUDES \
    -DSKIP_REGISTRY_IMPL \
    $SCRIPT_DIR/server_moving_blocks.cpp \
    $SOURCES \
    -o $SCRIPT_DIR/server_moving_blocks

echo "✅ Server built: server_moving_blocks"

echo "Building client..."
g++ $CXXFLAGS $INCLUDES \
    -DSKIP_REGISTRY_IMPL \
    $SCRIPT_DIR/client_moving_blocks.cpp \
    $SOURCES \
    -o $SCRIPT_DIR/client_moving_blocks

echo "✅ Client built: client_moving_blocks"

echo ""
echo "Build complete!"
echo ""
echo "To run:"
echo "  Server: ./server_moving_blocks [port]"
echo "  Client: ./client_moving_blocks [server_ip] [port]"
