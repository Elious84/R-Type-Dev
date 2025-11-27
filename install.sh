#!/bin/bash

set -e

echo "=== R-Type Development Environment Setup ==="
echo ""

# Detect OS
if [ -f /etc/os-release ]; then
    . /etc/os-release
    OS=$ID
else
    echo "Cannot detect OS. Exiting."
    exit 1
fi

echo "Detected OS: $OS"
echo ""

# Install system dependencies based on OS
case $OS in
    ubuntu|debian)
        echo "Installing dependencies for Ubuntu/Debian..."
        sudo apt-get update
        sudo apt-get install -y \
            build-essential \
            cmake \
            git \
            pkg-config \
            libgl1-mesa-dev \
            libglu1-mesa-dev \
            libx11-dev \
            libxcursor-dev \
            libxinerama-dev \
            libxrandr-dev \
            libopenal-dev
        ;;
    
    fedora|rhel|centos)
        echo "Installing dependencies for Fedora/RHEL/CentOS..."
        sudo dnf install -y \
            gcc \
            gcc-c++ \
            cmake \
            git \
            pkgconfig \
            mesa-libGL-devel \
            mesa-libGLU-devel \
            libX11-devel \
            libXcursor-devel \
            libXinerama-devel \
            libXrandr-devel \
            openal-soft-devel
        ;;
    
    arch|manjaro)
        echo "Installing dependencies for Arch Linux/Manjaro..."
        sudo pacman -Sy --needed --noconfirm \
            base-devel \
            cmake \
            git \
            pkgconf \
            mesa \
            glu \
            libx11 \
            libxcursor \
            libxinerama \
            libxrandr \
            openal
        ;;
    
    *)
        echo "Unsupported OS: $OS"
        echo "Please install dependencies manually:"
        echo "  - build-essential/base-devel"
        echo "  - cmake, git, pkg-config"
        echo "  - OpenGL, GLU, X11, Xcursor, Xinerama, Xrandr"
        echo "  - OpenAL"
        exit 1
        ;;
esac

echo ""
echo "System dependencies installed successfully!"
echo ""

# Setup vcpkg
VCPKG_DIR="$HOME/.local/share/vcpkg"

if [ -d "$VCPKG_DIR" ]; then
    echo "vcpkg already exists at $VCPKG_DIR"
    read -p "Do you want to update it? (y/n) " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        echo "Updating vcpkg..."
        cd "$VCPKG_DIR"
        git pull
        ./bootstrap-vcpkg.sh -disableMetrics
    fi
else
    echo "Installing vcpkg to $VCPKG_DIR..."
    mkdir -p "$(dirname "$VCPKG_DIR")"
    git clone https://github.com/microsoft/vcpkg.git "$VCPKG_DIR"
    cd "$VCPKG_DIR"
    ./bootstrap-vcpkg.sh -disableMetrics
fi

echo ""
echo "vcpkg setup complete!"
echo ""

# Install project dependencies
echo "Installing project dependencies with vcpkg..."
cd "$(dirname "$0")"
"$VCPKG_DIR/vcpkg" install

echo ""
echo "=== Setup Complete! ==="
echo ""
echo "To build the project, run:"
echo "  cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=$VCPKG_DIR/scripts/buildsystems/vcpkg.cmake"
echo "  cmake --build build"
echo ""
echo "Executables will be in: build/bin/"
echo ""
