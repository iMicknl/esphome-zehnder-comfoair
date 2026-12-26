# Expose preheater consumption and integrated energy estimates

In a local board YAML add `energy_monitoring: !include packages/energy_monitoring.yml` after the base package. In Device Builder select this fork and set zehnder_comfoair_ref and the package ref to the same branch. Append `packages/energy_monitoring.yml` to the files list.

Based on telemetry work by ArturDevCraft and tudstudent. Compare native counters and instantaneous watts first. Raw watts are integrated only from an observed 1 kWh transition. A gap freezes interpolation until a new boundary. Fraction checkpoints use 0.01 kWh steps. After power loss a small fraction can be lost. Estimated totals use total rather than total_increasing to avoid interpreting a small drop as a meter reset. Do not count estimates and hardware totals together. See tests/energy_estimate.cpp.

Hardware verification pending. Telemetry extensions use the configured unit node. Packages with freshness checks share a paced 60 s PDO cycle.
