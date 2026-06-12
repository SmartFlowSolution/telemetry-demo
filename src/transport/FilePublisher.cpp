#include "FilePublisher.hpp"

#include "Payload.hpp"

#include <fstream>
#include <stdexcept>
#include <utility>

FilePublisher::FilePublisher(std::string path) : path_(std::move(path)) {}

void FilePublisher::publish(const std::string &device_id, const std::vector<Metric> &metrics)
{
    std::ofstream output(path_, std::ios::app);
    if (!output) {
        throw std::runtime_error("cannot open publisher output: " + path_);
    }

    output << build_json_payload(device_id, metrics) << "\n";
}
