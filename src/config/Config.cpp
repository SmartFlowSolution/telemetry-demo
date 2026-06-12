#include "Config.hpp"

#include <fstream>
#include <regex>
#include <stdexcept>

namespace {

std::string read_file(const std::string &path)
{
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("cannot open config: " + path);
    }

    return std::string((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
}

std::string string_value(const std::string &text, const std::string &key, const std::string &fallback)
{
    const std::regex pattern("\"" + key + "\"\\s*:\\s*\"([^\"]*)\"");
    std::smatch match;
    return std::regex_search(text, match, pattern) ? match[1].str() : fallback;
}

int int_value(const std::string &text, const std::string &key, int fallback)
{
    const std::regex pattern("\"" + key + "\"\\s*:\\s*([0-9]+)");
    std::smatch match;
    return std::regex_search(text, match, pattern) ? std::stoi(match[1].str()) : fallback;
}

bool bool_value(const std::string &text, const std::string &key, bool fallback)
{
    const std::regex pattern("\"" + key + "\"\\s*:\\s*(true|false)");
    std::smatch match;
    return std::regex_search(text, match, pattern) ? match[1].str() == "true" : fallback;
}

double double_value(const std::string &text, const std::string &key, double fallback)
{
    const std::regex pattern("\"" + key + "\"\\s*:\\s*(-?[0-9]+(?:\\.[0-9]+)?)");
    std::smatch match;
    return std::regex_search(text, match, pattern) ? std::stod(match[1].str()) : fallback;
}

std::vector<std::string> sensor_objects(const std::string &text)
{
    std::vector<std::string> objects;
    const auto sensors_pos = text.find("\"sensors\"");
    if (sensors_pos == std::string::npos) {
        return objects;
    }

    const auto array_start = text.find('[', sensors_pos);
    const auto array_end = text.find(']', array_start);
    if (array_start == std::string::npos || array_end == std::string::npos) {
        return objects;
    }

    const std::string array = text.substr(array_start, array_end - array_start + 1);
    const std::regex object_pattern("\\{[^\\}]*\\}");
    for (auto it = std::sregex_iterator(array.begin(), array.end(), object_pattern);
         it != std::sregex_iterator(); ++it) {
        objects.push_back(it->str());
    }
    return objects;
}

} // namespace

Config load_config(const std::string &path)
{
    const auto text = read_file(path);
    Config config;
    config.device_id = string_value(text, "device_id", config.device_id);
    config.database_path = string_value(text, "database_path", config.database_path);
    config.interval_seconds = int_value(text, "interval_seconds", config.interval_seconds);
    config.iterations = int_value(text, "iterations", config.iterations);
    config.publish_queue_limit = int_value(text, "publish_queue_limit", config.publish_queue_limit);
    config.health_enabled = bool_value(text, "health_enabled", config.health_enabled);
    config.health_port = int_value(text, "health_port", config.health_port);

    config.publisher.type = string_value(text, "publisher_type", config.publisher.type);
    config.publisher.path = string_value(text, "publisher_path", config.publisher.path);
    config.publisher.url = string_value(text, "publisher_url", config.publisher.url);
    config.publisher.dry_run = bool_value(text, "publisher_dry_run", config.publisher.dry_run);

    for (const auto &object : sensor_objects(text)) {
        SensorConfig sensor;
        sensor.name = string_value(object, "name", "sample");
        sensor.type = string_value(object, "type", "simulated");
        sensor.path = string_value(object, "path", "");
        sensor.scale = double_value(object, "scale", 1.0);
        sensor.offset = double_value(object, "offset", 0.0);
        config.sensors.push_back(sensor);
    }

    if (config.sensors.empty()) {
        config.sensors.push_back({"temperature", "simulated", "", 1.0, 0.0});
        config.sensors.push_back({"cpu_temp", "file", "/sys/class/thermal/thermal_zone0/temp", 0.001, 0.0});
    }

    return config;
}
