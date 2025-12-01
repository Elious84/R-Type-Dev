# Project Dependencies

This document describes the vcpkg dependencies used in the R-Type project.

## Dependencies

### asio
**Purpose**: Async I/O for networking  
**Usage**: Handles client-server communication with asynchronous network operations

### raylib
**Purpose**: Graphics, audio, and input library  
**Usage**: Provides rendering, audio playback, and input handling for the game client

### lua
**Purpose**: Scripting language  
**Usage**: Enables flexible game logic scripting and configuration

### stb
**Purpose**: Image loading utilities  
**Usage**: Loads textures and images for game assets

### msgpack
**Purpose**: Binary serialization  
**Usage**: Efficient serialization/deserialization of network messages between client and server

### spdlog
**Purpose**: Fast logging library  
**Usage**: Provides structured logging for debugging and monitoring

### fmt
**Purpose**: String formatting  
**Usage**: Modern C++ string formatting (required by spdlog)

### gtest
**Purpose**: Unit testing framework  
**Usage**: Enables automated testing of game components
