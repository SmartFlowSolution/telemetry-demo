#!/usr/bin/env bash
set -euo pipefail

cmake -S . -B build
cmake --build build
./build/telemetry-demo --config config/config.example.json
