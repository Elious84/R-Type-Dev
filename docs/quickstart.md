
# Quickstart
### Using Docker (Recommended)

The easiest way to build and run the project on any platform:

```bash
# Build and start all services
docker-compose up --build

# Or use the Makefile
make docker-build
make docker-up
```

See [DOCKER.md](DOCKER.md) for detailed Docker instructions.

### Manual Installation

#### Linux/macOS

```bash
# Install dependencies and build
./install.sh

# Build the project
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=$HOME/.local/share/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build

# Run
./build/bin/r-type_server
./build/bin/r-type_client
```

#### Windows

```powershell
# Install vcpkg manually, then:
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release

# Run
.\build\bin\Release\r-type_server.exe
.\build\bin\Release\r-type_client.exe
```

## Dependencies
See [dependencies.md](devops/DEPENDENCIES.md)

## Development

### Docker Development Mode

```bash
# Start with live code reloading
docker-compose -f docker-compose.yml -f docker-compose.dev.yml up

# Or use Make
make docker-dev
```

### Building Tests

```bash
cmake -B build -S . -DBUILD_TESTING=ON -DCMAKE_TOOLCHAIN_FILE=<vcpkg-toolchain>
cmake --build build
ctest --test-dir build
```