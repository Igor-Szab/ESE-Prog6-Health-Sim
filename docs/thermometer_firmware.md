# Thermometer firmware

**ESE Health Simulation · Programming 6 · C++17**

The scenario engine supplies simulated temperatures. The nurse decides when to measure by pressing the trigger. A valid press produces one displayed temperature, one beep and one call to publish the measurement.

**Verification on 30 December 2026** · Both CTest suites passed on Windows. The thermometer suite ran 25 tests and 56 checks using fake devices. The tests cover the controller through its C++ interfaces. MQTT delivery and physical hardware remain unverified.

## 1. How a measurement works

A command updates one of two stored values. It cannot trigger a reading by itself. Each call to `update()` processes at most one command before sampling the button, so a valid command and a press in the same update use the new value.

```mermaid
flowchart TD
    A["update()"] --> B{"Running?"}
    B -->|No| Z["Return"]
    B -->|Yes| C["Read up to one command"]
    C --> D{"Known mode and finite value?"}
    D -->|Yes| E["Replace value for that mode"]
    D -->|No command or invalid| F["Sample trigger"]
    E --> F
    F --> G{"Released to pressed?"}
    G -->|No| H["Remember trigger level"]
    G -->|Yes| I{"Selected mode has a value?"}
    I -->|No| H
    I -->|Yes| J["Show measuring and beep"]
    J --> K["Display and publish the selected value"]
    K --> H
    H --> Z
```

### Example with a held button

The table shows six consecutive updates in body mode. Each row represents one call to `update()`.

| Update | Incoming command | Button | Stored body value | New publication |
| --- | --- | --- | --- | --- |
| 1 | Body 37.2 °C | Released | 37.2 °C | None |
| 2 | None | Pressed | 37.2 °C | Body 37.2 °C |
| 3 | Body 38.5 °C | Held | 38.5 °C | None |
| 4 | Surface 25.0 °C | Held | 38.5 °C | None |
| 5 | None | Released | 38.5 °C | None |
| 6 | None | Pressed | 38.5 °C | Body 38.5 °C |

The second button press reports 38.5 °C. The surface command updated its own slot. Switching to surface mode and pressing again after release would report 25.0 °C.

## 2. Class design

[The controller](../firmware/thermometer/include/thermometer/Thermometer.hpp) receives four interface references through its constructor. The application owns the objects and must keep them alive as long as the controller uses them.

```mermaid
classDiagram
    direction TB
    class Thermometer {
        +start()
        +stop()
        +update()
        +setMode(MeasurementMode mode)
        +mode() MeasurementMode
        +isRunning() bool
    }
    class IDisplay {
        <<interface>>
        +showReady()
        +showMeasuring()
        +showTemperature(double valueC)
    }
    class IBuzzer {
        <<interface>>
        +beep()
    }
    class ITrigger {
        <<interface>>
        +isPressed() bool
    }
    class IConnection {
        <<interface>>
        +receiveTemperatureCommand()
        +publishMeasurement(double valueC, MeasurementMode mode)
        +publishStatus(bool connected)
    }
    Thermometer --> IDisplay
    Thermometer --> IBuzzer
    Thermometer --> ITrigger
    Thermometer --> IConnection
    IDisplay <|.. FakeDisplay
    IBuzzer <|.. FakeBuzzer
    ITrigger <|.. FakeTrigger
    IConnection <|.. FakeConnection
```

| Test double | What the test controls or observes |
| --- | --- |
| `FakeDisplay` | Ready, measuring and temperature call counts, plus the last displayed value |
| `FakeBuzzer` | Number of beep requests |
| `FakeTrigger` | Pressed or released input level |
| `FakeConnection` | FIFO command queue, status changes, measurement count, last mode and value |

Each fake implements the same interface as a future hardware or transport adapter. This lets a test exercise the production controller without a broker, board or physical display.

## 3. Current lifecycle

The controller has two persistent operating states represented by `running_`. The measuring indication and the result occur within one update.

```mermaid
stateDiagram-v2
    [*] --> Stopped
    Stopped --> Running : start()
    Running --> Stopped : stop()
    Running --> Running : update()
    Stopped --> Stopped : update() ignored
```

- **Startup.** Body is the initial mode. Starting samples the current trigger level, shows ready and publishes connected status. A button already held must be released before it can trigger a reading.
- **Shutdown.** Stopping clears both stored temperatures and publishes disconnected status. The selected mode survives a restart. Calling start while running or stop while stopped has no effect.
- **Input validation.** Missing values use `std::optional<double>`. A non-finite value or unknown command mode leaves the previous valid value intact. There is no numerical range check.
- **Queue behaviour.** While stopped, the controller does not read the connection. Clearing the two stored values does not flush pending commands in an external adapter.

