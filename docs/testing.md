# Testing Strategy

## Unit tests

Core logic should be tested without MQTT or physical hardware.

Initial required areas:

- scenario parsing/validation;
- initial-state selection;
- timeout transitions;
- intervention transitions;
- pause/resume timing;
- transition boundary cases;
- early-warning/PEWS calculation;
- debrief timeline ordering.

CppUTest is already configured in the repository.

## Test doubles

External communication should be behind an interface so tests can substitute a fake message bus rather than run a broker.

Physical device drivers should similarly be replaceable with fakes or mocks where practical.

## MQTT integration

At least one reproducible MQTT integration test should demonstrate:

```text
control/start
    -> engine
    -> state/current + state/vitals
    -> simulated intervention/device event
    -> engine transition/feedback
```

Use a local Mosquitto broker during development.

## Hardware tests

Hardware verification must distinguish:

- code compiled;
- firmware uploaded;
- peripheral detected;
- sensor/device produced plausible raw data;
- calibrated physical measurement verified.

Do not report simulated values as physical measurements.

## Reporting

Test results used as assessment evidence should be reproducible and recorded in the repository, README, report or CI output.
