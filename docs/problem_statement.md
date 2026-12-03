# Problem Statement

## Context

The Programming 6 challenge concerns a scenario-driven patient simulation system for nursing training connected to the Wilhelmina Children's Hospital (WKZ) context.

The system should allow an instructor to run a pediatric training scenario in which patient state changes over time and in response to interventions. Physical or virtual SimDevices communicate with the scenario system through MQTT.

## Problem

A training scenario should not depend on one monolithic application or on hard-coded device behaviour. Instructors need a simulation in which the scenario, patient state, devices and observations can evolve independently while still interoperating reliably.

The group therefore needs to build a proof-of-concept that can:

- load and run a scenario;
- publish the current scenario state and vital signs;
- accept interventions and device events;
- provide feedback and a debrief;
- work with at least one SimDevice;
- keep core decision logic testable without requiring live hardware or an MQTT broker.

## Initial scope

The first end-to-end scenario is the pediatric anaphylaxis example supplied by the teacher.

The first development target is a vertical slice:

```text
scenario JSON
    -> scenario engine
    -> MQTT
    -> virtual SimDevice / monitor
    -> intervention
    -> state transition
```

## Validation status

This is an initial engineering problem statement based on the official Programming 6 challenge. It still needs validation with the teacher and, where possible, a WKZ or nursing-domain expert. Feedback and resulting changes should be recorded here or in a linked decision log.
