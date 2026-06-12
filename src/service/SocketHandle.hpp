#pragma once

#include <unistd.h>

class SocketHandle {
public:
    explicit SocketHandle(int fd = -1) : fd_(fd) {}

    ~SocketHandle() { reset(); }

    SocketHandle(const SocketHandle &) = delete;
    SocketHandle &operator=(const SocketHandle &) = delete;

    SocketHandle(SocketHandle &&other) noexcept : fd_(other.fd_) { other.fd_ = -1; }

    SocketHandle &operator=(SocketHandle &&other) noexcept
    {
        if (this != &other) {
            reset();
            fd_ = other.fd_;
            other.fd_ = -1;
        }

        return *this;
    }

    int get() const { return fd_; }

    int release()
    {
        const int fd = fd_;
        fd_ = -1;
        return fd;
    }

    void reset(int fd = -1)
    {
        if (fd_ >= 0) {
            ::close(fd_);
        }

        fd_ = fd;
    }

    explicit operator bool() const { return fd_ >= 0; }

private:
    int fd_;
};
