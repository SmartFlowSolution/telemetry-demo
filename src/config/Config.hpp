#pragma once

#include <string>
#include <vector>

struct SensorConfig {
    std::string name;
    std::string type;
    std::string path;
    double scale{1.0};
    double offset{0.0};
};

struct PublisherConfig {
    std::string type{"file"};
    std::string path{"/var/lib/telemetry-demo/metrics.jsonl"};
    std::string url{"https://api.example.invalid/v1/metrics"};
    bool dry_run{true};
};

struct Config {
    std::string device_id{"demo-device"};
    std::string database_path{"/var/lib/telemetry-demo/telemetry-demo.db"};
    int interval_seconds{5};
    int iterations{1};
    int publish_queue_limit{32};
    bool health_enabled{true};
    int health_port{8080};
    std::vector<SensorConfig> sensors;
    PublisherConfig publisher;
};
