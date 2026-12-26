# Read active ventilation alarms and error numbers

In a local board YAML add `active_errors: !include packages/active_errors.yml` after the base package. In Device Builder select this fork and set zehnder_comfoair_ref and the package ref to the same branch. Append `packages/active_errors.yml` to the files list.

Include packages/rmi_device_info.yml first. A 32-byte bitmap drives the problem sensor. After 150 s without a valid reading the alarm becomes unknown. Common fan, pressure and flow codes have labels. Other codes retain numeric IDs because firmware mappings vary. No reset writes. Check an existing alert without inducing faults.

Hardware verification pending. Telemetry extensions use the configured unit node. Packages with freshness checks share a paced 60 s PDO cycle.
