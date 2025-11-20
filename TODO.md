# R-Type Project TODO List

## Phase 1: Project Setup & Dependencies

### 1.1 Define Dependencies (conanfile.txt)
- [ ] Add networking library (asio/1.30.2)
- [ ] Add graphics libraries for client:
  - [ ] glfw/3.4 (window/input management)
  - [ ] glad/0.1.36 (OpenGL loader)
  - [ ] glm/1.0.1 (math library)
  - [ ] stb/cci.20230920 (image loading)
- [ ] Add serialization library (msgpack-cxx/6.1.0)
- [ ] Add audio library (openal-soft/1.23.1)
- [ ] Add logging library (spdlog/1.14.1)
- [ ] Add string formatting library (fmt/10.2.1)
- [ ] Add testing framework (gtest/1.14.0)
- [ ] Add debug UI library (imgui/1.90.4)
- [ ] Configure generators (CMakeDeps, CMakeToolchain)
- [ ] Set library options (shared vs static)

### 1.2 CMake Configuration (CMakeLists.txt)
- [ ] Configure find_package() for all dependencies
- [ ] Set up compiler flags and warnings
- [ ] Configure platform-specific settings (Windows/Linux)
- [ ] Set up include directories
- [ ] Configure output directories for binaries

### 1.3 Server Implementation (server/)
- [ ] Create server/CMakeLists.txt
- [ ] Define server source files structure
- [ ] Implement basic server executable target
- [ ] Link required libraries (networking, serialization)

### 1.4 Client Implementation (client/)
- [ ] Create client/CMakeLists.txt
- [ ] Define client source files structure
- [ ] Implement basic client executable target
- [ ] Link required libraries (graphics, networking, serialization)

## Phase 2: GitHub Actions - Build Workflow

### 2.1 System Dependencies
- [ ] Identify Linux system packages needed (X11, OpenGL, etc.)
- [ ] Identify Windows system packages needed (if any)
- [ ] Create step to install Linux dependencies via apt-get
- [ ] Create step to install Windows dependencies (if needed)

### 2.2 Package Manager Setup
- [ ] Add Python setup step
- [ ] Add Conan installation step
- [ ] Configure Conan profile detection
- [ ] Set up Conan cache directory

### 2.3 Dependency Caching
- [ ] Configure cache action for Conan packages (~/.conan2)
- [ ] Set cache key based on conanfile.txt hash
- [ ] Set restore-keys for partial cache hits
- [ ] Test cache effectiveness

### 2.4 Dependency Installation
- [ ] Run conan install command
- [ ] Configure output folder structure
- [ ] Set build policy (--build=missing or never)
- [ ] Handle system package manager mode
- [ ] Add timeout for long builds
- [ ] Verify toolchain file generation

### 2.5 CMake Configuration
- [ ] Run cmake configuration command
- [ ] Point to Conan toolchain file (correct path with cmake_layout)
- [ ] Set build type (Release/Debug)
- [ ] Handle platform-specific generators

### 2.6 Build Targets
- [ ] Build r-type_server target
- [ ] Build r-type_client target
- [ ] Handle build errors gracefully
- [ ] Set parallel build jobs

### 2.7 Artifact Upload
- [ ] Identify correct binary output paths
- [ ] Configure artifact upload action
- [ ] Set artifact names per platform
- [ ] Include necessary runtime files (DLLs, assets, etc.)

## Phase 3: Additional Workflows (Optional)

### 3.1 Test Workflow (test.yml)
- [ ] Set up test framework (Google Test, Catch2, etc.)
- [ ] Build test targets
- [ ] Run server tests
- [ ] Run client tests
- [ ] Generate coverage reports
- [ ] Upload coverage to Codecov

### 3.2 Lint Workflow (lint.yml)
- [ ] Install clang-format
- [ ] Run format checks
- [ ] Install clang-tidy
- [ ] Generate compile_commands.json
- [ ] Run static analysis
- [ ] Set up commitlint

### 3.3 Release Workflow (release.yml)
- [ ] Extract version from git tag
- [ ] Generate changelog
- [ ] Build release binaries
- [ ] Package with README/LICENSE
- [ ] Create GitHub release
- [ ] Upload release assets

### 3.4 Deploy Workflow (deploy.yml)
- [ ] Configure SSH access to server
- [ ] Download build artifacts
- [ ] Stop running server
- [ ] Backup current binary
- [ ] Upload new binary
- [ ] Start server
- [ ] Run health checks
- [ ] Implement rollback on failure

## Current Priority Order

1. **IMMEDIATE**: Define dependencies in conanfile.txt
2. **IMMEDIATE**: Update CMakeLists.txt with find_package() calls
3. **IMMEDIATE**: Create server/CMakeLists.txt and client/CMakeLists.txt
4. **HIGH**: Implement build.yml workflow steps
5. **MEDIUM**: Test local build before pushing
6. **LOW**: Implement other workflows (test, lint, release, deploy)

## Notes
- Start with minimal dependencies and add more as needed
- Test locally with `conan install` and `cmake` before committing
- Use `--build=missing` carefully - it can cause timeouts on CI
- Consider using prebuilt binaries when available
- cmake_layout creates nested build directories (build/build/Release/)
