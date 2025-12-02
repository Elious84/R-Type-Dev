@echo off
REM Docker build script for R-Type project
REM Works on Windows

echo === R-Type Docker Build Script ===
echo.

set BUILD_TARGET=%1
set BUILD_TYPE=%2

if "%BUILD_TARGET%"=="" set BUILD_TARGET=all
if "%BUILD_TYPE%"=="" set BUILD_TYPE=Release

if "%BUILD_TARGET%"=="server" (
    echo Building server only...
    docker build --target server -t r-type-server:latest .
    goto :end
)

if "%BUILD_TARGET%"=="client" (
    echo Building client only...
    docker build --target client -t r-type-client:latest .
    goto :end
)

if "%BUILD_TARGET%"=="all" (
    echo Building both server and client...
    docker build --target server -t r-type-server:latest .
    docker build --target client -t r-type-client:latest .
    goto :end
)

echo Usage: %0 [server^|client^|all] [Debug^|Release]
echo.
echo Examples:
echo   %0              # Build everything (Release)
echo   %0 server       # Build server only
echo   %0 client       # Build client only
echo   %0 all Debug    # Build everything in Debug mode
exit /b 1

:end
echo.
echo === Build Complete! ===
echo.
echo To run the containers:
echo   docker-compose up          # Start all services
echo   docker-compose up server   # Start server only
echo.
echo To run manually:
echo   docker run -p 8080:8080 r-type-server:latest
echo   docker run r-type-client:latest
echo.
