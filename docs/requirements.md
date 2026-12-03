# Requirements

This is the initial requirements baseline. Requirements should remain SMART, classified with FURPS+, prioritized with MoSCoW, and traceable to user stories.

| ID | Requirement | FURPS+ | MoSCoW | Source | Verification |
| --- | --- | --- | --- | --- | --- |
| REQ-F-001 | The system shall load a valid scenario definition from JSON and expose its configured initial state. | Functionality | Must | US-01 | Automated scenario-loading test |
| REQ-F-002 | The scenario controller shall support load, start, pause and stop commands. | Functionality | Must | US-02 | MQTT integration test |
| REQ-F-003 | While a scenario is running, the engine shall publish the current state and vital signs at least once per second. | Functionality / Performance | Must | US-03 | Integration test and MQTT log |
| REQ-F-004 | The engine shall process timeout-based transitions defined by the active scenario. | Functionality | Must | US-07 | Automated transition/timing test |
| REQ-F-005 | The engine shall process intervention-triggered transitions defined by the active scenario. | Functionality | Must | US-04, US-07 | Automated transition test |
| REQ-F-006 | The system shall publish intervention feedback after receiving a performed intervention. | Functionality | Must | US-04 | MQTT integration test |
| REQ-F-007 | The system shall produce a debrief timeline containing significant scenario, intervention and device events at scenario end. | Functionality | Must | US-05 | Automated test + end-to-end demo |
| REQ-I-001 | Components shall use the official `scenario/...` MQTT topic contract and preserve the required payload fields defined by the teacher starter. | Interface | Must | US-08, US-09 | Topic/payload unit tests |
| REQ-I-002 | A SimDevice shall publish retained connection status and use a last-will disconnect status where supported by the MQTT client. | Interface / Reliability | Should | US-09 | MQTT integration test |
| REQ-D-001 | Core scenario logic shall not depend directly on MQTT, GUI or physical hardware I/O. | Design constraint | Must | US-10 | Code review + unit-test build |
| REQ-D-002 | Replaceable external services and devices shall be accessed through explicit interfaces or abstract boundaries. | Design constraint | Must | US-11 | Design/code review |
| REQ-T-001 | Automated unit tests shall cover core transition, timing and early-warning-score logic. | Supportability | Must | US-10 | CTest result |
| REQ-T-002 | The project shall include at least one reproducible integration test through MQTT. | Supportability | Must | US-10 | Integration-test log |
| REQ-P-001 | The proof-of-concept shall run the selected training scenario end-to-end from control input through engine, SimDevice interaction and debrief. | Functionality | Must | US-01..US-09 | Live demonstration |
| REQ-E-001 | A new scenario shall be addable without recompiling scenario-specific transition logic. | Supportability / Extensibility | Should | US-01, US-11 | Add second scenario and run tests |

## Notes

The exact clinical scoring rules, GUI requirements, SimDevice hardware choices and additional scenarios still require refinement. Do not silently convert assumptions into final requirements; update this table when the team or teacher confirms them.
