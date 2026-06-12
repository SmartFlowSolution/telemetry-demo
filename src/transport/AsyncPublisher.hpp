#pragma once

#include "../service/HealthStatus.hpp"
#include "../service/ThreadSafeQueue.hpp"
#include "Publisher.hpp"

#include <memory>
#include <string>
#include <thread>
#include <vector>

class AsyncPublisher {
public:
    AsyncPublisher(std::unique_ptr<Publisher> publisher, std::size_t queue_limit, HealthStatus &health);
    ~AsyncPublisher();

    AsyncPublisher(const AsyncPublisher &) = delete;
    AsyncPublisher &operator=(const AsyncPublisher &) = delete;

    bool publish(std::string device_id, std::vector<Metric> metrics);
    void stop();

private:
    struct PublishJob {
        std::string device_id;
        std::vector<Metric> metrics;
    };

    void worker_loop();

    std::unique_ptr<Publisher> publisher_;
    ThreadSafeQueue<PublishJob> queue_;
    HealthStatus &health_;
    std::thread worker_;
};
