# Read Zehnder model and firmware via bounded RMI requests

In a local board YAML add `rmi_device_info: !include packages/rmi_device_info.yml` after the base package. In Device Builder select this fork and set zehnder_comfoair_ref and the package ref to the same branch. Append `packages/rmi_device_info.yml` to the files list.

The client accepts only known GET requests, with eight slots, one in flight, 1.8 s response timeout, two retries for transient transport failures and no automatic write retries. An incoming control command interrupts the pending read. Writes use 0/1 and reads 2/3 when enabled. Each read sequence is held for 5 s after completion. This limits stale responses but cannot distinguish a valid same-shaped reply delayed beyond reuse. Verify reply sequence echo on the actual unit before relying on data.

Model and firmware refresh daily while healthy. Hardware revision is also the 45 s heartbeat. RMI connectivity expires after 100 s without a valid reply. Serial requires a separate packages/zehnder_serial.yml include. Avoid verbose CAN logs with private identifiers. Test using g++ -std=c++17 tests/rmi_transport.cpp -o /tmp/rmi && /tmp/rmi.

Hardware verification pending. Telemetry extensions use the configured unit node. Packages with freshness checks share a paced 60 s PDO cycle.
