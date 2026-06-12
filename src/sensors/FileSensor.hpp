#pragma once

#include "Sensor.hpp"

#include <string>

class FileSensor final : public Sensor {
public:
    FileSensor(std::string name, std::string path, double scale, double offset, std::string unit);
    Metric read() override;

private:
    std::string name_;
    std::string path_;
    double scale_{1.0};
    double offset_{0.0};
    std::string unit_;
};
