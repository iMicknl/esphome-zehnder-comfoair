# Add adjustable boost, bypass and preset timers

Add `timers: !include packages/timers.yml` under packages in a local board configuration, or append `packages/timers.yml` to the remote package files list. Select the same fork branch for the package and external component. Use the full base configuration. Remove the include to disable.

Changing minutes sends nothing. Press a timed button to apply. Verify 30 minutes sends 1800 seconds. Use existing Boost off, Bypass Auto or Auto Ventilation to cancel.

Validate with `esphome config` and compile before installation. Check startup without the unit, reconnect, then compare readings to the unit display. Preserve existing controls and automations.
