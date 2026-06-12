#include "HealthServer.hpp"

#include "SocketHandle.hpp"

#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

HealthServer::HealthServer(std::uint16_t port, const HealthStatus &status)
    : port_(port), status_(status)
{
}

HealthServer::~HealthServer()
{
    stop();
}

void HealthServer::start()
{
    SocketHandle socket(::socket(AF_INET, SOCK_STREAM, 0));
    if (!socket) {
        throw std::runtime_error("failed to create health socket");
    }

    int reuse = 1;
    ::setsockopt(socket.get(), SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = htons(port_);

    if (::bind(socket.get(), reinterpret_cast<sockaddr *>(&address), sizeof(address)) < 0) {
        throw std::runtime_error("failed to bind health socket");
    }

    if (::listen(socket.get(), 8) < 0) {
        throw std::runtime_error("failed to listen on health socket");
    }

    server_fd_ = socket.release();
    running_ = true;
    accept_thread_ = std::thread(&HealthServer::accept_loop, this);
    std::cout << "health endpoint listening on 127.0.0.1:" << port_ << "\n";
}

void HealthServer::stop()
{
    if (!running_.exchange(false)) {
        return;
    }

    if (server_fd_ >= 0) {
        ::shutdown(server_fd_, SHUT_RDWR);
        ::close(server_fd_);
        server_fd_ = -1;
    }

    if (accept_thread_.joinable()) {
        accept_thread_.join();
    }
}

void HealthServer::accept_loop()
{
    while (running_) {
        sockaddr_in client_address{};
        socklen_t client_length = sizeof(client_address);
        const int client_fd = ::accept(server_fd_, reinterpret_cast<sockaddr *>(&client_address), &client_length);
        if (client_fd < 0) {
            if (running_) {
                std::cerr << "health accept failed\n";
            }
            continue;
        }

        std::thread(&HealthServer::handle_client, this, client_fd).detach();
    }
}

void HealthServer::handle_client(int client_fd) const
{
    SocketHandle client(client_fd);

    char buffer[1024] = {};
    const ssize_t bytes = ::recv(client.get(), buffer, sizeof(buffer) - 1, 0);
    if (bytes <= 0) {
        return;
    }

    const std::string request(buffer, static_cast<std::size_t>(bytes));
    const auto response = build_response(request);
    ::send(client.get(), response.c_str(), response.size(), 0);
}

std::string HealthServer::build_response(const std::string &request) const
{
    std::string body;
    std::string status = "200 OK";

    if (request.find("GET /health") == 0) {
        body = status_.json();
    } else {
        status = "404 Not Found";
        body = R"({"error":"not found"})";
    }

    return "HTTP/1.1 " + status + "\r\n"
           "Content-Type: application/json\r\n"
           "Content-Length: " + std::to_string(body.size()) + "\r\n"
           "Connection: close\r\n"
           "\r\n" + body;
}
