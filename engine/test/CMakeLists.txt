# Test configuration for engine
cmake_minimum_required(VERSION 3.20)

# Find GTest
find_package(GTest REQUIRED)
include(GoogleTest)

# Component tests
add_executable(
    test_graphics_components
    graphic/test_transform.cpp
    graphic/test_sprite.cpp
    graphic/test_animation.cpp
    graphic/test_effects.cpp
    graphic/test_camera.cpp
    graphic/test_ui.cpp
    graphic/test_shape.cpp
    graphic/test_text.cpp
    graphic/test_resource_manager.cpp

    # Include component implementations
    ${CMAKE_CURRENT_SOURCE_DIR}/../components/src/graph_sprite.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../components/src/graph_animation.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../components/src/graph_effects.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../components/src/graph_ui.cpp
)

target_include_directories(test_graphics_components PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../components/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../entity/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../global/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../registry/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../sparse_array/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../systems/include
)

find_package(glfw3 CONFIG REQUIRED)

target_link_libraries(test_graphics_components
    GTest::gtest
    GTest::gtest_main
    raylib
    glfw
)

if(WIN32)
    target_link_libraries(test_graphics_components winmm)
endif()

target_compile_features(test_graphics_components PRIVATE cxx_std_20)

# Only discover tests if not cross-compiling
if(NOT CMAKE_CROSSCOMPILING)
    gtest_discover_tests(test_graphics_components)
endif()

# Network serialization tests
add_executable(
    test_network_serialization
    network/test_serialization.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../network/src/Serialization.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../global/src/Exceptions.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../components/src/graph_drawable.cpp
)

target_include_directories(test_network_serialization PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../network/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../components/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../entity/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../global/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../registry/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../sparse_array/include
)

find_package(Boost REQUIRED COMPONENTS system)

target_link_libraries(test_network_serialization
    GTest::gtest
    GTest::gtest_main
    Boost::system
    raylib
)

target_compile_features(test_network_serialization PRIVATE cxx_std_20)

if(NOT CMAKE_CROSSCOMPILING)
    gtest_discover_tests(test_network_serialization)
endif()

# System tests
# add_executable(test_graphics_systems
#     graphic/test_render_systems.cpp
#     graphic/test_animation_systems.cpp
#     graphic/test_camera_systems.cpp
#     graphic/test_effects_systems.cpp
#     graphic/test_particle_ui_systems.cpp

#     # Include required source files
#     ${CMAKE_CURRENT_SOURCE_DIR}/../entity/src/Entity.cpp
#     ${CMAKE_CURRENT_SOURCE_DIR}/../global/src/Exceptions.cpp
#     ${CMAKE_CURRENT_SOURCE_DIR}/../components/src/graph_sprite.cpp
#     ${CMAKE_CURRENT_SOURCE_DIR}/../components/src/graph_animation.cpp
#     ${CMAKE_CURRENT_SOURCE_DIR}/../components/src/graph_effects.cpp
#     ${CMAKE_CURRENT_SOURCE_DIR}/../components/src/graph_ui.cpp
#     ${CMAKE_CURRENT_SOURCE_DIR}/../systems/src/graph_render_sys.cpp
#     ${CMAKE_CURRENT_SOURCE_DIR}/../systems/src/graph_animation_sys.cpp
#     ${CMAKE_CURRENT_SOURCE_DIR}/../systems/src/graph_camera_sys.cpp
#     ${CMAKE_CURRENT_SOURCE_DIR}/../systems/src/graph_effects_sys.cpp
#     ${CMAKE_CURRENT_SOURCE_DIR}/../systems/src/graph_particle_sys.cpp
#     ${CMAKE_CURRENT_SOURCE_DIR}/../systems/src/graph_ui_sys.cpp
# )

# target_include_directories(test_graphics_systems PRIVATE
#     ${CMAKE_CURRENT_SOURCE_DIR}/../components/include
#     ${CMAKE_CURRENT_SOURCE_DIR}/../entity/include
#     ${CMAKE_CURRENT_SOURCE_DIR}/../global/include
#     ${CMAKE_CURRENT_SOURCE_DIR}/../registry/include
#     ${CMAKE_CURRENT_SOURCE_DIR}/../sparse_array/include
#     ${CMAKE_CURRENT_SOURCE_DIR}/../systems/include
# )

# target_link_libraries(test_graphics_systems
#     GTest::gtest
#     GTest::gtest_main
#     raylib
# )

# target_compile_features(test_graphics_systems PRIVATE cxx_std_20)

# gtest_discover_tests(test_graphics_systems)
