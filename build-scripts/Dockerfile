# Dockerfile for building R-Type Engine executable
# Optimized for building a single engine executable that runs on host

# Stage 1: Base image with vcpkg and dependencies
FROM ubuntu:24.04 AS base

# Avoid interactive prompts during package installation
ENV DEBIAN_FRONTEND=noninteractive
ENV VCPKG_FORCE_SYSTEM_BINARIES=1

# Install system dependencies for building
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

# Stage 2: Dependencies installation
FROM base AS dependencies

WORKDIR /workspace

# Copy vcpkg manifest
COPY build-scripts/vcpkg.json .

# Install project dependencies with vcpkg
RUN vcpkg install --triplet=x64-linux

# Install sol2 manually (header-only library) - use v3.3.0 which supports Lua 5.4
RUN git clone --depth 1 --branch v3.3.0 https://github.com/ThePhD/sol2.git /opt/sol2

# Install nlohmann-json manually (header-only library)
RUN git clone --depth 1 --branch v3.12.0 https://github.com/nlohmann/json.git /opt/nlohmann-json

# Stage 3: Build stage - Engine only
FROM dependencies AS builder

# Copy source code
COPY . .

# Configure and build only the engine
ARG BUILD_TYPE=Release
RUN cmake -B build -S build-scripts \
    -DCMAKE_TOOLCHAIN_FILE=${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake \
    -DCMAKE_BUILD_TYPE=${BUILD_TYPE} \
    -DBUILD_TESTING=OFF \
    -DBUILD_ENGINE_TESTS=OFF \
    -DBUILD_ENGINE_ONLY=ON \
    -G Ninja \
    && cp -r /opt/sol2/include/sol /workspace/build/vcpkg_installed/x64-linux/include/ \
    && cp -r /opt/nlohmann-json/include/nlohmann /workspace/build/vcpkg_installed/x64-linux/include/ \
    && cmake --build build --config ${BUILD_TYPE} --target engine

# Stage 4: Export engine binary (for docker build --output)
# This stage exports the engine binary to be copied to the host
FROM scratch AS engine-binary
COPY --from=builder /workspace/build/bin/engine /bin/engine
