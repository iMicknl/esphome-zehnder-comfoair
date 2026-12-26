# Estimate sensible heat recovery and ventilation efficiency

In a local board YAML add `efficiency: !include packages/efficiency.yml` after the base package. In Device Builder select this fork and set zehnder_comfoair_ref and the package ref to the same branch. Append `packages/efficiency.yml` to the files list.

Checks fan flow, temperature difference, bypass and PDO 230 frost/bypass flags. Missing or older than 150 s inputs suppress affected estimates. Confirm PDO 277 and 278 placement. An unsupported constraint or temperature sensor may leave efficiency unknown.

Hardware verification pending. Telemetry extensions use the configured unit node. Packages with freshness checks share a paced 60 s PDO cycle.
