# Firmware

This directory contains firmware libraries for the
SimDevices used in the ESE Health Simulation project.

## Thermometer

The thermometer firmware is implemented as a reusable
C++17 library with hardware-independent interfaces.

The implementation supports:

- Body and surface temperature modes.
- Trigger-based measurements.
- Connection status management.
- Temperature command validation.
- Independent storage of temperature values.
- Automated unit testing using fake hardware.

## Documentation

- [Thermometer firmware](../docs/thermometer_firmware.md)
- [System architecture](../docs/architecture.md)
- [MQTT communication contract](../docs/mqtt_contract.md)
- [Testing strategy](../docs/testing.md)

## Implementation

- [Header files](thermometer/include/thermometer/)
- [Source files](thermometer/src/)
- [Unit tests](thermometer/tests/)
- [Fake hardware implementations](thermometer/tests/fakes/)