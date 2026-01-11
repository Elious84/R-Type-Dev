# Multi-stage Dockerfile for R-Type project
# Builds unified engine executable (server and client merged)
# Supports both Linux and Windows containers

# Stage 1: Base image with vcpkg and dependencies
FROM ubuntu:24.04 AS base

# Avoid interactive prompts during package installation
ENV DEBIAN_FRONTEND=noninteractive
ENV VCPKG_FORCE_SYSTEM_BINARIES=1

# Install system dependencies
# Note: libasound2-dev is required for raylib audio support (ALSA)
# libpulse-dev provides PulseAudio support as an alternative audio backend
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    curl \
    zip \
    unzip \
    tar \
    pkg-config \
    ninja-build \
    xorg-dev \
    libgl1-mesa-dev \
    libglu1-mesa-dev \
    libopenal-dev \
    libasound2-dev \
    libpulse-dev \
    libx11-dev \
    libxcursor-dev \
    libxinerama-dev \
    libxrandr-dev \
    libxi-dev \
    libreadline-dev \
    wget \
    liblua5.4-dev \
    && rm -rf /var/lib/apt/lists/*

ENV LUA_INCLUDE_DIR=/usr/include/lua5.4 \
    LUA_LIBRARIES=/usr/lib/x86_64-linux-gnu/liblua5.4.a

# Install vcpkg
WORKDIR /opt
RUN git clone https://github.com/microsoft/vcpkg.git && \
    cd vcpkg && \
    ./bootstrap-vcpkg.sh -disableMetrics

ENV VCPKG_ROOT=/opt/vcpkg
ENV PATH="${VCPKG_ROOT}:${PATH}"

# Stage 2a: Linux Dependencies installation
FROM base AS dependencies-linux

WORKDIR /workspace

# Copy vcpkg manifest
COPY build-scripts/vcpkg.json .

# Install project dependencies with vcpkg
RUN vcpkg install --triplet=x64-linux

# Install sol2 manually (header-only library)
RUN git clone --depth 1 --branch v3.3.1 https://github.com/ThePhD/sol2.git /opt/sol2 && \
    mkdir -p /opt/vcpkg/installed/x64-linux/include && \
    cp -r /opt/sol2/include/sol /opt/vcpkg/installed/x64-linux/include/

# Stage 2b: Windows cross-compilation dependencies
FROM base AS dependencies-windows

# Install MinGW-w64 for Windows cross-compilation
RUN apt-get update && apt-get install -y \
    mingw-w64 \
    g++-mingw-w64-x86-64 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace

# Copy vcpkg manifest
COPY build-scripts/vcpkg.json .

# Install project dependencies with vcpkg for Windows
RUN vcpkg install --triplet=x64-mingw-static

# Install sol2 manually (header-only library)
RUN git clone --depth 1 --branch v3.3.0 https://github.com/ThePhD/sol2.git /opt/sol2 && \
    mkdir -p /opt/vcpkg/installed/x64-mingw-static/include && \
    cp -r /opt/sol2/include/sol /opt/vcpkg/installed/x64-mingw-static/include/

# Stage 2: Default dependencies (Linux)
FROM dependencies-linux AS dependencies

# Stage 3a: Linux Build stage
FROM dependencies-linux AS builder-linux

# Copy source code
COPY . .
COPY build-scripts/CMakeLists.txt .

# Configure and build the project
ARG BUILD_TYPE=Release
RUN cmake -B build -S . \
    -DCMAKE_TOOLCHAIN_FILE=${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake \
    -DCMAKE_BUILD_TYPE=${BUILD_TYPE} \
    -G Ninja \
    && cmake --build build --config ${BUILD_TYPE}

# Stage 3b: Windows Build stage (cross-compilation)
FROM dependencies-windows AS builder-windows

# Copy source code
COPY . .
COPY build-scripts/CMakeLists.txt .

# Configure and build the project for Windows
ARG BUILD_TYPE=Release
RUN cmake -B build -S . \
    -DCMAKE_TOOLCHAIN_FILE=${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake \
    -DCMAKE_BUILD_TYPE=${BUILD_TYPE} \
    -DVCPKG_TARGET_TRIPLET=x64-mingw-static \
    -DVCPKG_APPLOCAL_DEPS=OFF \
    -DCMAKE_SYSTEM_NAME=Windows \
    -DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc \
    -DCMAKE_CXX_COMPILER=x86_64-w64-mingw32-g++ \
    -DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres \
    -DCMAKE_FIND_ROOT_PATH=/usr/x86_64-w64-mingw32 \
    -DCMAKE_FIND_ROOT_PATH_MODE_PROGRAM=NEVER \
    -DCMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY \
    -DCMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY \
    -G Ninja \
    && cmake --build build --config ${BUILD_TYPE}

# Stage 3: Default builder (Linux)
FROM builder-linux AS builder

# Stage 3.5a: Export Linux binaries (for docker build --output)
FROM scratch AS binaries-linux
COPY --from=builder-linux /workspace/build/bin /bin
COPY --from=builder-linux /workspace/engine/assets /assets

# Stage 3.5b: Export Windows binaries (for docker build --output)
FROM scratch AS binaries-windows
COPY --from=builder-windows /workspace/build/bin /bin
COPY --from=builder-windows /workspace/engine/assets /assets

# Stage 3.5: Default binaries export (Linux)
FROM binaries-linux AS binaries

# Stage 4: Runtime (unified server/client)
FROM ubuntu:24.04 AS runtime

# Install runtime dependencies
# Note: libasound2t64 and libpulse0 are required for raylib audio playback
# In Ubuntu 24.04, libasound2 is provided by libasound2t64
RUN apt-get update && apt-get install -y \
    libstdc++6 \
    libgl1 \
    libglu1-mesa \
    libopenal1 \
    libasound2t64 \
    libpulse0 \
    libx11-6 \
    libxcursor1 \
    libxinerama1 \
    libxrandr2 \
    libxi6 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy unified engine binary from builder
COPY --from=builder /workspace/build/bin/engine .

# Copy assets directory
COPY --from=builder /workspace/engine/assets ./assets

# Expose default server port (adjust as needed)
EXPOSE 8080

CMD ["./engine"]
