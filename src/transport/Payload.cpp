#include "Payload.hpp"

#include <sstream>

std::string build_json_payload(const std::string &device_id, const std::vector<Metric> &metrics)
{
    std::ostringstream payload;
    payload << "{";
    payload << "\"device_id\":\"" << device_id << "\",";
    payload << "\"metrics\":[";

    for (std::size_t i = 0; i < metrics.size(); ++i) {
        const auto &metric = metrics[i];
        payload << "{";
        payload << "\"timestamp\":\"" << metric.timestamp << "\",";
        payload << "\"source\":\"" << metric.source << "\",";
        payload << "\"name\":\"" << metric.name << "\",";
        payload << "\"value\":" << metric.value << ",";
        payload << "\"unit\":\"" << metric.unit << "\"";
        payload << "}";
        if (i + 1 != metrics.size()) {
            payload << ",";
        }
    }

    payload << "]}";
    return payload.str();
}
