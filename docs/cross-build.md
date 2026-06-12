# Cross Build and Yocto Integration

`telemetry-demo` is designed to be packaged into an embedded Linux image rather than copied manually to the target.

## Native local build

For local development:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Yocto recipe

The example recipe is:

```text
yocto/telemetry-demo.bb
```

It demonstrates:

- CMake-based build integration,
- SQLite dependency declaration,
- systemd unit installation,
- config installation under `/etc/telemetry-demo/`,
- `sysusers.d` user creation,
- `tmpfiles.d` runtime directory creation.

Expected target files:

```text
/usr/bin/telemetry-demo
/etc/telemetry-demo/config.json
/lib/systemd/system/telemetry-demo.service
/lib/sysusers.d/telemetry-demo.conf
/lib/tmpfiles.d/telemetry-demo.conf
```

## SDK workflow

In a full Yocto project, build the SDK:

```bash
bitbake demo-image -c populate_sdk
```

Install the generated SDK shell script, then source its environment file:

```bash
source /opt/poky/*/environment-setup-*
```

After that, a CMake build can use the SDK compiler and sysroot:

```bash
cmake -S . -B build-sdk
cmake --build build-sdk
```

## Why this is useful

This shows both paths an embedded team usually needs:

- Yocto builds the application into the image for releases.
- The SDK lets developers build and debug the same application outside BitBake.
