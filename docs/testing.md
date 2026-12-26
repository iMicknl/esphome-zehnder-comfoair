# AtomS3 test guide

Keep the existing name, board, secrets, encryption key, OTA settings and pin overrides. Save your existing YAML and firmware first. Avoid running two CAN bridges with the same local ID. Temporarily pause external ventilation automations. Use the existing device, not a second one.

    substitutions:
      zehnder_comfoair_ref: integration-testing
      ota_password: !secret ota_password
    packages:
      zehnder:
        url: https://github.com/iMicknl/esphome-zehnder-comfoair.git
        ref: integration-testing
        files:
          - zehnder-comfoair-q-m5stack-atoms3.dashboard.yml
          - packages/extended.yml

1. For the first pass replace extended.yml with rmi_device_info.yml. Check the configured unit node and compare model and firmware to the display. Allow two minutes. Stop if readings are wrong, timeouts increase or ventilation changes unexpectedly.
2. Enable extended.yml for the nine core packages. Check timestamps, RMI connected, alarms, schedule indices, temperature and energy. Repoint legacy countdown references. Verify there are no writes at startup with the local climate controller idle.
3. Add packages/co2_sensors.yml or packages/analog_inputs.yml only for installed accessories. Serial is separate and optional. For all ten packages include co2_analog.yml alongside extended.yml.
4. Test a five-minute boost, natural expiration and cancellation while present. Check original mode returns. Verify the three settings from the display before changing one and restoring it. Do not induce faults. Re-enable automations once entity references and behavior are verified.
5. Roll back by restoring your original YAML, including both refs and source URL, then reinstall. No automatic rollback or device update is included.

Per-feature details and limits are in docs/*.md. This branch is a combined test snapshot, not a release.
