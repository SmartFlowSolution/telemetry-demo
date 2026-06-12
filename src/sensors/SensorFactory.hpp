#pragma once

#include "../config/Config.hpp"
#include "Sensor.hpp"

#include <memory>

std::unique_ptr<Sensor> create_sensor(const SensorConfig &config);
