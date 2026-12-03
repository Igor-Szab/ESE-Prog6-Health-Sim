# Contributing

This repository is a four-person Programming 6 group project.

## Branch workflow

Do not develop directly on `main`.

Create a focused branch from the latest `main`:

```text
feat/<short-feature>
fix/<short-fix>
test/<short-test>
docs/<short-doc-task>
```

Examples:

```text
feat/scenario-engine
feat/mqtt-bus
feat/virtual-thermometer
docs/requirements
```

Keep commits small and use clear imperative messages.

## Pull requests

Every change intended for `main` should go through a pull request.

Before merging:

1. Build the project.
2. Run the relevant tests.
3. Check documentation affected by the change.
4. Request review from at least one teammate.
5. Resolve review comments before merging.

This workflow supports the Programming 6 rubric requirement for feature branches, pull requests and teammate reviews.

## Design rules

- Keep core scenario logic independent from MQTT, GUI and hardware I/O.
- Depend on interfaces at component boundaries.
- Keep the official `scenario/...` MQTT topic names and required payload fields compatible with the teacher skeleton.
- Add new requirements and design decisions to the documentation before or with the implementation.
- Add automated tests for core logic.
- Do not use simulated values as evidence of physical hardware measurements.

## Definition of done

A task is done when its implementation, tests and relevant documentation are consistent and the pull request has been reviewed.
