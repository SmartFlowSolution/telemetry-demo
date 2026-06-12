#include "HttpPublisher.hpp"

#include "Payload.hpp"

#include <iostream>
#include <utility>

HttpPublisher::HttpPublisher(std::string url, bool dry_run)
    : url_(std::move(url)), dry_run_(dry_run)
{
}

void HttpPublisher::publish(const std::string &device_id, const std::vector<Metric> &metrics)
{
    if (dry_run_) {
        std::cout << "dry-run HTTP publish to " << url_ << "\n";
        std::cout << build_json_payload(device_id, metrics) << "\n";
        return;
    }

    std::cout << "HTTP transport intentionally omitted in public demo: " << url_ << "\n";
}
