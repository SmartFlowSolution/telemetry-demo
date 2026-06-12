#pragma once

#include "HealthStatus.hpp"

#include <atomic>
#include <cstdint>
#include <thread>

class HealthServer {
public:
    HealthServer(std::uint16_t port, const HealthStatus &status);
    ~HealthServer();

    HealthServer(const HealthServer &) = delete;
    HealthServer &operator=(const HealthServer &) = delete;

    void start();
    void stop();

private:
    void accept_loop();
    void handle_client(int client_fd) const;
    std::string build_response(const std::string &request) const;

    std::uint16_t port_;
    const HealthStatus &status_;
    std::atomic<bool> running_{false};
    int server_fd_{-1};
    std::thread accept_thread_;
};
