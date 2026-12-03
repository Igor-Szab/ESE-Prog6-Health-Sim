# MQTT Contract

This project follows the topic set from the official Programming 6 MQTT skeleton.

All payloads are JSON objects and contain at least a Unix epoch `timestamp`.

## Control

| Topic | Publisher | Purpose |
| --- | --- | --- |
| `scenario/control/load` | scenario editor/controller | Load a scenario JSON object |
| `scenario/control/start` | scenario editor/controller | Start the loaded scenario |
| `scenario/control/pause` | scenario editor/controller | Pause the scenario |
| `scenario/control/stop` | scenario editor/controller | Stop/reset the scenario |

## Scenario state

| Topic | Publisher | Required data |
| --- | --- | --- |
| `scenario/state/current` | engine | `state_id`, `state_name`, `time_in_state` |
| `scenario/state/vitals` | engine | `state_id`, `time_in_state`, `vitals`, `ews`, `ews_color` |

The official starter's vitals object uses the fields:

```text
HR
SBP
DBP
RR
SpO2
Temp
AVPU
```

## Interventions

| Topic | Publisher | Required data |
| --- | --- | --- |
| `scenario/interventions/performed` | SimDevice / instructor view / detector | `intervention`, `source`; optional `device_id` |
| `scenario/interventions/feedback` | engine | `intervention`, `result`, timing information |

Known intervention sources:

```text
detected
simulated
```

## Devices

Device topics use:

```text
scenario/devices/<ID>/command/<param>
scenario/devices/<ID>/event/<event>
scenario/devices/<ID>/status
```

Status should be retained. SimDevices should register a last-will message reporting `connected: false` where supported.

## Debrief

```text
scenario/debrief
```

The engine publishes the scenario timeline/debrief when the scenario ends.

## Compatibility rule

Existing official topic names and required fields must not be renamed. Extensions may add fields or additional topics without breaking existing components.

This contract should be treated as an API between team members. Changes require review because independently developed nodes depend on it.
