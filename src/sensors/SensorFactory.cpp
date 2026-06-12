#include "SensorFactory.hpp"

#include "FileSensor.hpp"
#include "SimulatedSensor.hpp"

#include <stdexcept>

std::unique_ptr<Sensor> create_sensor(const SensorConfig &config)
{
    if (config.type == "simulated") {
        return std::make_unique<SimulatedSensor>(config.name, 20.0 + config.offset, "unit");
    }

    if (config.type == "cpu_temp") {
        return std::make_unique<FileSensor>(config.name, config.path, config.scale, config.offset, "C");
    }

    if (config.type == "file") {
        return std::make_unique<FileSensor>(config.name, config.path, config.scale, config.offset, "unit");
    }

    throw std::runtime_error("unknown sensor type: " + config.type);
}
