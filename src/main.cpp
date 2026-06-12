#include "app/Application.hpp"
#include "config/ConfigLoader.hpp"
#include "easteregg/InterviewEasterEgg.hpp"

#include <exception>
#include <iostream>
#include <string>

int main(int argc, char **argv)
{
    std::string config_path = "config/config.example.json";
    if (argc == 2 && std::string(argv[1]) == "--interview-easter-egg") {
        print_interview_easter_egg();
        return 0;
    }

    if (argc == 3 && std::string(argv[1]) == "--config") {
        config_path = argv[2];
    }

    try {
        Application app(load_config(config_path));
        return app.run();
    } catch (const std::exception &error) {
        std::cerr << "telemetry-demo error: " << error.what() << "\n";
        return 1;
    }
}
