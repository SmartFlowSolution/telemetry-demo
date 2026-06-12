#pragma once

#include "Sensor.hpp"

#include <string>

class SimulatedSensor final : public Sensor {
public:
    SimulatedSensor(std::string name, double base_value, std::string unit);
    Metric read() override;

private:
    std::string name_;
    double base_value_{};
    std::string unit_;
    int sample_index_{0};
};
