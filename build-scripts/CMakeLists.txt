cmake_minimum_required(VERSION 3.20)
project(r-type VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Static linking for MinGW cross-compilation
if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++ -static")
    set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -static-libgcc -static-libstdc++ -static")
    # Prevent Windows GDI Rectangle conflict with raylib Rectangle
    # Set Windows version to Windows 10 for ASIO compatibility
    add_compile_definitions(NOGDI NOUSER _WIN32_WINNT=0x0A00)
    # Link Windows socket libraries for ASIO
    link_libraries(ws2_32 wsock32 mswsock)
endif()

# Compiler warnings
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Find packages
find_package(asio CONFIG REQUIRED)
find_package(raylib CONFIG REQUIRED)
find_package(Lua REQUIRED)
find_package(Stb REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(msgpack-cxx CONFIG REQUIRED)

# Build options
option(BUILD_TESTING "Build tests" OFF)
option(BUILD_ENGINE_ONLY "Build only the engine executable" OFF)

# Add subdirectories
# engine is at the parent directory level relative to build-scripts
# When using out-of-tree source, must specify binary directory explicitly
add_subdirectory(${CMAKE_SOURCE_DIR}/../engine ${CMAKE_BINARY_DIR}/engine)

# Tests
if(BUILD_TESTING)
    find_package(GTest REQUIRED)
    enable_testing()
    add_subdirectory(tests)
endif()
