cmake_minimum_required(VERSION 3.10)

# Binary name
project(engine)

# Variables
set(SRC_DIR src)
set(INCLUDE_DIR include)

set(COMPONENTS_DIR components)
set(ENTITY_DIR entity)
set(GLOBAL_DIR global)
set(REGISTRY_DIR registry)
set(SYSTEMS_DIR systems)
set(NETWORK_DIR network)
set(UTILS_DIR utils)

include(FetchContent)

# Check if dependencies are already available in /opt (from Dockerfile)
# If not found, download them via FetchContent
if(EXISTS /opt/nlohmann-json)
    message(STATUS "Using pre-installed nlohmann/json from /opt/nlohmann-json")
    FetchContent_Declare(
        nlohmann_json
        SOURCE_DIR /opt/nlohmann-json
    )
else()
    message(STATUS "Downloading nlohmann/json via FetchContent")
    FetchContent_Declare(
        nlohmann_json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG        v3.12.0
    )
endif()
FetchContent_MakeAvailable(nlohmann_json)

if(EXISTS /opt/sol2)
    message(STATUS "Using pre-installed sol2 from /opt/sol2")
    FetchContent_Declare(
        sol2
        SOURCE_DIR /opt/sol2
    )
else()
    message(STATUS "Downloading sol2 via FetchContent")
    FetchContent_Declare(
        sol2
        GIT_REPOSITORY https://github.com/ThePhD/sol2.git
        GIT_TAG        v3.3.1
    )
endif()
FetchContent_MakeAvailable(sol2)
# Workaround for sol2 compatibility with newer GCC
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 13)
    target_compile_options(sol2 INTERFACE)
endif()
find_package(Lua REQUIRED)
find_package(Boost REQUIRED COMPONENTS system)

# Source files compilation
add_executable(
    engine
    Main.cpp
    #main_particul_test.cpp

    # Global
    ${ENTITY_DIR}/${SRC_DIR}/Entity.cpp
    ${GLOBAL_DIR}/${SRC_DIR}/Exceptions.cpp
    ${GLOBAL_DIR}/${SRC_DIR}/GameEngine.cpp
    ${GLOBAL_DIR}/${SRC_DIR}/LobbyRenderer.cpp
    ${GLOBAL_DIR}/${SRC_DIR}/ConfigLoader.cpp
    ${GLOBAL_DIR}/${SRC_DIR}/ComponentFactory.cpp

    # Registry
    ${REGISTRY_DIR}/${SRC_DIR}/EntityManagement.cpp
    ${REGISTRY_DIR}/${SRC_DIR}/Utils.cpp

    # Components
    ${COMPONENTS_DIR}/${SRC_DIR}/graph_drawable.cpp
    ${COMPONENTS_DIR}/${SRC_DIR}/graph_sprite.cpp
    ${COMPONENTS_DIR}/${SRC_DIR}/graph_animation.cpp
    ${COMPONENTS_DIR}/${SRC_DIR}/graph_effects.cpp
    ${COMPONENTS_DIR}/${SRC_DIR}/graph_ui.cpp
    ${COMPONENTS_DIR}/${SRC_DIR}/ui_menu.cpp
    ${COMPONENTS_DIR}/${SRC_DIR}/logic_controllable.cpp
    ${COMPONENTS_DIR}/${SRC_DIR}/controls_manager.cpp

    # Network
    ${NETWORK_DIR}/${SRC_DIR}/Client.cpp
    ${NETWORK_DIR}/${SRC_DIR}/Server.cpp
    ${NETWORK_DIR}/${SRC_DIR}/Network.cpp
    ${NETWORK_DIR}/${SRC_DIR}/Serialization.cpp
    ${NETWORK_DIR}/${SRC_DIR}/Handle_commands_client.cpp
    ${NETWORK_DIR}/${SRC_DIR}/Handle_commands_server.cpp

    # Systems
    ${SYSTEMS_DIR}/${SRC_DIR}/utl_scripts_sys.cpp

    ${SYSTEMS_DIR}/${SRC_DIR}/sim_collisions.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/sim_physics.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/sim_life.cpp

    ${SYSTEMS_DIR}/${SRC_DIR}/logic_control.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/logic_elapsed_time_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/logic_life_time_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/logic_entity_spawner_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/logic_game_state_sys.cpp

    ${SYSTEMS_DIR}/${SRC_DIR}/graph_drawable_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_render_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_animation_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_transform_sync.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_camera_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_effects_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_particle_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_ui_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/graph_layered_render.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/ui_menu_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/ui_input_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/ui_pause_menu_sys.cpp

    ${SYSTEMS_DIR}/${SRC_DIR}/net_client_running_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/net_delete_old_client_inputs_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/net_send_client_inputs_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/net_server_running_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/net_set_server_last_received_input_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/net_world_snapshot_sending_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/clear_input_queues_sys.cpp

    # Network Systems (commented out - requires ASIO library)
    # ${SYSTEMS_DIR}/${SRC_DIR}/net_connection_management.cpp
    # ${SYSTEMS_DIR}/${SRC_DIR}/net_transport.cpp
    # ${SYSTEMS_DIR}/${SRC_DIR}/net_serialization.cpp
)

