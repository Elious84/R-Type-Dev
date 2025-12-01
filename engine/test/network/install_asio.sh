#!/bin/bash

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ASIO_VERSION="1.30.2"

echo "Downloading Asio $ASIO_VERSION (header-only)..."

# Create local include directory
mkdir -p "$SCRIPT_DIR/include"

# Download Asio
cd /tmp
wget -q "https://github.com/chriskohlhoff/asio/archive/asio-$ASIO_VERSION.tar.gz" -O asio.tar.gz

# Extract
tar -xzf asio.tar.gz

# Copy headers
cp -r "asio-asio-$ASIO_VERSION/asio/include/asio" "$SCRIPT_DIR/include/"
cp -r "asio-asio-$ASIO_VERSION/asio/include/asio.hpp" "$SCRIPT_DIR/include/"

# Cleanup
rm -rf "asio-asio-$ASIO_VERSION" asio.tar.gz

echo "✅ Asio installed to $SCRIPT_DIR/include"
echo ""
echo "You can now run: ./build_standalone.sh"
