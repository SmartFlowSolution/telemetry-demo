#include "HealthStatus.hpp"

#include <sstream>

std::string HealthStatus::json() const
{
    std::string last_error;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        last_error = last_error_;
    }

    std::ostringstream output;
    output << "{\"status\":\"ok\""
           << ",\"collected_metrics\":" << collected_metrics_.load()
           << ",\"published_metrics\":" << published_metrics_.load()
           << ",\"dropped_batches\":" << dropped_batches_.load()
           << ",\"last_error\":\"" << last_error << "\""
           << "}";
    return output.str();
}
