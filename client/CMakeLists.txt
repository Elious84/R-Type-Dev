add_executable(r-type_client
    main.cpp
)

target_include_directories(r-type_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(r-type_client PRIVATE
    asio::asio
    nlohmann_json::nlohmann_json
    SFML::graphics
    SFML::window
    SFML::system
    SFML::audio
)
