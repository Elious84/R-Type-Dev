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
if not exist "build\docker-output\%PLATFORM%" mkdir build\docker-output\%PLATFORM%

REM Build engine (only target available)
if "%BUILD_TARGET%"=="engine" (
    echo Building engine for %PLATFORM%...
    docker build -f build-scripts/Dockerfile --target engine-binary --build-arg BUILD_TYPE=%BUILD_TYPE% --output build/docker-output/%PLATFORM% .
    goto :end
)

if "%BUILD_TARGET%"=="all" (
    echo Building engine for %PLATFORM%...
    docker build -f build-scripts/Dockerfile --target engine-binary --build-arg BUILD_TYPE=%BUILD_TYPE% --output build/docker-output/%PLATFORM% .
    goto :end
)

if "%BUILD_TARGET%"=="server" (
    echo Warning: server is not available. Only 'engine' target is supported.
    echo Building engine instead...
    docker build -f build-scripts/Dockerfile --target engine-binary --build-arg BUILD_TYPE=%BUILD_TYPE% --output build/docker-output/%PLATFORM% .
    goto :end
)

if "%BUILD_TARGET%"=="client" (
    echo Warning: client is not available. Only 'engine' target is supported.
    echo Building engine instead...
    docker build -f build-scripts/Dockerfile --target engine-binary --build-arg BUILD_TYPE=%BUILD_TYPE% --output build/docker-output/%PLATFORM% .
    goto :end
)

echo Usage: %0 [engine^|all] [linux^|windows] [Debug^|Release]
echo.
echo Examples:
echo   %0                    # Build engine for Linux (Release)
echo   %0 engine linux       # Build engine for Linux
echo   %0 engine linux Debug # Build engine for Linux in Debug mode
exit /b 1

echo.
echo === Build Complete! ===
echo.
echo Engine executable is in: build\docker-output\%PLATFORM%\bin\engine
echo.
if exist "build\docker-output\%PLATFORM%\bin\engine" (
    echo Engine binary found!
    dir build\docker-output\%PLATFORM%\bin\engine
) else (
    echo Warning: Engine binary not found at expected location
    echo Checking build output directory:
    dir build\docker-output\%PLATFORM% 2>nul
)
echo.

REM Show file info if available
if exist "build\docker-output\engine" (
    echo File info:
    dir build\docker-output\engine
)
