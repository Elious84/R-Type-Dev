@echo off
REM Docker build script for R-Type project
REM Builds executables for Linux and Windows

echo === R-Type Docker Build Script ===
echo.

set BUILD_TARGET=%1
set PLATFORM=%2
set BUILD_TYPE=%3

if "%BUILD_TARGET%"=="" set BUILD_TARGET=all
if "%PLATFORM%"=="" set PLATFORM=linux
if "%BUILD_TYPE%"=="" set BUILD_TYPE=Release

REM Create output directory
if not exist "build\docker-output" mkdir build\docker-output
if not exist "build\docker-output\%PLATFORM%" mkdir build\docker-output\%PLATFORM%

REM Determine the target stage based on platform
set BINARIES_TARGET=binaries-linux
if "%PLATFORM%"=="windows" set BINARIES_TARGET=binaries-windows

if "%BUILD_TARGET%"=="server" (
    echo Building server for %PLATFORM%...
    docker build -f build-scripts/Dockerfile --target %BINARIES_TARGET% --build-arg BUILD_TYPE=%BUILD_TYPE% --output build/docker-output/%PLATFORM% .
    goto :end
)

if "%BUILD_TARGET%"=="client" (
    echo Building client for %PLATFORM%...
    docker build -f build-scripts/Dockerfile --target %BINARIES_TARGET% --build-arg BUILD_TYPE=%BUILD_TYPE% --output build/docker-output/%PLATFORM% .
    goto :end
)

if "%BUILD_TARGET%"=="engine" (
    echo Building engine for %PLATFORM%...
    docker build -f build-scripts/Dockerfile --target %BINARIES_TARGET% --build-arg BUILD_TYPE=%BUILD_TYPE% --output build/docker-output/%PLATFORM% .
    goto :end
)

if "%BUILD_TARGET%"=="all" (
    echo Building all targets for %PLATFORM%...
    docker build -f build-scripts/Dockerfile --target %BINARIES_TARGET% --build-arg BUILD_TYPE=%BUILD_TYPE% --output build/docker-output/%PLATFORM% .
    goto :end
)

echo Usage: %0 [server^|client^|engine^|all] [linux^|windows] [Debug^|Release]
echo.
echo Examples:
echo   %0                    # Build everything for Linux (Release)
echo   %0 server linux       # Build server for Linux
echo   %0 all linux          # Build all for Linux
echo   %0 all linux Debug    # Build all for Linux in Debug mode
exit /b 1

:end
echo.
echo === Build Complete! ===
echo.
echo Executables are in: build\docker-output\%PLATFORM%\bin\
echo.
echo Available binaries:
dir /b build\docker-output\%PLATFORM%\bin 2>nul
echo.
