#include "Application.hpp"

#include "../sensors/SensorFactory.hpp"
#include "../service/HealthServer.hpp"
#include "../service/HealthStatus.hpp"
#include "../service/SignalHandler.hpp"
#include "../storage/SQLiteStore.hpp"
#include "../transport/AsyncPublisher.hpp"
#include "../transport/PublisherFactory.hpp"

#include <chrono>
#include <iostream>
#include <memory>
#include <optional>
#include <thread>
#include <vector>

Application::Application(Config config) : config_(std::move(config)) {}

int Application::run()
{
    SignalHandler::install();

    std::vector<std::unique_ptr<Sensor>> sensors;
    for (const auto &sensor_config : config_.sensors) {
        sensors.push_back(create_sensor(sensor_config));
    }

    SQLiteStore store(config_.database_path);
    store.open();
    store.migrate();

    HealthStatus health;
    std::optional<HealthServer> health_server;
    if (config_.health_enabled) {
        health_server.emplace(static_cast<std::uint16_t>(config_.health_port), health);
        try {
            health_server->start();
        } catch (const std::exception &error) {
            health.record_error(error.what());
            std::cerr << "health endpoint disabled: " << error.what() << "\n";
            health_server.reset();
        }
    }

    AsyncPublisher publisher(
        create_publisher(config_.publisher),
        static_cast<std::size_t>(config_.publish_queue_limit),
        health);

    int completed = 0;
    while (!SignalHandler::stop_requested()) {
        std::vector<Metric> batch;
        for (auto &sensor : sensors) {
            try {
                batch.push_back(sensor->read());
            } catch (const std::exception &error) {
                std::cerr << "sensor read skipped: " << error.what() << "\n";
            }
        }

        if (!batch.empty()) {
            store.insert(config_.device_id, batch);
            health.record_collected(batch.size());
            publisher.publish(config_.device_id, batch);
            std::cout << "stored " << batch.size() << " metrics for " << config_.device_id << "\n";
        }

        ++completed;
        if (config_.iterations > 0 && completed >= config_.iterations) {
            break;
        }

        std::this_thread::sleep_for(std::chrono::seconds(config_.interval_seconds));
    }

    publisher.stop();
    if (health_server) {
        health_server->stop();
    }

    return 0;
}
