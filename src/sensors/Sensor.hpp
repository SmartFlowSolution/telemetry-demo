#pragma once

#include "../metrics/Metric.hpp"

class Sensor {
public:
    virtual ~Sensor() = default;
    virtual Metric read() = 0;
};
