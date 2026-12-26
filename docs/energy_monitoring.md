# Expose preheater consumption and integrated energy estimates

Add `energy_monitoring: !include packages/energy_monitoring.yml` under packages in a local board configuration, or append `packages/energy_monitoring.yml` to the remote package files list. Select the same fork branch for the package and external component. Use the full base configuration. Remove the include to disable.

Based on the telemetry proposed by ArturDevCraft and tudstudent. Verify PDO 144–146 against the display. Estimates integrate reported watts since boot independently of native counters. Missing readings can bias estimates. Combined watts exclude auxiliary electronics.

Validate with `esphome config` and compile before installation. Check startup without the unit, reconnect, then compare readings to the unit display. Preserve existing controls and automations.
