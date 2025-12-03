# Docker Setup for R-Type

This document explains how to build and run the R-Type project using Docker, with full compatibility between Windows and Linux.

## Prerequisites

- Docker Desktop (Windows/Mac) or Docker Engine (Linux)
- Docker Compose (usually included with Docker Desktop)
- At least 4GB of free disk space for the build

## Quick Start

### Using Docker Compose (Recommended)

```bash
# Build and start all services
docker-compose up --build

# Start in detached mode (background)
docker-compose up -d

# Stop all services
docker-compose down

# View logs
docker-compose logs -f
```

### Using Build Scripts

**Linux/macOS:**
```bash
chmod +x docker-build.sh
./docker-build.sh all
```

**Windows:**
```cmd
docker-build.bat all
```

## Building Individual Components

### Server Only

**Linux/macOS:**
```bash
./docker-build.sh server
```

**Windows:**
```cmd
docker-build.bat server
```

**Manual:**
```bash
docker build --target server -t r-type-server:latest .
```

### Client Only

**Linux/macOS:**
```bash
./docker-build.sh client
```

**Windows:**
```cmd
docker-build.bat client
```

**Manual:**
```bash
docker build --target client -t r-type-client:latest .
```

## Running Containers

### Server

```bash
# Run server on port 8080
docker run -p 8080:8080 r-type-server:latest

# Run with custom port
docker run -p 9000:8080 r-type-server:latest

# Run in background
docker run -d -p 8080:8080 --name r-type-server r-type-server:latest
```

### Client

**Note:** Running GUI applications in Docker requires additional setup.

**Linux (X11 forwarding):**
```bash
# Allow X11 connections
xhost +local:docker

# Run client
docker run --rm \
  -e DISPLAY=$DISPLAY \
  -v /tmp/.X11-unix:/tmp/.X11-unix:ro \
  r-type-client:latest

# Revoke X11 access when done
xhost -local:docker
```

**Windows:**
For Windows, you'll need an X server like VcXsrv or Xming:
1. Install and start VcXsrv/Xming
2. Set DISPLAY environment variable
3. Run the client container

**macOS:**
Requires XQuartz for X11 forwarding.

## Docker Architecture

The Dockerfile uses multi-stage builds for optimization:

1. **base**: Ubuntu 22.04 with vcpkg and system dependencies
2. **dependencies**: Installs all vcpkg packages from vcpkg.json
3. **builder**: Compiles the project using CMake
4. **server**: Minimal runtime image for the server (~200MB)
5. **client**: Runtime image for the client with GUI libraries

## Customization

### Build Arguments

You can customize the build with Docker build arguments:

```bash
# Use different base image
docker build --build-arg BASE_IMAGE=ubuntu:24.04 -t r-type-server .

# Change build type
docker build --build-arg BUILD_TYPE=Debug -t r-type-server .
```

### Environment Variables

Configure the containers using environment variables:

```bash
# Server
docker run -e LOG_LEVEL=debug -p 8080:8080 r-type-server:latest

# Client
docker run -e SERVER_HOST=192.168.1.100 -e SERVER_PORT=8080 r-type-client:latest
```

### Volumes

Mount configuration files or data directories:

```bash
# Mount config directory
docker run -v $(pwd)/config:/app/config:ro -p 8080:8080 r-type-server:latest

# Mount save data
docker run -v $(pwd)/data:/app/data r-type-server:latest
```

## Development Workflow

### Building for Development

For faster iteration during development, you can mount the source code:

```bash
# Build only the dependencies stage
docker build --target dependencies -t r-type-deps .

# Run with source mounted (for development)
docker run -it --rm \
  -v $(pwd):/workspace \
  -w /workspace \
  r-type-deps \
  bash -c "cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=/opt/vcpkg/scripts/buildsystems/vcpkg.cmake && cmake --build build"
```

### Debugging

Run an interactive shell in the container:

```bash
# Server container
docker run -it --rm r-type-server:latest bash

# Builder stage (with all tools)
docker run -it --rm $(docker build -q --target builder .) bash
```

## Troubleshooting

### Build Fails with vcpkg Errors

If vcpkg fails to install packages:
```bash
# Clear Docker build cache
docker builder prune -a

# Rebuild without cache
docker build --no-cache -t r-type-server:latest .
```

### Client Display Issues on Linux

If the client can't connect to the display:
```bash
# Check DISPLAY variable
echo $DISPLAY

# Allow local connections
xhost +local:docker

# Try with host network
docker run --rm --network host -e DISPLAY=$DISPLAY r-type-client:latest
```

### Permission Issues

If you encounter permission errors:
```bash
# Run as current user
docker run --user $(id -u):$(id -g) r-type-server:latest
```

### Windows-Specific Issues

- Ensure Docker Desktop is using Linux containers (not Windows containers)
- Check that WSL2 backend is enabled for better performance
- Verify that file sharing is enabled for your project directory

## Performance Tips

1. **Use BuildKit**: Enable Docker BuildKit for faster builds
   ```bash
   export DOCKER_BUILDKIT=1
   docker build -t r-type-server:latest .
   ```

2. **Layer Caching**: The Dockerfile is optimized for layer caching. Dependencies are installed before copying source code.

3. **Multi-stage Builds**: Final images are minimal, containing only runtime dependencies.

4. **Parallel Builds**: Use Ninja generator (already configured) for faster compilation.

## CI/CD Integration

Example GitHub Actions workflow:

```yaml
name: Docker Build

on: [push, pull_request]

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v3
      
      - name: Build Server
        run: docker build --target server -t r-type-server:latest .
      
      - name: Build Client
        run: docker build --target client -t r-type-client:latest .
      
      - name: Test Server
        run: docker run --rm r-type-server:latest --version
```

## Additional Resources

- [Docker Documentation](https://docs.docker.com/)
- [vcpkg Documentation](https://vcpkg.io/)
- [CMake Documentation](https://cmake.org/documentation/)

## Support

For issues specific to the Docker setup, please check:
1. Docker daemon is running
2. Sufficient disk space available
3. Network connectivity for downloading dependencies
4. Docker version is up to date (20.10+)
