#include "config/ConfigLoader.hpp"

#include <cassert>
#include <fstream>

int main()
{
    const char *path = "/tmp/telemetry-demo-test-config.json";
    std::ofstream config(path);
    config << R"({
      "device_id": "unit-test-device",
      "database_path": "/tmp/unit-test.db",
      "interval_seconds": 3,
      "iterations": 2,
      "publisher_type": "file",
      "publisher_path": "/tmp/unit-test.jsonl",
      "sensors": [
        {"name": "sample", "type": "simulated", "offset": 4.0}
      ]
    })";
    config.close();

    const auto parsed = load_config(path);
    assert(parsed.device_id == "unit-test-device");
    assert(parsed.database_path == "/tmp/unit-test.db");
    assert(parsed.interval_seconds == 3);
    assert(parsed.iterations == 2);
    assert(parsed.publisher.type == "file");
    assert(parsed.publisher.path == "/tmp/unit-test.jsonl");
    assert(parsed.sensors.size() == 1);
    assert(parsed.sensors[0].name == "sample");
    assert(parsed.sensors[0].type == "simulated");
    assert(parsed.sensors[0].offset == 4.0);
}
