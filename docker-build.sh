#!/bin/bash

# Docker build script for R-Type Engine
# Builds engine executable for Linux

set -e

echo "=== R-Type Engine Docker Build Script ==="
echo ""

# Parse arguments
BUILD_TARGET="${1:-engine}"
PLATFORM="${2:-linux}"
BUILD_TYPE="${3:-Release}"

# Create output directory
mkdir -p "build/docker-output"

# Build engine (only target available)
case $BUILD_TARGET in
    engine|all)
        echo "Building engine for ${PLATFORM}..."
        docker build -f build-scripts/Dockerfile --target engine-binary --output "build/docker-output/${PLATFORM}" \
            --build-arg BUILD_TYPE="${BUILD_TYPE}" .
        ;;
    
    server|client)
        echo "Warning: ${BUILD_TARGET} is not available. Only 'engine' target is supported."
        echo "Building engine instead..."
        docker build -f build-scripts/Dockerfile --target engine-binary --output "build/docker-output/${PLATFORM}" \
            --build-arg BUILD_TYPE="${BUILD_TYPE}" .

        # Create proper directory structure for assets
        echo "Setting up asset paths..."
        if [ -d "build/docker-output/${PLATFORM}/assets" ] && [ -d "build/docker-output/${PLATFORM}/bin" ]; then
            # Create a parent directory structure that matches the expected paths
            rm -rf "build/docker-output/${PLATFORM}/run"
            mkdir -p "build/docker-output/${PLATFORM}/run"
            mv "build/docker-output/${PLATFORM}/bin" "build/docker-output/${PLATFORM}/run/"
            mv "build/docker-output/${PLATFORM}/assets" "build/docker-output/${PLATFORM}/run/"

            # Create convenience scripts and copy executables to repo root bin directory
            mkdir -p "./bin/${PLATFORM}"
            for executable in "build/docker-output/${PLATFORM}/run/bin"/*; do
                if [ -f "$executable" ] && [ -x "$executable" ]; then
                    exe_name=$(basename "$executable")
                    cat > "build/docker-output/${PLATFORM}/run_${exe_name}.sh" << EOF
#!/bin/bash
cd "\$(dirname "\$0")/run"
./bin/${exe_name} "\$@"
EOF
                    chmod +x "build/docker-output/${PLATFORM}/run_${exe_name}.sh"

                    # Copy executable to repository root bin directory
                    cp "$executable" "./bin/${PLATFORM}/"
                fi
            done

            # Also copy assets to repo root bin directory
            if [ ! -d "./bin/${PLATFORM}/assets" ]; then
                cp -r "build/docker-output/${PLATFORM}/run/assets" "./bin/${PLATFORM}/"
            fi
        fi
        ;;

    *)
        echo "Usage: $0 [engine|all] [linux|windows] [Debug|Release]"
        echo ""
        echo "Examples:"
        echo "  $0                    # Build engine for Linux (Release)"
        echo "  $0 engine linux       # Build engine for Linux"
        echo "  $0 engine linux Debug # Build engine for Linux in Debug mode"
        exit 1
        ;;
esac

echo ""
echo "=== Build Complete! ==="
echo ""
echo "Engine executable is in: build/docker-output/${PLATFORM}/bin/engine"
echo ""
if [ -f "build/docker-output/${PLATFORM}/bin/engine" ]; then
    echo "Engine binary found!"
    ls -lh "build/docker-output/${PLATFORM}/bin/engine"
else
    echo "Warning: Engine binary not found at expected location"
    echo "Checking build output directory:"
    ls -la "build/docker-output/${PLATFORM}/" 2>/dev/null || echo "  (directory not found)"
fi
echo ""

# Show file info
if [ -f "build/docker-output/engine" ]; then
    echo "File info:"
    ls -lh "build/docker-output/engine"
    echo ""
    echo "File type:"
    file "build/docker-output/engine"
fi
