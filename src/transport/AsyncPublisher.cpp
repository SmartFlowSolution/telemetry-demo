#include "AsyncPublisher.hpp"

#include <exception>
#include <iostream>
#include <utility>

AsyncPublisher::AsyncPublisher(std::unique_ptr<Publisher> publisher, std::size_t queue_limit, HealthStatus &health)
    : publisher_(std::move(publisher)), queue_(queue_limit), health_(health),
      worker_(&AsyncPublisher::worker_loop, this)
{
}

AsyncPublisher::~AsyncPublisher()
{
    stop();
}

bool AsyncPublisher::publish(std::string device_id, std::vector<Metric> metrics)
{
    const bool accepted = queue_.push(PublishJob{std::move(device_id), std::move(metrics)});
    if (!accepted) {
        health_.record_dropped(1);
    }
    return accepted;
}

void AsyncPublisher::stop()
{
    queue_.close();
    if (worker_.joinable()) {
        worker_.join();
    }
}

void AsyncPublisher::worker_loop()
{
    while (auto job = queue_.pop()) {
        try {
            publisher_->publish(job->device_id, job->metrics);
            health_.record_published(job->metrics.size());
        } catch (const std::exception &error) {
            health_.record_error(error.what());
            std::cerr << "publish failed: " << error.what() << "\n";
        }
    }
}
