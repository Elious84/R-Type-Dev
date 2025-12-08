# Docker Build System

This document explains how to use Docker to build R-Type executables for different platforms.

## Overview

The Docker build system compiles the R-Type project and extracts the executables to your local filesystem. This allows you to:
- Build Linux binaries on any platform (Windows, macOS, Linux)
- Ensure consistent build environments
- Avoid installing dependencies locally

## Quick Start

### Windows
```cmd
.\docker-build.bat all linux
```

### Linux/macOS
```bash
./docker-build.sh all linux
```

## Usage

### Build Scripts

**Windows:**
```cmd
docker-build.bat [target] [platform] [build_type]
```

**Linux/macOS:**
```bash
./docker-build.sh [target] [platform] [build_type]
```

### Parameters

- **target**: What to build
  - `server` - Build server only
  - `client` - Build client only
  - `engine` - Build engine only
  - `all` - Build everything (default)

- **platform**: Target platform
  - `linux` - Linux binaries (default)
  - `windows` - Windows binaries (not yet implemented)

- **build_type**: Build configuration
  - `Release` - Optimized build (default)
  - `Debug` - Debug build with symbols

### Examples

```bash
# Build everything for Linux (Release)
./docker-build.sh

# Build server only for Linux
./docker-build.sh server linux

# Build all targets in Debug mode
./docker-build.sh all linux Debug

# Build client for Linux
./docker-build.sh client linux
```

## Output

Executables are placed in:
```
build/docker-output/<platform>/bin/
```

For example, after building for Linux:
```
build/docker-output/linux/bin/
├── r-type_server
├── r-type_client
├── engine
├── ui_test
├── audio_test
└── test_graphics_components
```

## Running the Binaries

### On Linux
The binaries can be run directly:
```bash
./build/docker-output/linux/bin/r-type_server
./build/docker-output/linux/bin/r-type_client
./build/docker-output/linux/bin/engine -t server -p 8080
```

### On Windows
Linux binaries won't run natively on Windows. You can:
1. Use WSL (Windows Subsystem for Linux)
2. Build natively on Windows using CMake
3. Wait for Windows cross-compilation support

## Docker Compose (Legacy)

The docker-compose.yml is kept for reference but is no longer the primary build method. It was designed to run containers, not extract binaries.

## Troubleshooting

### Docker not running
Make sure Docker Desktop is running before executing build scripts.

### Permission denied (Linux/macOS)
Make the script executable:
```bash
chmod +x docker-build.sh
```

### Build fails
- Check Docker has enough resources (RAM, disk space)
- Try cleaning Docker cache: `docker system prune -a`
- Check the error messages in the build output

## Technical Details

### Build Process
1. Base image (Ubuntu 24.04) with build tools
2. Install vcpkg and dependencies
3. Compile the project with CMake + Ninja
4. Extract binaries using `docker build --output`

### Why Ubuntu 24.04?
- GCC 13 with C++23 support (required for `<stdfloat>`)
- Modern toolchain
- Good vcpkg compatibility

### Cross-compilation
Windows cross-compilation using MinGW is planned but not yet implemented. For now, build Windows binaries natively on Windows.
