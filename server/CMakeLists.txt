# R-Type Server
add_executable(r-type_server
    main.cpp
)

target_link_libraries(r-type_server PRIVATE
    asio::asio
    spdlog::spdlog
    fmt::fmt
    msgpack-cxx
)

# Platform-specific settings
if(WIN32)
    target_link_libraries(r-type_server PRIVATE ws2_32)
endif()
