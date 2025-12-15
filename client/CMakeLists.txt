# R-Type Client
add_executable(r-type_client
    main.cpp
)

target_link_libraries(r-type_client PRIVATE
    asio::asio
    raylib
    ${LUA_LIBRARIES}
    spdlog::spdlog
    fmt::fmt
    msgpack-cxx
)

target_include_directories(r-type_client PRIVATE ${LUA_INCLUDE_DIR} ${Stb_INCLUDE_DIR})

# Platform-specific settings
if(WIN32)
    target_link_libraries(r-type_client PRIVATE ws2_32 winmm)
    # Hide console window in release builds
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        set_target_properties(r-type_client PROPERTIES WIN32_EXECUTABLE TRUE)
    endif()
endif()

if(UNIX AND NOT APPLE)
    target_link_libraries(r-type_client PRIVATE pthread dl)
endif()