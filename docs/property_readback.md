# Reconcile humidity and temperature controls with device settings

Add `property_readback: !include packages/property_readback.yml` under packages in a local board configuration, or append `packages/property_readback.yml` to the remote package files list. Select the same fork branch for the package and external component. Use the full base configuration. Remove the include to disable.

Include rmi_device_info.yml too. Change settings on the physical display and verify the three selects within two polling cycles. Existing optimistic writes remain until the next successful read.

Validate with `esphome config` and compile before installation. Check startup without the unit, reconnect, then compare readings to the unit display. Preserve existing controls and automations.
