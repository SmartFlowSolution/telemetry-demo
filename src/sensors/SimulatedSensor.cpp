#include "SimulatedSensor.hpp"

#include "../service/Clock.hpp"

#include <utility>

SimulatedSensor::SimulatedSensor(std::string name, double base_value, std::string unit)
    : name_(std::move(name)), base_value_(base_value), unit_(std::move(unit))
{
}

Metric SimulatedSensor::read()
{
    const double drift = static_cast<double>(sample_index_ % 5) * 0.1;
    ++sample_index_;
    return Metric{name_, base_value_ + drift, unit_, "simulated", utc_now_iso8601()};
}
