#pragma once

#include <string>

struct Metric {
    std::string name;
    double value{};
    std::string unit;
    std::string source;
    std::string timestamp;
};
