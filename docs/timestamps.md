# Publish stable UTC deadlines for fan and bypass timers

In a local board YAML add `timestamps: !include packages/timestamps.yml` after the base package. In Device Builder select this fork and set zehnder_comfoair_ref and the package ref to the same branch. Append `packages/timestamps.yml` to the files list.

Opt-in migration inspired by RapierXbox. Replaces visible countdowns with UTC deadlines. Move automations referencing the old countdowns before enabling. Remove this include to restore them. A single decoder stores seconds until clock sync and ignores jitter up to 10 seconds. An expired deadline clears locally. No change to permanent fan presets.

Hardware verification pending. Telemetry extensions use the configured unit node. Packages with freshness checks share a paced 60 s PDO cycle.
