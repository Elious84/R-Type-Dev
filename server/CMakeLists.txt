add_executable(r-type_server
    main.cpp
)

target_include_directories(r-type_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(r-type_server PRIVATE
    asio::asio
    nlohmann_json::nlohmann_json
)
