#pragma once

#include "../config/Config.hpp"
#include "Publisher.hpp"

#include <memory>

std::unique_ptr<Publisher> create_publisher(const PublisherConfig &config);
