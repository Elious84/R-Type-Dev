# Windows Setup Guide

This guide helps Windows users get started with the R-Type project using Docker.

## Prerequisites

1. **Docker Desktop for Windows**
   - Download from: https://www.docker.com/products/docker-desktop
   - Ensure WSL2 backend is enabled (recommended for better performance)
   - Allocate at least 4GB RAM to Docker in settings

2. **Git for Windows** (if not already installed)
   - Download from: https://git-scm.com/download/win

## Quick Start

### Option 1: Using Docker (Easiest)

1. Open PowerShell or Command Prompt in the project directory

2. Build the project:
   ```cmd
   docker-build.bat all
   ```

3. Start the services:
   ```cmd
   docker-compose up
   ```

4. The server will be available at `localhost:8080`

### Option 2: Using Docker Compose

```cmd
REM Build and start everything
docker-compose up --build

REM Start in background
docker-compose up -d

REM View logs
docker-compose logs -f

REM Stop services
docker-compose down
```

## Building Individual Components

### Server Only
```cmd
docker-build.bat server
docker run -p 8080:8080 r-type-server:latest
```

### Client Only
```cmd
docker-build.bat client
docker run r-type-client:latest
```

## Development on Windows

### Using WSL2 (Recommended)

For the best development experience on Windows:

1. Install WSL2:
   ```powershell
   wsl --install
   ```

2. Install Ubuntu from Microsoft Store

3. Clone the repository in WSL:
   ```bash
   cd ~
   git clone <repository-url>
   cd R-Type-Dev
   ```

4. Follow the Linux instructions in the main README

### Using Visual Studio

If you prefer native Windows development:

1. Install Visual Studio 2022 with C++ workload
2. Install vcpkg:
   ```powershell
   git clone https://github.com/microsoft/vcpkg.git C:\vcpkg
   cd C:\vcpkg
   .\bootstrap-vcpkg.bat
   ```

3. Build the project:
   ```powershell
   cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
   cmake --build build --config Release
   ```

4. Run:
   ```powershell
   .\build\bin\Release\r-type_server.exe
   .\build\bin\Release\r-type_client.exe
   ```

## Troubleshooting

### Docker Desktop Not Starting

- Ensure Hyper-V is enabled (Windows 10/11 Pro)
- Or ensure WSL2 is properly installed (Windows 10/11 Home)
- Restart your computer after installation

### "Drive not shared" Error

1. Open Docker Desktop Settings
2. Go to Resources → File Sharing
3. Add your project directory
4. Click "Apply & Restart"

### Build is Very Slow

1. Open Docker Desktop Settings
2. Go to Resources
3. Increase CPU and Memory allocation
4. Enable WSL2 backend if not already enabled

### Line Ending Issues

The project includes a `.gitattributes` file that handles line endings automatically. If you encounter issues:

```powershell
# Reset line endings
git rm --cached -r .
git reset --hard
```

### Port Already in Use

If port 8080 is already in use:

```cmd
REM Find what's using the port
netstat -ano | findstr :8080

REM Kill the process (replace PID with actual process ID)
taskkill /PID <PID> /F

REM Or use a different port
docker run -p 9000:8080 r-type-server:latest
```

## Performance Tips

1. **Use WSL2 Backend**: Much faster than Hyper-V
2. **Allocate More Resources**: Give Docker more CPU/RAM in settings
3. **Use SSD**: Store project on SSD for faster builds
4. **Enable BuildKit**: Faster Docker builds
   ```powershell
   $env:DOCKER_BUILDKIT=1
   docker build -t r-type-server:latest .
   ```

## Running the Client on Windows

The client requires a display. For Docker:

1. Install VcXsrv or Xming (X Server for Windows)
2. Start the X Server
3. Set the DISPLAY variable:
   ```powershell
   $env:DISPLAY="host.docker.internal:0"
   docker run -e DISPLAY=$env:DISPLAY r-type-client:latest
   ```

Alternatively, run the client natively on Windows (see Visual Studio section above).

## Common Commands

```cmd
REM Build everything
docker-build.bat all

REM Start services
docker-compose up -d

REM View logs
docker-compose logs -f server
docker-compose logs -f client

REM Stop services
docker-compose down

REM Clean up
docker-compose down -v
docker system prune -a

REM Rebuild from scratch
docker-compose down -v
docker-compose build --no-cache
docker-compose up
```

## Getting Help

- Check Docker Desktop logs: Settings → Troubleshoot → View logs
- Verify Docker is running: `docker version`
- Test Docker: `docker run hello-world`
- Check WSL2: `wsl --status`

## Additional Resources

- [Docker Desktop Documentation](https://docs.docker.com/desktop/windows/)
- [WSL2 Documentation](https://docs.microsoft.com/en-us/windows/wsl/)
- [Main Docker Guide](DOCKER.md)
