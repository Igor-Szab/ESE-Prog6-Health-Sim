# User Stories

These are initial user stories derived from the Programming 6 challenge. They should be refined and linked to final requirements.

## Nursing instructor

**US-01**  
As a nursing instructor, I want to load a predefined patient scenario so that I can prepare a training session without changing source code.

**US-02**  
As a nursing instructor, I want to start, pause and stop a scenario so that I remain in control of the training session.

**US-03**  
As a nursing instructor, I want to see the current patient state and vital signs so that I can monitor the simulation.

**US-04**  
As a nursing instructor, I want performed interventions to be evaluated against the scenario so that trainees receive meaningful feedback.

**US-05**  
As a nursing instructor, I want a debrief timeline at the end of the scenario so that I can discuss actions and timing with the trainee.

## Nurse in training

**US-06**  
As a nurse in training, I want SimDevices to behave consistently with the simulated patient so that the exercise resembles a real clinical workflow.

**US-07**  
As a nurse in training, I want my interventions to influence the simulated patient's progression so that clinical decisions have observable consequences.

## SimDevice

**US-08**  
As a SimDevice, I want to receive relevant patient parameters through a stable MQTT interface so that my firmware does not depend on the scenario engine implementation.

**US-09**  
As a SimDevice, I want to publish status and detected events so that the scenario engine and instructor view can react to device activity and failures.

## Development team

**US-10**  
As a developer, I want core transition, timing and scoring logic to be testable without hardware or a broker so that regressions can be detected automatically.

**US-11**  
As a developer, I want components to depend on explicit interfaces so that implementations can be replaced without modifying unrelated components.
