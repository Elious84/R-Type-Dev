@echo off
setlocal enabledelayedexpansion

echo === R-Type Development Environment Setup ===
echo.

:: Check for winget (preferred, built into Windows 10/11)
where winget >nul 2>nul
set "HAS_WINGET=%errorlevel%"

:: Check and install CMake
where cmake >nul 2>nul
if %errorlevel% neq 0 (
    echo CMake not found. Installing CMake...
    if %HAS_WINGET% equ 0 (
        echo Using winget...
        winget install --id Kitware.CMake -e --silent --accept-package-agreements --accept-source-agreements
    ) else (
        echo.
        echo ERROR: CMake not found and winget is not available.
        echo Please install CMake manually from: https://cmake.org/download/
        echo Or install winget from Microsoft Store: "App Installer"
        pause
        exit /b 1
    )
) else (
    echo CMake found!
)

:: Check and install Git
where git >nul 2>nul
if %errorlevel% neq 0 (
    echo Git not found. Installing Git...
    if %HAS_WINGET% equ 0 (
        echo Using winget...
        winget install --id Git.Git -e --silent --accept-package-agreements --accept-source-agreements
    ) else (
        echo.
        echo ERROR: Git not found and winget is not available.
        echo Please install Git manually from: https://git-scm.com/download/win
        echo Or install winget from Microsoft Store: "App Installer"
        pause
        exit /b 1
    )
) else (
    echo Git found!
)

:: Check for Visual Studio or Build Tools
where cl.exe >nul 2>nul
if %errorlevel% neq 0 (
    echo.
    echo Visual Studio Build Tools not found. Installing...
    echo This will take several minutes and requires ~7GB of disk space.
    if %HAS_WINGET% equ 0 (
        echo Using winget...
        winget install --id Microsoft.VisualStudio.2022.BuildTools -e --silent --accept-package-agreements --accept-source-agreements --override "--wait --quiet --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
        echo.
        echo Visual Studio Build Tools installed!
        echo Please restart your terminal and run this script again.
        pause
        exit /b 0
    ) else (
        echo.
        echo ERROR: Visual Studio Build Tools not found and winget is not available.
        echo Please install manually from: https://visualstudio.microsoft.com/downloads/
        echo Select "Build Tools for Visual Studio 2022" and install "Desktop development with C++"
        pause
        exit /b 1
    )
) else (
    echo Visual Studio Build Tools found!
)

echo.
echo All required tools installed!
echo.

:: Setup vcpkg
set "VCPKG_DIR=%USERPROFILE%\.local\share\vcpkg"

if exist "%VCPKG_DIR%" (
    echo vcpkg already exists at %VCPKG_DIR%
    set /p UPDATE="Do you want to update it? (y/n): "
    if /i "!UPDATE!"=="y" (
        echo Updating vcpkg...
        cd /d "%VCPKG_DIR%"
        git pull
        call bootstrap-vcpkg.bat -disableMetrics
    )
) else (
    echo Installing vcpkg to %VCPKG_DIR%...
    if not exist "%USERPROFILE%\.local\share" mkdir "%USERPROFILE%\.local\share"
    cd /d "%USERPROFILE%\.local\share"
    git clone https://github.com/microsoft/vcpkg.git vcpkg
    cd vcpkg
    call bootstrap-vcpkg.bat -disableMetrics
)

echo.
echo vcpkg setup complete!
echo.

:: Install project dependencies
echo Installing project dependencies with vcpkg...
cd /d "%~dp0"
"%VCPKG_DIR%\vcpkg.exe" install

echo.
echo === Setup Complete! ===
echo.
echo To build the project, run:
echo   cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=%VCPKG_DIR%\scripts\buildsystems\vcpkg.cmake
echo   cmake --build build
echo.
echo Executables will be in: build\bin\
echo.

endlocal
