# Calculate absolute humidity, dew point and moisture removal

Add `humidity_metrics: !include packages/humidity_metrics.yml` under packages in a local board configuration, or append `packages/humidity_metrics.yml` to the remote package files list. Select the same fork branch for the package and external component. Use the full base configuration. Remove the include to disable.

Magnus approximation over water. Positive values indicate net removal. Verify at 20 °C and 50% RH (8.6 g/m³, 9.3 °C dew point). No automatic speed changes.

Validate with `esphome config` and compile before installation. Check startup without the unit, reconnect, then compare readings to the unit display. Preserve existing controls and automations.
