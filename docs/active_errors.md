# Read active ventilation alarms and error numbers

Add `active_errors: !include packages/active_errors.yml` under packages in a local board configuration, or append `packages/active_errors.yml` to the remote package files list. Select the same fork branch for the package and external component. Use the full base configuration. Remove the include to disable.

Include rmi_device_info.yml too. Compare the 32-byte error bitmap against an existing maintenance alert. Last successful read is retained on timeout. No resets. Firmware-specific descriptions pending.

Validate with `esphome config` and compile before installation. Check startup without the unit, reconnect, then compare readings to the unit display. Preserve existing controls and automations.
