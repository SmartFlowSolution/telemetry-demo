#include "PublisherFactory.hpp"

#include "FilePublisher.hpp"
#include "HttpPublisher.hpp"

std::unique_ptr<Publisher> create_publisher(const PublisherConfig &config)
{
    if (config.type == "http") {
        return std::make_unique<HttpPublisher>(config.url, config.dry_run);
    }

    return std::make_unique<FilePublisher>(config.path);
}
