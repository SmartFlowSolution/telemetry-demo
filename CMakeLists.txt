cmake_minimum_required(VERSION 3.16)

project(telemetry-demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SQLITE3 REQUIRED sqlite3)

add_library(telemetry_demo_core
    src/app/Application.cpp
    src/config/Config.cpp
    src/easteregg/InterviewEasterEgg.cpp
    src/sensors/FileSensor.cpp
    src/sensors/SensorFactory.cpp
    src/sensors/SimulatedSensor.cpp
    src/service/HealthServer.cpp
    src/service/HealthStatus.cpp
    src/service/SignalHandler.cpp
    src/storage/SQLiteStore.cpp
    src/transport/AsyncPublisher.cpp
    src/transport/FilePublisher.cpp
    src/transport/HttpPublisher.cpp
    src/transport/Payload.cpp
    src/transport/PublisherFactory.cpp
)

target_include_directories(telemetry_demo_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${SQLITE3_INCLUDE_DIRS}
)

target_link_libraries(telemetry_demo_core PUBLIC ${SQLITE3_LIBRARIES} pthread)

add_executable(telemetry-demo src/main.cpp)
target_link_libraries(telemetry-demo PRIVATE telemetry_demo_core)

enable_testing()

add_executable(test_config tests/test_config.cpp)
target_link_libraries(test_config PRIVATE telemetry_demo_core)
add_test(NAME config COMMAND test_config)

add_executable(test_payload tests/test_payload.cpp)
target_link_libraries(test_payload PRIVATE telemetry_demo_core)
add_test(NAME payload COMMAND test_payload)

add_executable(test_storage tests/test_storage.cpp)
target_link_libraries(test_storage PRIVATE telemetry_demo_core)
add_test(NAME storage COMMAND test_storage)

add_executable(test_easteregg tests/test_easteregg.cpp)
target_link_libraries(test_easteregg PRIVATE telemetry_demo_core)
add_test(NAME easteregg COMMAND test_easteregg)

add_executable(test_queue tests/test_queue.cpp)
target_link_libraries(test_queue PRIVATE telemetry_demo_core)
add_test(NAME queue COMMAND test_queue)

install(TARGETS telemetry-demo RUNTIME DESTINATION bin)
install(FILES config/config.example.json DESTINATION etc/telemetry-demo RENAME config.json)
install(FILES packaging/telemetry-demo.service DESTINATION lib/systemd/system)
install(FILES packaging/tmpfiles.d/telemetry-demo.conf DESTINATION lib/tmpfiles.d)
install(FILES packaging/sysusers.d/telemetry-demo.conf DESTINATION lib/sysusers.d)