## 4. Successful measurement sequence

This example uses the initial body temperature from the [anaphylaxis scenario](../scenarios/anaphylaxis.json). The device is already running and the trigger was previously released.

```mermaid
sequenceDiagram
    participant T as Thermometer
    participant C as IConnection
    participant B as ITrigger
    participant D as IDisplay
    participant S as IBuzzer
    T->>C: receiveTemperatureCommand()
    C-->>T: Body, 37.2 °C
    T->>B: isPressed()
    B-->>T: true
    T->>D: showMeasuring()
    T->>S: beep()
    T->>D: showTemperature(37.2)
    T->>C: publishMeasurement(37.2, Body)
```

The connection interface returns no delivery acknowledgement. The tests can verify that the controller called it with the correct arguments. Broker delivery requires a separate integration test.

## 5. Build and reproduce the tests

Run from the repository root in PowerShell with MSYS2 UCRT64, Ninja and CMake installed. The initial configuration downloads CppUTest unless it is already cached.

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
cmake -S . -B build/firmware-test -G Ninja -DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe
cmake --build build/firmware-test
ctest --test-dir build/firmware-test --output-on-failure
.\build\firmware-test\tests\test_thermometer.exe -v
```

Check configuration and compilation before interpreting CTest results. A failed build can leave an older test executable in place.

| Verification | Recorded result |
| --- | --- |
| CTest project | 2 of 2 suites passed, EWS and thermometer |
| CppUTest thermometer group | 25 of 25 tests ran, 56 checks, 0 ignored, 0 filtered out |
| Initial implementation | 14 tests and 35 checks at local commit `7f6239e` |
| Lifecycle and validation changes | 11 additional tests and 21 additional checks in the working tree at test time |

### Where to look when a test fails

| Behaviour | Example test | First place to check |
| --- | --- | --- |
| No duplicate status | `RepeatedStartDoesNotDuplicateStatus` | Guard in `start()` |
| Held button at startup | `HeldTriggerDuringStartupIsIgnored` | Initial trigger sample |
| Separate mode storage | `StoresBothModesIndependently` | `processCommand()` and `currentTemperature()` |
| Same-cycle update | `ProcessesCommandBeforeTrigger` | Call order in `update()` |
| Invalid input | `InvalidCommandPreservesLastValidTemperature` | Finite-value check before assignment |
| Shutdown | `RestartClearsStoredTemperature` | Both optional values in `stop()` |

[Controller source](../firmware/thermometer/src/Thermometer.cpp) · [Test cases](../firmware/thermometer/tests/test_thermometer.cpp) · [Test doubles](../firmware/thermometer/tests/fakes/) · [CTest registration](../tests/CMakeLists.txt)

## 6. Proposed next step — non-blocking measurements

The following design introduces a delay without blocking the application loop. It is separate from the behaviour covered by the 25 tests above.

```mermaid
stateDiagram-v2
    [*] --> Stopped
    Stopped --> Ready : start()
    Ready --> Measuring : Valid press
    Measuring --> Result : Delay elapsed
    Result --> Measuring : New valid press
    Ready --> Stopped : stop()
    Measuring --> Stopped : Cancel on stop()
    Result --> Stopped : stop()
```

Capture the mode, value and press timestamp together. Use a monotonic clock for the delay and Unix time for the event log. Allow incoming commands to update the next reading while the current one is pending.

| Proposed test | Expected result |
| --- | --- |
| Advance a fake clock to just before the deadline | No measurement has been published |
| Advance to the exact deadline | Exactly one result is displayed and published |
| Change temperature or mode during the delay | The pending result keeps the original value and mode |
| Press again while measuring | No second measurement is queued |
| Stop during measurement and advance time | No cancelled result is published |

### Planned MQTT boundary

Follow the [project MQTT contract](mqtt_contract.md). The adapter will receive values on `scenario/devices/<ID>/command/body` and `command/surface` under the same prefix. A successful press should produce one `event/measured` message with value, unit, mode and timestamp. The current two-argument publication method needs an extension to carry the original press time through a delay.

The hardware adapter must also handle switch bounce. Detecting a rising edge prevents repeats while a button stays high, but a bouncing switch can produce several edges.
