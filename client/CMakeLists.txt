# R-Type Client
add_executable(r-type_client
    main.cpp
)

target_link_libraries(r-type_client PRIVATE
    asio::asio
    glfw
    glad::glad
    glm::glm
    Stb::Stb
    OpenAL::OpenAL
    spdlog::spdlog
    fmt::fmt
    imgui::imgui
)

# msgpack-cxx is header-only, just need include path from Conan
target_include_directories(r-type_client PRIVATE ${CONAN_INCLUDE_DIRS_MSGPACK-CXX})

# Platform-specific settings
if(WIN32)
    target_link_libraries(r-type_client PRIVATE ws2_32)
    # Hide console window in release builds
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        set_target_properties(r-type_client PROPERTIES WIN32_EXECUTABLE TRUE)
    endif()
endif()

if(UNIX AND NOT APPLE)
    target_link_libraries(r-type_client PRIVATE pthread dl)
endif()
