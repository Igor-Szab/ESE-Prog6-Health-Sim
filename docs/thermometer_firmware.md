# Thermometer firmware

**ESE Health Simulation · Programming 6 · C++17**

The scenario engine supplies simulated temperatures. The nurse decides when to measure by pressing the trigger. A valid press produces one displayed temperature, one beep and one call to publish the measurement.

The controller captures a reading on a valid press and completes it on the first update at or after the configured delay. The 700 ms default is a simulation choice. The application must keep calling `update()` throughout the delay.

## 1. How a measurement works

Each update consumes at most one command before sampling the button. A body command and a press in the same update use the new body value if body mode is selected. An incoming command alone never starts a measurement.

```mermaid
flowchart TD
    A["Running update"] --> B["Process one available command"]
    B --> C["Sample trigger and remember its level"]
    C --> D{"Already measuring?"}
    D -->|Yes| E{"Delay elapsed?"}
    D -->|No| F{"New press and stored value?"}
    F -->|Yes| G["Capture value, mode and Unix time"]
    G --> H["Show measuring and start timer"]
    H --> E
    F -->|No| Z["Return"]
    E -->|No| Z
    E -->|Yes| I["Display result, beep and publish once"]
    I --> Z
```

### Example with a changing scenario

| Elapsed time | Input | Controller response |
| --- | --- | --- |
| 0 ms | Body 37.2 °C and a new press | Capture 37.2 °C and the press timestamp |
| 100 ms | Body 39.0 °C while held | Store 39.0 °C for a future press |
| 699 ms | Held | Remain in Measuring |
| 700 ms | Held | Display and publish 37.2 °C once |
| 850 ms | Release | Keep the result visible |
| 900 ms | Press | Start a new reading of 39.0 °C |

## 2. Class design

[The controller](../firmware/thermometer/include/thermometer/Thermometer.hpp) receives five interface references through its constructor. The application owns the objects and must keep them alive as long as the controller uses them.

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
        +state() State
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
    class IClock {
        <<interface>>
        +milliseconds()
        +unixSeconds()
    }
    Thermometer --> IClock
    IClock <|.. FakeClock
    class IConnection {
        <<interface>>
        +receiveTemperatureCommand()
        +publishMeasurement(Measurement reading)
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
| `FakeClock` | Elapsed milliseconds and Unix seconds can advance independently |
| `FakeDisplay` | Ready, measuring and temperature call counts, plus the last displayed value |
| `FakeBuzzer` | Number of beep requests |
| `FakeTrigger` | Pressed or released input level |
| `FakeConnection` | FIFO command queue, status changes, measurement count, last mode and value |

Each fake implements the same interface as a future hardware or transport adapter. This lets a test exercise the production controller without a broker, board or physical display.

## 3. Current lifecycle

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

The controller uses monotonic milliseconds for elapsed time. Unsigned subtraction tolerates one counter rollover for normal polling intervals. Unix seconds identify when the nurse pressed the trigger. A wall-clock correction cannot shorten the delay.

A rising edge sampled while measuring is consumed, including on the update that completes a result. The nurse must release and press again. Stopping cancels any pending result.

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
    Note over T: Keep processing updates until the delay expires
    T->>D: showTemperature(37.2)
    T->>S: beep()
    T->>C: publishMeasurement with original press time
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

The following Windows results describe the earlier baseline at `865aa19`. Run the commands above again after applying the timing changes.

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

## 6. Timing tests and integration

The suite now contains 30 cases. Five use the fake clock to exercise the exact deadline, a late update with a changed temperature and mode, a second press while busy, shutdown during measurement and counter rollover. No test needs a real sleep.

The application must supply an `IClock` implementation. The connection receives one `Measurement` with `valueC`, `mode` and `timestamp`. A future MQTT adapter should map it to `value`, `unit` (C), `mode` and `timestamp` on `scenario/devices/<ID>/event/measured`. See the [MQTT contract](mqtt_contract.md).

The host tests use fake hardware. Physical switch debouncing, MQTT delivery, temperature variation and fever indication remain separate work.
