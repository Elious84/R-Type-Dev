# Multi-stage Dockerfile for R-Type project
# Supports both Linux and Windows containers

# Stage 1: Base image with vcpkg and dependencies
FROM ubuntu:24.04 AS base

# Avoid interactive prompts during package installation
ENV DEBIAN_FRONTEND=noninteractive
ENV VCPKG_FORCE_SYSTEM_BINARIES=1

# Install system dependencies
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
    libx11-dev \
    libxcursor-dev \
    libxinerama-dev \
    libxrandr-dev \
    libxi-dev \
    && rm -rf /var/lib/apt/lists/*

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
RUN git clone --depth 1 --branch v3.3.0 https://github.com/ThePhD/sol2.git /opt/sol2 && \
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

# Stage 3.5b: Export Windows binaries (for docker build --output)
FROM scratch AS binaries-windows
COPY --from=builder-windows /workspace/build/bin /bin

# Stage 3.5: Default binaries export (Linux)
FROM binaries-linux AS binaries

# Stage 4: Server runtime
FROM ubuntu:24.04 AS server

# Install runtime dependencies only
RUN apt-get update && apt-get install -y \
    libstdc++6 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy engine binary from builder
COPY --from=builder /workspace/build/bin/engine .

# Expose default server port (adjust as needed)
EXPOSE 8080

CMD ["./engine", "-t", "server", "-p", "8080"]

# Stage 5: Client runtime (for testing/headless scenarios)
FROM ubuntu:24.04 AS client

# Install runtime dependencies
RUN apt-get update && apt-get install -y \
    libstdc++6 \
    libgl1 \
    libglu1-mesa \
    libopenal1 \
    libx11-6 \
    libxcursor1 \
    libxinerama1 \
    libxrandr2 \
    libxi6 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy engine binary from builder
COPY --from=builder /workspace/build/bin/engine .

CMD ["./engine", "-t", "client"]

# Stage 6: Engine runtime (for testing engine components)
FROM ubuntu:24.04 AS engine

# Install runtime dependencies
RUN apt-get update && apt-get install -y \
    libstdc++6 \
    libgl1 \
    libglu1-mesa \
    libopenal1 \
    libx11-6 \
    libxcursor1 \
    libxinerama1 \
    libxrandr2 \
    libxi6 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy engine binary from builder
COPY --from=builder /workspace/build/bin/engine .

CMD ["./engine"]
