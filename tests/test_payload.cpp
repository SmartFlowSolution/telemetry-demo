#include "metrics/Metric.hpp"
#include "transport/Payload.hpp"

#include <cassert>
#include <string>
#include <vector>

int main()
{
    const std::vector<Metric> metrics = {
        {"temperature", 21.5, "C", "simulated", "2026-01-01T00:00:00Z"},
    };

    const auto payload = build_json_payload("device-1", metrics);
    assert(payload.find("\"device_id\":\"device-1\"") != std::string::npos);
    assert(payload.find("\"name\":\"temperature\"") != std::string::npos);
    assert(payload.find("\"value\":21.5") != std::string::npos);
}
