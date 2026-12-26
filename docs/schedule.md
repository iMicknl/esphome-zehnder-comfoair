# Monitor active schedule entries and enabled entry masks

In a local board YAML add `schedule: !include packages/schedule.yml` after the base package. In Device Builder select this fork and set zehnder_comfoair_ref and the package ref to the same branch. Append `packages/schedule.yml` to the files list.

Read-only. Active indices and enabled bit positions from PDO 33–35 and 321–323 are diagnostic hints. They do not establish weekday/time mappings. Compare transitions with the display. No writes or schedule editor.

Hardware verification pending. Telemetry extensions use the configured unit node. Packages with freshness checks share a paced 60 s PDO cycle.
