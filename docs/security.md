# Security Notes

This public project avoids real credentials and business endpoints.

The systemd unit demonstrates basic hardening:

- dedicated service user,
- `NoNewPrivileges=true`,
- private temporary directory,
- protected system and home paths,
- explicit writable paths.

For a production device, add:

- read-only root filesystem where possible,
- validated config ownership and permissions,
- signed OTA updates,
- secret provisioning outside the image,
- transport authentication,
- monitored service health and restart policy.
