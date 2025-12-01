#!/bin/bash

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

echo "Building standalone network examples with Asio..."

# Find Asio include path
ASIO_FLAGS=""

# Try local include first
if [ -d "$SCRIPT_DIR/include/asio" ]; then
    echo "Using local Asio: $SCRIPT_DIR/include"
    ASIO_FLAGS="-I$SCRIPT_DIR/include"
# Try Conan 2
elif [ -d "$HOME/.conan2/p" ]; then
    ASIO_PATH=$(find "$HOME/.conan2/p" -type d -name "asio*" 2>/dev/null | head -1)
    if [ -n "$ASIO_PATH" ]; then
        ASIO_INCLUDE=$(find "$ASIO_PATH" -type d -path "*/include" 2>/dev/null | head -1)
        if [ -n "$ASIO_INCLUDE" ]; then
            echo "Using Asio from Conan 2: $ASIO_INCLUDE"
            ASIO_FLAGS="-I$ASIO_INCLUDE"
        fi
    fi
# Try Conan 1
elif [ -d "$HOME/.conan/data/asio" ]; then
    ASIO_PATH=$(find "$HOME/.conan/data/asio" -type d -name "include" 2>/dev/null | head -1)
    if [ -n "$ASIO_PATH" ]; then
        echo "Using Asio from Conan 1: $ASIO_PATH"
        ASIO_FLAGS="-I$ASIO_PATH"
    fi
# Try system
elif [ -d "/usr/include/asio" ]; then
    echo "Using system Asio"
    ASIO_FLAGS=""
fi

# Download if not found
if [ -z "$ASIO_FLAGS" ] && [ ! -d "/usr/include/asio" ]; then
    echo "⚠️  Asio not found!"
    echo "   Installing Asio locally..."
    chmod +x "$SCRIPT_DIR/install_asio.sh"
    "$SCRIPT_DIR/install_asio.sh"
    ASIO_FLAGS="-I$SCRIPT_DIR/include"
fi

CXXFLAGS="-std=c++17 -Wall -Wextra -g $ASIO_FLAGS"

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
