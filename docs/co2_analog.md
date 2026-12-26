# Add optional OptionBox voltage and native CO2 readings

Add `co2_analog: !include packages/co2_analog.yml` under packages in a local board configuration, or append `packages/co2_analog.yml` to the remote package files list. Select the same fork branch for the package and external component. Use the full base configuration. Remove the include to disable.

Based on PDO research by tudstudent and aiocomfoconnect. Dedicated exact filters accept high IDs. Verify 75 gives 7.5 V and a little-endian 0x0320 gives 800 ppm. No voltage-to-ppm assumption. Requires corresponding accessories.

Validate with `esphome config` and compile before installation. Check startup without the unit, reconnect, then compare readings to the unit display. Preserve existing controls and automations.
