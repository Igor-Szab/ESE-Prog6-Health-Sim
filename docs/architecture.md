# Architecture

## Initial component view

```text
Scenario Editor / Instructor Controls
                |
                | scenario/control/*
                v
        +------------------+
        | Scenario Engine  |
        |------------------|
        | Scenario model   |
        | State machine    |
        | Scenario clock   |
        | Transition logic |
        | EWS / PEWS logic |
        | Event timeline   |
        +---------+--------+
                  |
                  | IMessageBus / MQTT boundary
                  v
            Mosquitto broker
          /        |         \
         v         v          v
Instructor View  SimDevice   Monitor
                  |
                  +-- virtual thermometer
                  +-- physical thermometer
                  +-- future devices
```

## Dependency rule

Core scenario logic must remain independent from:

- Mosquitto;
- GUI frameworks;
- Raspberry Pi-specific APIs;
- SensorHub/ActuatorHub hardware;
- physical SimDevice drivers.

The application layer is responsible for wiring concrete adapters to core interfaces.

## Initial C++ package direction

The repository already contains:

```text
core/   pure C++ logic
app/    composition root / executable
tests/  CppUTest
```

Planned additions should preserve that split rather than moving I/O into `core/`.

Possible future packages:

```text
mqtt/
devices/
scenarios/
docs/
```

## SOLID intent

- **SRP:** scenario state logic, MQTT transport, device behaviour and presentation remain separate responsibilities.
- **OCP:** new scenarios, transition definitions and SimDevices should be added without editing central switch statements for every new case.
- **LSP:** implementations of shared interfaces must be substitutable in tests and applications.
- **ISP:** interfaces should expose only the operations a component actually requires.
- **DIP:** core and device classes depend on abstractions, while the application wires concrete MQTT/hardware adapters.

## Reference repositories

The teacher's Programming 6 repository is authoritative for challenge requirements and starter contracts.

The K.E.V.I.N repository is reference-only. Its current pressure-sensing firmware demonstrates SensorHub communication and candidate ventilation detection, but it is not the architecture baseline for this project and must not be modified by this group.
