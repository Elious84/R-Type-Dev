@echo off
REM Docker setup test script for Windows
REM Verifies that Docker images build and run correctly

setlocal enabledelayedexpansion

echo === R-Type Docker Setup Test ===
echo.

set TESTS_PASSED=0
set TESTS_FAILED=0

REM Check prerequisites
echo Checking prerequisites...

docker --version >nul 2>&1
if %errorlevel% equ 0 (
    echo [PASS] Docker is installed
    set /a TESTS_PASSED+=1
) else (
    echo [FAIL] Docker is not installed
    set /a TESTS_FAILED+=1
    goto :end
)

docker-compose --version >nul 2>&1
if %errorlevel% equ 0 (
    echo [PASS] Docker Compose is installed
    set /a TESTS_PASSED+=1
) else (
    echo [FAIL] Docker Compose is not installed
    set /a TESTS_FAILED+=1
    goto :end
)

docker info >nul 2>&1
if %errorlevel% equ 0 (
    echo [PASS] Docker daemon is running
    set /a TESTS_PASSED+=1
) else (
    echo [FAIL] Docker daemon is not running
    set /a TESTS_FAILED+=1
    goto :end
)

echo.
echo Building Docker images...
echo.

REM Build server
echo [INFO] Building server image...
docker build --target server -t r-type-server:test . >nul 2>&1
if %errorlevel% equ 0 (
    echo [PASS] Server image built successfully
    set /a TESTS_PASSED+=1
) else (
    echo [FAIL] Server image build failed
    set /a TESTS_FAILED+=1
    goto :end
)

REM Build client
echo [INFO] Building client image...
docker build --target client -t r-type-client:test . >nul 2>&1
if %errorlevel% equ 0 (
    echo [PASS] Client image built successfully
    set /a TESTS_PASSED+=1
) else (
    echo [FAIL] Client image build failed
    set /a TESTS_FAILED+=1
    goto :end
)

echo.
echo Testing images...
echo.

REM Test server image
echo [INFO] Testing server image...
docker run --rm r-type-server:test echo Server container works >nul 2>&1
if %errorlevel% equ 0 (
    echo [PASS] Server container runs successfully
    set /a TESTS_PASSED+=1
) else (
    echo [FAIL] Server container failed to run
    set /a TESTS_FAILED+=1
)

REM Test client image
echo [INFO] Testing client image...
docker run --rm r-type-client:test echo Client container works >nul 2>&1
if %errorlevel% equ 0 (
    echo [PASS] Client container runs successfully
    set /a TESTS_PASSED+=1
) else (
    echo [FAIL] Client container failed to run
    set /a TESTS_FAILED+=1
)

echo.
echo Image information:
docker images | findstr "r-type.*test"

REM Cleanup
echo.
echo [INFO] Cleaning up test images...
docker rmi r-type-server:test r-type-client:test >nul 2>&1

:end
echo.
echo === Test Summary ===
echo Passed: %TESTS_PASSED%
echo Failed: %TESTS_FAILED%
echo.

if %TESTS_FAILED% equ 0 (
    echo All tests passed!
    echo.
    echo You can now run:
    echo   docker-compose up --build
    exit /b 0
) else (
    echo Some tests failed!
    exit /b 1
)
