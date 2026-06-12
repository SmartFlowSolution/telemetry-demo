#pragma once

#include "Publisher.hpp"

#include <string>

class HttpPublisher final : public Publisher {
public:
    HttpPublisher(std::string url, bool dry_run);
    void publish(const std::string &device_id, const std::vector<Metric> &metrics) override;

private:
    std::string url_;
    bool dry_run_{true};
};
