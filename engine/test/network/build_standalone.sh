#!/bin/bash

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

echo "Building standalone network examples (NO DEPS)..."

CXXFLAGS="-std=c++17 -Wall -Wextra -g"

echo "Building standalone server..."
g++ $CXXFLAGS \
    $SCRIPT_DIR/standalone_server.cpp \
    -o $SCRIPT_DIR/server

echo "✅ Server built: server"

# Try to build with raylib
if pkg-config --exists raylib 2>/dev/null; then
    echo "Building standalone client with Raylib (pkg-config)..."
    RAYLIB_FLAGS=$(pkg-config --cflags --libs raylib)
    g++ $CXXFLAGS \
        $SCRIPT_DIR/standalone_client_raylib.cpp \
        $RAYLIB_FLAGS \
        -o $SCRIPT_DIR/client
    echo "✅ Client built: client"
elif [ -f /usr/local/lib/libraylib.a ]; then
    echo "Building standalone client with Raylib (manual install)..."
    g++ $CXXFLAGS \
        -I/usr/local/include \
        $SCRIPT_DIR/standalone_client_raylib.cpp \
        -L/usr/local/lib -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 \
        -o $SCRIPT_DIR/client
    echo "✅ Client built: client"
else
    echo ""
    echo "⚠️  Raylib not found!"
    echo "   Install manually from: https://github.com/raysan5/raylib"
    echo ""
    echo "Server is ready but client needs Raylib to display graphics."
    exit 0
fi

echo ""
echo "✅ Build complete!"
echo ""
echo "To run:"
echo "  Terminal 1: ./server [port]"
echo "  Terminal 2: ./client [server_ip] [port]"
echo ""
echo "Example:"
echo "  ./server 4242"
echo "  ./client 127.0.0.1 4242"
