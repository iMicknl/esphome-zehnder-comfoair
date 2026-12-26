# Estimate sensible heat recovery and ventilation efficiency

Add `efficiency: !include packages/efficiency.yml` under packages in a local board configuration, or append `packages/efficiency.yml` to the remote package files list. Select the same fork branch for the package and external component. Use the full base configuration. Remove the include to disable.

Uses PDO 277 and 278 around the exchanger. Verify sensor placement. Recovery is unknown with open bypass or less than 3 °C difference. Specific power uses mean flow.

Validate with `esphome config` and compile before installation. Check startup without the unit, reconnect, then compare readings to the unit display. Preserve existing controls and automations.
