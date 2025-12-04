# R-Type

A multiplayer game built with C++20, using a custom ECS architecture, raylib for graphics, and ASIO for networking.

## Quick Start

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

## Project Structure

- `client/` - Game client with raylib graphics
- `server/` - Game server with ASIO networking
- `engine/` - Core ECS engine and systems
- `docs/` - Documentation

## Dependencies

All dependencies are managed via vcpkg (see `vcpkg.json`):
- ASIO - Networking
- raylib - Graphics and input
- Lua - Scripting
- spdlog - Logging
- msgpack - Serialization
- fmt - String formatting

## Documentation

- [Docker Setup](DOCKER.md) - Complete Docker guide
- [Dependencies](DEPENDENCIES.md) - Dependency information
- [Engine Documentation](docs/engine.md) - Engine architecture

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

## License

[Add your license here]
