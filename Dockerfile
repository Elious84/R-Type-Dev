# Multi-stage Dockerfile for R-Type project
# Supports both Linux and Windows containers

# Stage 1: Base image with vcpkg and dependencies
FROM ubuntu:22.04 AS base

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

# Stage 2: Dependencies installation
FROM base AS dependencies

WORKDIR /workspace

# Copy vcpkg manifest
COPY vcpkg.json .

# Install project dependencies with vcpkg
RUN vcpkg install --triplet=x64-linux

# Install sol2 manually (header-only library)
RUN git clone --depth 1 --branch v3.3.0 https://github.com/ThePhD/sol2.git /opt/sol2 && \
    mkdir -p /opt/vcpkg/installed/x64-linux/include && \
    cp -r /opt/sol2/include/sol /opt/vcpkg/installed/x64-linux/include/

# Stage 3: Build stage
FROM dependencies AS builder

# Copy source code
COPY . .

# Configure and build the project
RUN cmake -B build -S . \
    -DCMAKE_TOOLCHAIN_FILE=${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake \
    -DCMAKE_BUILD_TYPE=Release \
    -G Ninja \
    && cmake --build build --config Release

# Stage 4: Server runtime
FROM ubuntu:22.04 AS server

# Install runtime dependencies only
RUN apt-get update && apt-get install -y \
    libstdc++6 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy server binary from builder
COPY --from=builder /workspace/build/bin/r-type_server .

# Expose default server port (adjust as needed)
EXPOSE 8080

CMD ["./r-type_server"]

# Stage 5: Client runtime (for testing/headless scenarios)
FROM ubuntu:22.04 AS client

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

# Copy client binary from builder
COPY --from=builder /workspace/build/bin/r-type_client .

CMD ["./r-type_client"]
