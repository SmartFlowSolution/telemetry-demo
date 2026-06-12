# telemetry-demo

Standalone public telemetry demo agent for the Yocto Raspberry Pi 4 RAUC demo.

This project is intentionally not the original product logger. Business-specific hardware maps, customer API protocol, production deployment scripts and private endpoints were removed. The code keeps a neutral but realistic shape of an embedded service: runtime config, sensor abstraction, SQLite persistence, publisher abstraction, systemd unit, Yocto recipe and tests.

## What It Shows

- C++17 service architecture
- CMake build with a reusable core library
- deterministic simulated sensors
- file-backed Linux sensor example
- SQLite schema migration and inserts
- file publisher and dry-run HTTP publisher
- bounded async publishing queue
- local `/health` endpoint
- SIGTERM/SIGINT-aware service lifecycle
- systemd hardening example
- Yocto recipe example
- small test suite using `ctest`

## Runtime Flow

```text
config/config.example.json
        |
        v
sensor factory -> metric batch -> SQLite store -> bounded queue -> publisher worker
                                                     |
                                                     v
                                             /health runtime status
```

## Build

Install dependencies:

```bash
sudo apt-get update
sudo apt-get install -y g++ cmake pkg-config libsqlite3-dev
```

Build:

```bash
cmake -S . -B build
cmake --build build
```

Run:

```bash
./build/telemetry-demo --config config/config.example.json
```

Health endpoint, when enabled in config:

```bash
curl http://127.0.0.1:8080/health
```

Run tests:

```bash
ctest --test-dir build --output-on-failure
```

Or use the helper:

```bash
./scripts/verify.sh
```

Run a file-backed sensor simulator:

```bash
python3 tools/file_sensor_simulator.py --path /tmp/telemetry-demo-sensor.txt
```

Hidden interview mode:

```bash
./build/telemetry-demo --interview-easter-egg
```

It prints a small C++/embedded checklist: RAII, stack vs heap, empty class size, struct layout on the current processor/compiler and a few classic interview questions.

## Docker

```bash
docker build -t telemetry-demo .
docker run --rm telemetry-demo
```

## Project Layout

```text
.
├── config/                 # neutral runtime config
├── docs/                   # architecture and integration notes
├── packaging/              # systemd, sysusers, tmpfiles examples
├── scripts/                # build/demo/verify helpers
├── src/
│   ├── app/                # application lifecycle
│   ├── config/             # config loader
│   ├── metrics/            # metric model
│   ├── sensors/            # simulated/file-backed sensors
│   ├── service/            # signal handling and clock helper
│   ├── storage/            # SQLite store
│   └── transport/          # file and dry-run HTTP publishers
├── tests/                  # small ctest suite
└── yocto/                  # example Yocto recipe
```

## What Was Removed

This public version deliberately removes:

- product-specific Modbus register maps,
- direct I2C device logic,
- relay control,
- customer API protocol,
- production database schema,
- deployment paths tied to private infrastructure,
- credentials, tokens, VPN paths and business domains.

## Yocto Context

`yocto/telemetry-demo.bb` is an example recipe. It points at the public repository and can be copied into a real Yocto layer. A release-oriented layer should pin `SRCREV` to a reviewed commit.

The recipe demonstrates how the application would be installed together with:

- `/usr/bin/telemetry-demo`,
- `/etc/telemetry-demo/config.json`,
- `telemetry-demo.service`,
- sysusers/tmpfiles definitions.

## Documentation

- `docs/architecture.md`
- `docs/configuration.md`
- `docs/runtime-demo.md`
- `docs/cross-build.md`
- `docs/yocto-integration.md`
- `docs/security.md`
- `docs/interview-talking-points.md`
