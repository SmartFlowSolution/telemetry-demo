# Yocto Integration

The `yocto/telemetry-demo.bb` file is an example recipe showing how this component would be packaged for an embedded Linux image.

It demonstrates:

- CMake-based build integration,
- SQLite dependency declaration,
- systemd service installation,
- sysusers/tmpfiles packaging hooks,
- installing a sample runtime config into `/etc/telemetry-demo/config.json`.

In a release-oriented Yocto layer, pin `SRCREV` to a reviewed commit. For local development, use `devtool modify telemetry-demo` or a temporary `file://` source override instead of committing `${AUTOREV}` into a release branch.
