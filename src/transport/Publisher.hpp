#pragma once

#include "../metrics/Metric.hpp"

#include <string>
#include <vector>

class Publisher {
public:
    virtual ~Publisher() = default;
    virtual void publish(const std::string &device_id, const std::vector<Metric> &metrics) = 0;
};
