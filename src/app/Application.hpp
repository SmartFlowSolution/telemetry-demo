#pragma once

#include "../config/Config.hpp"

class Application {
public:
    explicit Application(Config config);
    int run();

private:
    Config config_;
};
