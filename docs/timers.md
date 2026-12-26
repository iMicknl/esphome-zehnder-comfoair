# Add adjustable boost, bypass and preset timers

In a local board YAML add `timers: !include packages/timers.yml` after the base package. In Device Builder select this fork and set zehnder_comfoair_ref and the package ref to the same branch. Append `packages/timers.yml` to the files list.

Choose 1–720 whole minutes and a mode before pressing Start. Selection alone sends no command. Cancel last timer targets the last timer group started locally since boot. The unit exposes shared timer slots, so a newer external override in that group could also be cancelled. Original buttons remain available. Verify a short boost first.

Hardware verification pending. Telemetry extensions use the configured unit node. Packages with freshness checks share a paced 60 s PDO cycle.
