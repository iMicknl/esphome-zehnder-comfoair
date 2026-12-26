# Reconcile humidity and temperature controls with device settings

In a local board YAML add `property_readback: !include packages/property_readback.yml` after the base package. In Device Builder select this fork and set zehnder_comfoair_ref and the package ref to the same branch. Append `packages/property_readback.yml` to the files list.

Include packages/rmi_device_info.yml first. Temperature passive, humidity comfort and humidity protection start without a restored value. Only a valid read updates the select. Last setting verification reports the latest request, with a 30 s confirmation limit. The previous confirmed value can remain displayed during an outage. Check RMI connected before acting on it.

Hardware verification pending. Telemetry extensions use the configured unit node. Packages with freshness checks share a paced 60 s PDO cycle.
