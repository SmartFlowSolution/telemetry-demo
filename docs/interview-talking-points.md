# Interview Talking Points

## What this component is

`telemetry-demo` is a compact embedded Linux service designed to be packaged into a Yocto image. It reads telemetry from simulated or file-backed sensors, stores samples in SQLite and publishes batches asynchronously.

## What it demonstrates

- C++17 service structure with small modules.
- RAII for Linux resources such as sockets.
- A bounded thread-safe queue for producer/consumer flow.
- Worker-thread based asynchronous publishing.
- SQLite persistence and schema migration.
- A small `/health` endpoint for runtime observability.
- systemd hardening, sysusers and tmpfiles packaging.
- A Yocto recipe example for image integration.
- A file-sensor simulator for local demos.

## Why it is intentionally small

The goal is not to pretend this is a full telemetry product. The goal is to show the shape of a realistic embedded service without product-specific hardware maps, customer APIs, credentials or private deployment paths.

## What could be added next

- MQTT transport.
- TLS for HTTP publishing.
- Prometheus-style metrics.
- More structured JSON parsing.
- Fuzz tests for payload/config parsing.
- Cross-build verification in CI using a Yocto SDK.
