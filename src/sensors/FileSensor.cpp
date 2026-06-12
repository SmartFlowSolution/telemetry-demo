#include "FileSensor.hpp"

#include "../service/Clock.hpp"

#include <fstream>
#include <stdexcept>
#include <utility>

FileSensor::FileSensor(std::string name, std::string path, double scale, double offset, std::string unit)
    : name_(std::move(name)), path_(std::move(path)), scale_(scale), offset_(offset), unit_(std::move(unit))
{
}

Metric FileSensor::read()
{
    std::ifstream input(path_);
    if (!input) {
        throw std::runtime_error("cannot read sensor file: " + path_);
    }

    double raw{};
    input >> raw;
    return Metric{name_, (raw * scale_) + offset_, unit_, "file", utc_now_iso8601()};
}
