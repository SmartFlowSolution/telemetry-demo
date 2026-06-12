#pragma once

#include <atomic>
#include <mutex>
#include <string>

class HealthStatus {
public:
    void record_collected(std::size_t count)
    {
        collected_metrics_.fetch_add(count);
    }

    void record_published(std::size_t count)
    {
        published_metrics_.fetch_add(count);
    }

    void record_dropped(std::size_t count)
    {
        dropped_batches_.fetch_add(count);
    }

    void record_error(const std::string &error)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        last_error_ = error;
    }

    std::string json() const;

private:
    std::atomic<std::size_t> collected_metrics_{0};
    std::atomic<std::size_t> published_metrics_{0};
    std::atomic<std::size_t> dropped_batches_{0};
    mutable std::mutex mutex_;
    std::string last_error_;
};
