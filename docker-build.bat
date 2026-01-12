@echo off
REM Docker build script for R-Type Engine
REM Builds engine executable for Linux

echo === R-Type Engine Docker Build Script ===
echo.

set BUILD_TYPE=%1
if "%BUILD_TYPE%"=="" set BUILD_TYPE=Release

REM Create output directory
if not exist "build" mkdir build
if not exist "build\docker-output" mkdir build\docker-output

echo Building engine for Linux (%BUILD_TYPE%)...

REM Build the engine executable using Docker
docker build -f build-scripts/Dockerfile --target engine-binary --build-arg BUILD_TYPE=%BUILD_TYPE% --output build/docker-output .

echo.
echo === Build Complete! ===
echo.
echo Engine executable is at: build\docker-output\engine
echo.
echo To run the engine (in WSL or Linux):
echo   ./build/docker-output/engine
echo.

REM Show file info if available
if exist "build\docker-output\engine" (
    echo File info:
    dir build\docker-output\engine
)
