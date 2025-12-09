/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Main
*/

#include "Main.hpp"
#include <csignal>
#include <atomic>

std::atomic<bool> g_shouldStop(false);

void signalHandler(int signal) {
    if (signal == SIGINT) {
        std::cout << "\nReceived SIGINT, shutting down gracefully..." << std::endl;
        g_shouldStop = true;
    }
}

void display_usage() {
    std::cout << "Usage: ./engine "
            << "-c <config_file_path> "
            << "-t <'client'|'server'> "
            << "[-h <IP_address>] "
            << "[-p <port_number>]"
            << std::endl;
}

std::optional<args_t> parse_args(int ac, char **av) {
    args_t args = {rtype::engine::GameEngine::EngineMode::NONE, ".", "", 0};

    for (int i = 1; i < ac; i++) {
        std::string current = av[i];

        // -c flag getting.
        if (current == "-c") {
            if (i + 1 < ac) {
                args.configFilePath = av[i + 1];
                i++;
            } else {
                std::cerr << "-c flag requires a config directory path" << std::endl;
                return std::nullopt;
            }
            continue;
        }

        // -t flag getting.
        if (current == "-t") {
            if (i + 1 < ac) {
                std::string type = av[i + 1];

                if (type == "client") {
                    args.type = rtype::engine::GameEngine::EngineMode::CLIENT;
                } else if (type == "server") {
                    args.type = rtype::engine::GameEngine::EngineMode::SERVER;
                } else {
                    args.type = rtype::engine::GameEngine::EngineMode::NONE;
                }
                i++;
            } else {
                std::cerr << "-t flag requires an engine type ('client' or 'server')" << std::endl;
                return std::nullopt;
            }
            continue;
        }

        // -h flag getting.
        if (current == "-h") {
            if (i + 1 < ac) {
                args.serverIP = av[i + 1];
                i++;
            } else {
                std::cerr << "-h flag requires an IP address" << std::endl;
                return std::nullopt;
            }
            continue;
        }

        // -p flag getting.
        if (current == "-p") {
            if (i + 1 < ac) {
                std::string port = av[i + 1];

                if (std::all_of(port.begin(), port.end(), [](char c) {
                    return std::isdigit(c);
                })) {
                    args.port = std::stoi(av[i + 1]);
                    i++;
                } else {
                    std::cerr << "-p flag requires a port number" << std::endl;
                    return std::nullopt;
                }
            } else {
                std::cerr << "-p flag requires a port number" << std::endl;
                return std::nullopt;
            }
            continue;
        }

        // Unknown flag.
        std::cerr << "unknown argument '" << current << "'" << std::endl;
        return std::nullopt;
    }

    return args;
}

bool check_args(const args_t &args) {
    switch (args.type) {
        case rtype::engine::GameEngine::EngineMode::CLIENT:
            if (args.serverIP.empty() || !args.port) {
                std::cerr << "a client engine must get a server IP" << std::endl;
                return false;
            }

            if (!args.port) {
                std::cerr << "a client engine must get a port" << std::endl;
                return false;
            }
            break;

        case rtype::engine::GameEngine::EngineMode::SERVER:
            if (!args.port) {
                std::cerr << "a server engine must get a port" << std::endl;
                return false;
            }
            break;

        default:
            return true;
    }

    return true;
}

int main(int ac, char **av) {
    if (ac == 2 && std::strcmp(av[1], "-h") == 0) {
        display_usage();
        return EXIT_SUCCESS;
    }

    std::optional<args_t> args = parse_args(ac, av);

    if (!args || !check_args(*args)) {
        display_usage();
        return EXIT_FAILURE;
    }

    // Install signal handler for graceful shutdown
    std::signal(SIGINT, signalHandler);

    rtype::engine::GameEngine engine(args->type, args->configFilePath, args->serverIP, args->port);

    engine.run();
    return EXIT_SUCCESS;
}