# Target include files (-I)
target_include_directories(
    engine PUBLIC
    ${UTILS_DIR}/${INCLUDE_DIR}
    ${COMPONENTS_DIR}/${INCLUDE_DIR}
    ${ENTITY_DIR}/${INCLUDE_DIR}
    ${GLOBAL_DIR}/${INCLUDE_DIR}
    ${REGISTRY_DIR}/${INCLUDE_DIR}
    ${SYSTEMS_DIR}/${INCLUDE_DIR}
    ${NETWORK_DIR}/${INCLUDE_DIR}
    ${LUA_INCLUDE_DIR}
)

# Libraries used
target_link_libraries(
    engine
    sol2
    asio::asio
    nlohmann_json
    raylib
    ${LUA_LIBRARIES}
    Boost::system
)

# Link GLFW explicitly (required by raylib)
# GLFW is installed by vcpkg as glfw3, find it in vcpkg_installed directory
find_library(GLFW3_LIBRARY
    NAMES glfw3 glfw
    PATHS 
        ${CMAKE_BINARY_DIR}/vcpkg_installed/x64-linux/lib
        ${CMAKE_SOURCE_DIR}/../build/vcpkg_installed/x64-linux/lib
    NO_DEFAULT_PATH
)
if(GLFW3_LIBRARY)
    target_link_libraries(engine ${GLFW3_LIBRARY})
else()
    # Try without NO_DEFAULT_PATH as fallback
    find_library(GLFW3_LIBRARY NAMES glfw3 glfw)
    if(GLFW3_LIBRARY)
        target_link_libraries(engine ${GLFW3_LIBRARY})
    else()
        message(WARNING "GLFW library not found, raylib may not work correctly")
    endif()
endif()

# Windows-specific libraries for raylib
if(WIN32)
    target_link_libraries(engine winmm)
endif()

# Compiler version
target_compile_features(
    engine PUBLIC
    cxx_std_23
)

# Compiling flags
target_compile_options(
    engine PUBLIC
    -Wall
    -Wextra
    -Werror
    -g3
)

# UI Test executable
add_executable(
    ui_test
    main_ui_test.cpp

    # Global
    ${ENTITY_DIR}/${SRC_DIR}/Entity.cpp
    ${GLOBAL_DIR}/${SRC_DIR}/Exceptions.cpp

    # Components
    ${COMPONENTS_DIR}/${SRC_DIR}/ui_menu.cpp

    # Systems
    ${SYSTEMS_DIR}/${SRC_DIR}/ui_menu_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/ui_input_sys.cpp
)

target_include_directories(
    ui_test PUBLIC
    ${COMPONENTS_DIR}/${INCLUDE_DIR}
    ${ENTITY_DIR}/${INCLUDE_DIR}
    ${GLOBAL_DIR}/${INCLUDE_DIR}
    ${REGISTRY_DIR}/${INCLUDE_DIR}
    ${SPARSE_ARRAY_DIR}/${INCLUDE_DIR}
    ${SYSTEMS_DIR}/${INCLUDE_DIR}
    ${NETWORK_DIR}/${INCLUDE_DIR}
)

find_package(raylib CONFIG REQUIRED)

target_link_libraries(ui_test raylib)
if(WIN32)
    target_link_libraries(ui_test winmm)
endif()
target_compile_features(ui_test PUBLIC cxx_std_17)
target_compile_options(ui_test PUBLIC -Wall -Wextra -Werror -g3)

# Audio Test executable
add_executable(
    audio_test
    main_audio_test.cpp

    # Global
    ${ENTITY_DIR}/${SRC_DIR}/Entity.cpp
    ${GLOBAL_DIR}/${SRC_DIR}/Exceptions.cpp

    # Components
    ${COMPONENTS_DIR}/${SRC_DIR}/ui_menu.cpp

    # Systems
    ${SYSTEMS_DIR}/${SRC_DIR}/aud_audio_sys.cpp
    ${SYSTEMS_DIR}/${SRC_DIR}/ui_menu_sys.cpp
)

target_include_directories(
    audio_test PUBLIC
    ${COMPONENTS_DIR}/${INCLUDE_DIR}
    ${ENTITY_DIR}/${INCLUDE_DIR}
    ${GLOBAL_DIR}/${INCLUDE_DIR}
    ${REGISTRY_DIR}/${INCLUDE_DIR}
    ${SPARSE_ARRAY_DIR}/${INCLUDE_DIR}
    ${SYSTEMS_DIR}/${INCLUDE_DIR}
)

target_link_libraries(audio_test raylib)
if(WIN32)
    target_link_libraries(audio_test winmm)
endif()
target_compile_features(audio_test PUBLIC cxx_std_17)
target_compile_options(audio_test PUBLIC -Wall -Wextra -Werror -g3)

# Tests
option(BUILD_ENGINE_TESTS "Build engine tests" OFF)

if(BUILD_ENGINE_TESTS AND BUILD_TESTING)
    enable_testing()
    add_subdirectory(test)
endif()
