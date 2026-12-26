# Add optional OptionBox voltage and native CO2 readings

In a local board YAML add `co2_analog: !include packages/co2_analog.yml` after the base package. In Device Builder select this fork and set zehnder_comfoair_ref and the package ref to the same branch. Append `packages/co2_analog.yml` to the files list.

Based on PDO research from tudstudent and aiocomfoconnect. Prefer including only packages/analog_inputs.yml or packages/co2_sensors.yml when applicable. The combined package enables both. The substitutions analog_inputs_node and co2_sensors_node default to zero (configured unit node), or select a verified source 1–63. Values expire after 150 seconds. No conversion of arbitrary voltages to ppm.

Hardware verification pending. Telemetry extensions use the configured unit node. Packages with freshness checks share a paced 60 s PDO cycle.
