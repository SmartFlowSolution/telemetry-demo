# Configuration

The sample config is `config/config.example.json`.

Important fields:

- `device_id`: neutral public device identifier.
- `database_path`: SQLite database path. In the packaged example this points under `/var/lib/telemetry-demo`.
- `interval_seconds`: delay between samples when running continuously.
- `iterations`: number of loops; `0` means run until stopped.
- `publish_queue_limit`: maximum number of pending publish batches.
- `health_enabled`: enables the local HTTP `/health` endpoint.
- `health_port`: localhost port used by the health endpoint.
- `publisher_type`: `file` or `http`.
- `publisher_dry_run`: when true, HTTP publisher prints the payload instead of sending it.
- `sensors`: neutral sensor definitions.

Supported sensor types:

- `simulated`: deterministic generated value.
- `file`: reads a numeric value from a file.
- `cpu_temp`: reads Linux thermal zone style values and scales millidegrees to degrees.

The config parser is intentionally small and suited for the included example file. In a production service, use a full JSON parser and schema validation.
