#!/bin/bash

echo "Installing Raylib..."
echo ""

# Check if running with sudo
if [ "$EUID" -ne 0 ]; then
    echo "This script needs sudo privileges to install Raylib."
    echo "Please run: sudo ./install_raylib.sh"
    exit 1
fi

# Update package list
echo "Updating package list..."
apt-get update

# Install Raylib
echo ""
echo "Installing libraylib-dev..."
apt-get install -y libraylib-dev

# Verify installation
if pkg-config --exists raylib; then
    echo ""
    echo "✅ Raylib installed successfully!"
    echo ""
    pkg-config --modversion raylib
    echo ""
    echo "You can now build the client:"
    echo "  ./build_standalone.sh"
else
    echo ""
    echo "❌ Raylib installation failed"
    echo "Try manually: sudo apt-get install libraylib-dev"
    exit 1
fi
