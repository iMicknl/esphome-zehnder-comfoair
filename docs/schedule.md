# Monitor active schedule entries and enabled entry masks

Add `schedule: !include packages/schedule.yml` under packages in a local board configuration, or append `packages/schedule.yml` to the remote package files list. Select the same fork branch for the package and external component. Use the full base configuration. Remove the include to disable.

Partial read-only scheduling support. Compare PDO 33–35 and 321–323 to known schedule transitions. Enabled entries are raw bit masks. Entry definitions and writing weekly programs remain unverified and are excluded.

Validate with `esphome config` and compile before installation. Check startup without the unit, reconnect, then compare readings to the unit display. Preserve existing controls and automations.
