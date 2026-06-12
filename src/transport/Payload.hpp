#pragma once

#include "../metrics/Metric.hpp"

#include <string>
#include <vector>

std::string build_json_payload(const std::string &device_id, const std::vector<Metric> &metrics);
