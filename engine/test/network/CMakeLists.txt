cmake_minimum_required(VERSION 3.5)

set(CMAKE_CXX_STANDARD 17)

# Find Asio
find_package(asio REQUIRED)

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/components/include
    ${CMAKE_SOURCE_DIR}/entity/include
    ${CMAKE_SOURCE_DIR}/global/include
    ${CMAKE_SOURCE_DIR}/registry/include
    ${CMAKE_SOURCE_DIR}/sparse_array/include
    ${CMAKE_SOURCE_DIR}/systems/include
)

# ==================== Network Component Tests ====================

add_executable(
    test_net_components
    test_net_components.cpp
)

target_link_libraries(
    test_net_components
    gtest
    gtest_main
    pthread
)

add_test(NAME NetworkComponentsTest COMMAND test_net_components)

# ==================== Network System Tests ====================

add_executable(
    test_net_systems
    test_net_systems.cpp
    ${CMAKE_SOURCE_DIR}/entity/src/Entity.cpp
    ${CMAKE_SOURCE_DIR}/global/src/Exceptions.cpp
    ${CMAKE_SOURCE_DIR}/systems/src/net_transport.cpp
)

target_link_libraries(
    test_net_systems
    gtest
    gtest_main
    pthread
    asio::asio
)

add_test(NAME NetworkSystemsTest COMMAND test_net_systems)

# ==================== Server Example ====================

add_executable(
    server_moving_blocks
    server_moving_blocks.cpp
    ${CMAKE_SOURCE_DIR}/entity/src/Entity.cpp
    ${CMAKE_SOURCE_DIR}/global/src/Exceptions.cpp
    ${CMAKE_SOURCE_DIR}/systems/src/net_transport.cpp
)

target_link_libraries(
    server_moving_blocks
    asio::asio
)

target_compile_options(
    server_moving_blocks PRIVATE
    -Wall
    -Wextra
    -Werror
)

# ==================== Client Example ====================

add_executable(
    client_moving_blocks
    client_moving_blocks.cpp
    ${CMAKE_SOURCE_DIR}/entity/src/Entity.cpp
    ${CMAKE_SOURCE_DIR}/global/src/Exceptions.cpp
    ${CMAKE_SOURCE_DIR}/systems/src/net_transport.cpp
)

target_link_libraries(
    client_moving_blocks
    asio::asio
)

target_compile_options(
    client_moving_blocks PRIVATE
    -Wall
    -Wextra
    -Werror
)

# ==================== Installation ====================

install(TARGETS server_moving_blocks client_moving_blocks
    RUNTIME DESTINATION bin
)
