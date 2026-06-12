#pragma once

#include "Publisher.hpp"

#include <string>

class FilePublisher final : public Publisher {
public:
    explicit FilePublisher(std::string path);
    void publish(const std::string &device_id, const std::vector<Metric> &metrics) override;

private:
    std::string path_;
};
