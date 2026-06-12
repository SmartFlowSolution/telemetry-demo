# Architecture

`telemetry-demo` is a public, neutral telemetry agent skeleton. It intentionally replaces private product behavior with generic data sources while preserving a realistic embedded Linux application shape.

Runtime flow:

```text
config
  -> sensor factory
  -> metric batch
  -> SQLite store
  -> bounded publish queue
  -> publisher worker
  -> systemd/Yocto packaging
```

The application is split into small modules:

- `config`: reads runtime settings.
- `sensors`: exposes simulated and file-backed sensors.
- `storage`: owns SQLite schema and inserts.
- `transport`: builds payloads and publishes to file or dry-run HTTP.
- `app`: wires the service lifecycle.
- `service`: handles stop signals, health status, the local health endpoint and shared runtime helpers.

The publish path is intentionally asynchronous. Sensor sampling and SQLite persistence remain in the main service loop, while publication goes through a bounded queue handled by a worker thread. If the queue is full, the batch is dropped and reflected in `/health`.

The real product-specific hardware maps, API protocol and deployment logic are deliberately not represented here.
