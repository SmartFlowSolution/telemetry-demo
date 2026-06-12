# Runtime Demo

This document shows how to run the telemetry agent locally and what to expect.

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Run once

```bash
./build/telemetry-demo --config config/config.example.json
```

The sample config runs one iteration by default. It reads configured sensors, writes samples to SQLite and publishes the payload through the configured publisher.

With `publisher_dry_run` enabled, HTTP publishing prints the payload instead of sending it to a real server.

The packaged default config stores runtime state under:

```text
/var/lib/telemetry-demo
```

## Health endpoint

When enabled in config:

```json
"health_enabled": true,
"health_port": 8080
```

query:

```bash
curl http://127.0.0.1:8080/health
```

Example fields:

```json
{
  "status": "ok",
  "collected_metrics": 2,
  "published_metrics": 2,
  "dropped_batches": 0,
  "last_error": ""
}
```

If the runtime environment does not allow opening a local socket, the agent logs a warning and continues without the health endpoint.

## File-backed sensor simulator

Start a simulator that writes changing numeric values to a file:

```bash
python3 tools/file_sensor_simulator.py \
  --path /tmp/telemetry-demo-sensor.txt \
  --interval 1.0 \
  --samples 30
```

Then configure a sensor:

```json
{
  "name": "external_temperature",
  "type": "file",
  "path": "/tmp/telemetry-demo-sensor.txt",
  "scale": 1.0,
  "offset": 0.0
}
```

This mirrors a common embedded Linux pattern where userspace reads numeric values exposed through files such as sysfs or procfs.

## Tests

```bash
ctest --test-dir build --output-on-failure
```

Covered areas:

- config loading,
- payload generation,
- SQLite storage,
- interview easter egg smoke test,
- bounded queue behavior.
