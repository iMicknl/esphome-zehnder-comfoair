# Read Zehnder model and firmware via bounded RMI requests

Add `rmi_device_info: !include packages/rmi_device_info.yml` under packages in a local board configuration, or append `packages/rmi_device_info.yml` to the remote package files list. Select the same fork branch for the package and external component. Use the full base configuration. Remove the include to disable.

Use zehnder_comfoair_ref matching the fork branch. One outstanding read, 1.8 s timeout, retry on next cycle. Check node and sequence matching, multi-frame model, and version against the display. Serial disabled by default. Protocol reference: michaelarnauts/aiocomfoconnect docs/PROTOCOL-RMI.md.

Validate with `esphome config` and compile before installation. Check startup without the unit, reconnect, then compare readings to the unit display. Preserve existing controls and automations.
