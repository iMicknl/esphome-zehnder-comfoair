# Calculate absolute humidity, dew point and moisture removal

In a local board YAML add `humidity_metrics: !include packages/humidity_metrics.yml` after the base package. In Device Builder select this fork and set zehnder_comfoair_ref and the package ref to the same branch. Append `packages/humidity_metrics.yml` to the files list.

Shared Magnus calculations over liquid water. The drying potential is extract minus outdoor absolute humidity. Moisture removal is an estimate based on both flows. Missing or stale source measurements yield unknown. No automatic control. See tests/moisture.cpp.

Hardware verification pending. Telemetry extensions use the configured unit node. Packages with freshness checks share a paced 60 s PDO cycle.
