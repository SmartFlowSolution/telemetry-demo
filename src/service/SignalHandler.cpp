#include "SignalHandler.hpp"

#include <atomic>
#include <csignal>

namespace {
std::atomic_bool stop_flag{false};
}

void SignalHandler::install()
{
    std::signal(SIGINT, [](int) { stop_flag = true; });
    std::signal(SIGTERM, [](int) { stop_flag = true; });
}

bool SignalHandler::stop_requested()
{
    return stop_flag.load();
}
