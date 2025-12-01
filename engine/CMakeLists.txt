cmake_minimum_required(VERSION 3.5)

# Binary name
project(engine)

# Find packages
find_package(asio REQUIRED)

# Variables
set(SRC_DIR src)
set(INCLUDE_DIR include)

set(COMPONENTS_DIR components)
set(ENTITY_DIR entity)
set(GLOBAL_DIR global)
set(REGISTRY_DIR registry)
set(SPARSE_ARRAY_DIR sparse_array)
set(SYSTEMS_DIR systems)

# Source files compilation
add_executable(
    engine
    Main.cpp

    # Global
    ${ENTITY_DIR}/${SRC_DIR}/Entity.cpp
    ${GLOBAL_DIR}/${SRC_DIR}/Exceptions.cpp

    # Components
    ${COMPONENTS_DIR}/${SRC_DIR}/graph_drawable.cpp
    ${COMPONENTS_DIR}/${SRC_DIR}/graph_sprite.cpp
    ${COMPONENTS_DIR}/${SRC_DIR}/graph_animation.cpp
    ${COMPONENTS_DIR}/${SRC_DIR}/graph_effects.cpp
    ${COMPONENTS_DIR}/${SRC_DIR}/graph_ui.cpp

    # Systems
    ${SYSTEMS_DIR}/${SRC_DIR}/utl_inputs.cpp

    ${SYSTEMS_DIR}/${SRC_DIR}/phx_colisions.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/phx_physics.cpp

    ${SYSTEMS_DIR}/${SRC_DIR}/graph_display.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_render_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_animation_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_camera_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_effects_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_particle_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_ui_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_layered_render.cpp

    # Network Systems
    ${SYSTEMS_DIR}/${SRC_DIR}/net_connection_management.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/net_transport.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/net_serialization.cpp
)

# Target include files (-I)
target_include_directories(
    engine PUBLIC
    components/${INCLUDE_DIR}
    entity/${INCLUDE_DIR}
    global/${INCLUDE_DIR}
    registry/${INCLUDE_DIR}
    sparse_array/${INCLUDE_DIR}
    systems/${INCLUDE_DIR}
)

# Libraries used
target_link_libraries(
    engine
    raylib
    sfml-graphics
    sfml-window
    sfml-system
    asio::asio
)

# Compiler version
target_compile_features(
    engine PUBLIC
    cxx_std_17
)

# Compiling flags
target_compile_options(
    engine PUBLIC
    -Wall
    -Wextra
    -Werror
    -g3
)

# Tests
option(BUILD_ENGINE_TESTS "Build engine tests" ON)

if(BUILD_ENGINE_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()
