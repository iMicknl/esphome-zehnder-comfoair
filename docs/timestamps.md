# Publish stable UTC deadlines for fan and bypass timers

Add `timestamps: !include packages/timestamps.yml` under packages in a local board configuration, or append `packages/timestamps.yml` to the remote package files list. Select the same fork branch for the package and external component. Use the full base configuration. Remove the include to disable.

Inspired by RapierXbox’s timestamp proposal. Opting in hides the two legacy countdown entities. Migrate references to Next fan/bypass change at. Test a timer, jitter under 10 seconds, cancellation and HA clock sync. Fan control semantics stay unchanged.

Validate with `esphome config` and compile before installation. Check startup without the unit, reconnect, then compare readings to the unit display. Preserve existing controls and automations.
