#include "thermometer/Thermometer.hpp"

#include "fakes/FakeClock.hpp"
#include "fakes/FakeDisplay.hpp"
#include "fakes/FakeBuzzer.hpp"
#include "fakes/FakeTrigger.hpp"
#include "fakes/FakeConnection.hpp"
#include <limits>
#include <CppUTest/TestHarness.h>

using namespace thermometer;

/**
 * @brief Test fixture for the thermometer firmware.
 *
 * Each test receives a new thermometer instance and
 * independent fake hardware components.
 */
TEST_GROUP(ThermometerFirmware)
{
    FakeClock timer;
    FakeDisplay display;
    FakeBuzzer buzzer;
    FakeTrigger trigger;
    FakeConnection connection;

    Thermometer device{
        display,
        buzzer,
        trigger,
        connection,
        timer,
        700
    };

    void setup() override
    {
        device.start();
    }

    void teardown() override
    {
        device.stop();
    }

    void advance(std::uint32_t ms)
    {
        timer.nowMs += ms;
        device.update();
    }

    void pressTrigger()
    {
        beginPress();
        advance(700);
    }

    void beginPress()
    {
        trigger.pressed = true;
        device.update();
    }

    void releaseTrigger()
    {
        trigger.pressed = false;
        device.update();
    }
};

/**
 * Verify that the thermometer announces its connection
 * and displays the ready screen during startup.
 */
TEST(ThermometerFirmware, StartupDisplaysReadyAndPublishesStatus)
{
    LONGS_EQUAL(1, display.readyCount);
    LONGS_EQUAL(1, connection.statusCount);

    CHECK_TRUE(connection.lastStatus);
}

/**
 * Verify that shutdown publishes a disconnected status.
 */
TEST(ThermometerFirmware, StopPublishesDisconnectedStatus)
{
    device.stop();

    CHECK_FALSE(connection.lastStatus);
    LONGS_EQUAL(2, connection.statusCount);
}

/**
 * Verify that body mode is selected by default.
 */
TEST(ThermometerFirmware, DefaultModeIsBody)
{
    CHECK_TRUE(
        device.mode() == MeasurementMode::Body);
}

/**
 * Verify that the measurement mode can be changed.
 */
TEST(ThermometerFirmware, CanSwitchToSurfaceMode)
{
    device.setMode(MeasurementMode::Surface);

    CHECK_TRUE(
        device.mode() == MeasurementMode::Surface);
}

/**
 * A temperature command alone must not trigger
 * a measurement.
 */
TEST(ThermometerFirmware, CommandDoesNotTriggerMeasurement)
{
    connection.addCommand(
        MeasurementMode::Body,
        37.2);

    device.update();

    LONGS_EQUAL(0, connection.measurementCount);
    LONGS_EQUAL(0, display.temperatureCount);
    LONGS_EQUAL(0, buzzer.beepCount);
}

/**
 * A trigger press without an available temperature
 * must not produce an invalid measurement.
 */
TEST(ThermometerFirmware, NoMeasurementWithoutTemperature)
{
    pressTrigger();

    LONGS_EQUAL(0, connection.measurementCount);
    LONGS_EQUAL(0, display.temperatureCount);
    LONGS_EQUAL(0, buzzer.beepCount);
}

/**
 * Verify that a body temperature is displayed,
 * announced and published correctly.
 */
TEST(ThermometerFirmware, MeasuresBodyTemperature)
{
    connection.addCommand(
        MeasurementMode::Body,
        37.2);

    device.update();

    pressTrigger();

    LONGS_EQUAL(1, display.measuringCount);
    LONGS_EQUAL(1, display.temperatureCount);
    LONGS_EQUAL(1, buzzer.beepCount);
    LONGS_EQUAL(1, connection.measurementCount);

    DOUBLES_EQUAL(
        37.2,
        display.lastTemperature,
        0.001);

    DOUBLES_EQUAL(
        37.2,
        connection.lastMeasurement,
        0.001);

    CHECK_TRUE(
        connection.lastMeasurementMode
        == MeasurementMode::Body);
}

/**
 * Verify that surface mode uses the surface
 * temperature supplied by the scenario engine.
 */
TEST(ThermometerFirmware, MeasuresSurfaceTemperature)
{
    device.setMode(MeasurementMode::Surface);

    connection.addCommand(
        MeasurementMode::Surface,
        32.5);

    device.update();

    pressTrigger();

    LONGS_EQUAL(1, connection.measurementCount);

    DOUBLES_EQUAL(
        32.5,
        connection.lastMeasurement,
        0.001);

    CHECK_TRUE(
        connection.lastMeasurementMode
        == MeasurementMode::Surface);
}

/**
 * Holding the button must only produce one measurement.
 */
TEST(ThermometerFirmware, HoldingTriggerDoesNotRepeatMeasurement)
{
    connection.addCommand(
        MeasurementMode::Body,
        37.0);

    device.update();

    pressTrigger();

    device.update();
    device.update();
    device.update();

    LONGS_EQUAL(1, connection.measurementCount);
    LONGS_EQUAL(1, buzzer.beepCount);
}

/**
 * Releasing and pressing the button again must
 * produce another measurement.
 */
TEST(ThermometerFirmware, SecondPressProducesSecondMeasurement)
{
    connection.addCommand(
        MeasurementMode::Body,
        37.0);

    device.update();

    pressTrigger();
    releaseTrigger();
    pressTrigger();

    LONGS_EQUAL(2, connection.measurementCount);
    LONGS_EQUAL(2, buzzer.beepCount);
}

/**
 * The most recently received temperature should
 * be used when the trigger is pressed.
 */
TEST(ThermometerFirmware, UsesLatestReceivedTemperature)
{
    connection.addCommand(
        MeasurementMode::Body,
        36.5);

    device.update();

    connection.addCommand(
        MeasurementMode::Body,
        39.2);

    device.update();

    pressTrigger();

    DOUBLES_EQUAL(
        39.2,
        connection.lastMeasurement,
        0.001);
}

/**
 * Body and surface temperatures must be stored
 * independently.
 */
TEST(ThermometerFirmware, StoresBothModesIndependently)
{
    connection.addCommand(
        MeasurementMode::Body,
        38.5);

    connection.addCommand(
        MeasurementMode::Surface,
        25.0);

    device.update();
    device.update();

    pressTrigger();

    DOUBLES_EQUAL(
        38.5,
        connection.lastMeasurement,
        0.001);

    releaseTrigger();

    device.setMode(MeasurementMode::Surface);

    pressTrigger();

    DOUBLES_EQUAL(
        25.0,
        connection.lastMeasurement,
        0.001);

    LONGS_EQUAL(2, connection.measurementCount);
}

/**
 * A body temperature must never be used as a
 * replacement for a missing surface temperature.
 */
TEST(ThermometerFirmware, DoesNotUseTemperatureFromWrongMode)
{
    connection.addCommand(
        MeasurementMode::Body,
        37.5);

    device.update();

    device.setMode(MeasurementMode::Surface);

    pressTrigger();

    LONGS_EQUAL(0, connection.measurementCount);
    LONGS_EQUAL(0, display.temperatureCount);
}

/**
 * Verify that an incoming command can be processed
 * during the same update as a trigger press.
 */
TEST(ThermometerFirmware, ProcessesCommandBeforeTrigger)
{
    connection.addCommand(
        MeasurementMode::Body,
        38.1);

    pressTrigger();

    LONGS_EQUAL(1, connection.measurementCount);

    DOUBLES_EQUAL(
        38.1,
        connection.lastMeasurement,
        0.001);
}

/**
 * Verify that the thermometer is running after startup.
 */
TEST(ThermometerFirmware, IsRunningAfterStartup)
{
    CHECK_TRUE(device.isRunning());
}

/**
 * Verify that the thermometer stops correctly.
 */
TEST(ThermometerFirmware, IsNotRunningAfterShutdown)
{
    device.stop();

    CHECK_FALSE(device.isRunning());
}

/**
 * Repeated startup calls must not generate
 * additional connection announcements.
 */
TEST(ThermometerFirmware, RepeatedStartDoesNotDuplicateStatus)
{
    device.start();
    device.start();

    LONGS_EQUAL(1, connection.statusCount);
    LONGS_EQUAL(1, display.readyCount);
}

/**
 * Repeated shutdown calls must not generate
 * additional disconnection announcements.
 */
TEST(ThermometerFirmware, RepeatedStopDoesNotDuplicateStatus)
{
    device.stop();
    device.stop();

    LONGS_EQUAL(2, connection.statusCount);

    CHECK_FALSE(connection.lastStatus);
}

/**
 * A stopped thermometer must ignore trigger input.
 */
TEST(ThermometerFirmware, CannotMeasureWhileStopped)
{
    connection.addCommand(
        MeasurementMode::Body,
        37.5);

    device.update();

    device.stop();

    pressTrigger();

    LONGS_EQUAL(0, connection.measurementCount);
    LONGS_EQUAL(0, buzzer.beepCount);
    LONGS_EQUAL(0, display.temperatureCount);
}

/**
 * A thermometer must ignore commands and trigger
 * input before its first startup.
 */
TEST(ThermometerFirmware, CannotMeasureBeforeStartup)
{
    FakeDisplay localDisplay;
    FakeBuzzer localBuzzer;
    FakeTrigger localTrigger;
    FakeConnection localConnection;

    Thermometer inactiveDevice{
        localDisplay,
        localBuzzer,
        localTrigger,
        localConnection,
        timer
    };

    localConnection.addCommand(
        MeasurementMode::Body,
        37.5);

    localTrigger.pressed = true;

    inactiveDevice.update();

    CHECK_FALSE(inactiveDevice.isRunning());

    LONGS_EQUAL(0, localConnection.measurementCount);
    LONGS_EQUAL(0, localDisplay.temperatureCount);
    LONGS_EQUAL(0, localBuzzer.beepCount);
}

/**
 * Stored temperatures must be cleared during shutdown.
 */
TEST(ThermometerFirmware, RestartClearsStoredTemperature)
{
    connection.addCommand(
        MeasurementMode::Body,
        38.5);

    device.update();

    device.stop();
    device.start();

    pressTrigger();

    LONGS_EQUAL(0, connection.measurementCount);
}

/**
 * Holding the trigger during startup must not
 * automatically perform a measurement.
 */
TEST(ThermometerFirmware, HeldTriggerDuringStartupIsIgnored)
{
    device.stop();

    trigger.pressed = true;

    device.start();

    connection.addCommand(
        MeasurementMode::Body,
        37.2);

    device.update();

    LONGS_EQUAL(0, connection.measurementCount);

    releaseTrigger();
    pressTrigger();

    LONGS_EQUAL(1, connection.measurementCount);
}

/**
 * A NaN temperature must be rejected.
 */
TEST(ThermometerFirmware, RejectsNaNTemperature)
{
    connection.addCommand(
        MeasurementMode::Body,
        std::numeric_limits<double>::quiet_NaN());

    device.update();

    pressTrigger();

    LONGS_EQUAL(0, connection.measurementCount);
    LONGS_EQUAL(0, display.temperatureCount);
}

/**
 * Infinite temperatures must be rejected.
 */
TEST(ThermometerFirmware, RejectsInfiniteTemperature)
{
    connection.addCommand(
        MeasurementMode::Body,
        std::numeric_limits<double>::infinity());

    device.update();

    pressTrigger();

    LONGS_EQUAL(0, connection.measurementCount);
}

/**
 * Invalid commands must not overwrite previously
 * received valid temperatures.
 */
TEST(ThermometerFirmware, InvalidCommandPreservesLastValidTemperature)
{
    connection.addCommand(
        MeasurementMode::Body,
        37.2);

    device.update();

    connection.addCommand(
        MeasurementMode::Body,
        std::numeric_limits<double>::quiet_NaN());

    device.update();

    pressTrigger();

    LONGS_EQUAL(1, connection.measurementCount);

    DOUBLES_EQUAL(
        37.2,
        connection.lastMeasurement,
        0.001);
}

TEST(ThermometerFirmware, CompletesOnceAtDeadline)
{
    CHECK_TRUE(device.state() == State::Ready);
    connection.addCommand(MeasurementMode::Body, 37.2);
    beginPress();
    CHECK_TRUE(device.state() == State::Measuring);
    LONGS_EQUAL(1, display.measuringCount);
    advance(699);
    LONGS_EQUAL(0, connection.measurementCount);
    LONGS_EQUAL(0, display.temperatureCount);
    LONGS_EQUAL(0, buzzer.beepCount);
    advance(1);
    CHECK_TRUE(device.state() == State::Result);
    advance(700);
    LONGS_EQUAL(1, connection.measurementCount);
    LONGS_EQUAL(1, buzzer.beepCount);
}

TEST(ThermometerFirmware, PreservesTriggerTimeModeAndValue)
{
    connection.addCommand(MeasurementMode::Body, 37.2);
    beginPress();
    timer.epoch += 10;
    device.setMode(MeasurementMode::Surface);
    connection.addCommand(MeasurementMode::Body, 39.0);
    advance(100);
    LONGS_EQUAL(0, connection.measurementCount);
    advance(650);
    LONGS_EQUAL(1700000000, connection.lastTimestamp);
    CHECK_TRUE(connection.lastMeasurementMode == MeasurementMode::Body);
    DOUBLES_EQUAL(37.2, connection.lastMeasurement, 0.001);
    DOUBLES_EQUAL(37.2, display.lastTemperature, 0.001);
    releaseTrigger();
    device.setMode(MeasurementMode::Body);
    pressTrigger();
    DOUBLES_EQUAL(39.0, connection.lastMeasurement, 0.001);
}

TEST(ThermometerFirmware, IgnoresSecondPressWhileBusy)
{
    connection.addCommand(MeasurementMode::Body, 37.2);
    beginPress();
    advance(100);
    releaseTrigger();
    beginPress();
    advance(600);
    LONGS_EQUAL(1, connection.measurementCount);
    advance(800);
    LONGS_EQUAL(1, display.measuringCount);
    LONGS_EQUAL(1, connection.measurementCount);
}

TEST(ThermometerFirmware, StopCancelsPendingResult)
{
    connection.addCommand(MeasurementMode::Body, 37.2);
    beginPress();
    device.stop();
    CHECK_TRUE(device.state() == State::Stopped);
    device.start();
    advance(800);
    LONGS_EQUAL(0, connection.measurementCount);
    LONGS_EQUAL(0, buzzer.beepCount);
}

TEST(ThermometerFirmware, TimerSurvivesCounterRollover)
{
    timer.nowMs = std::numeric_limits<std::uint32_t>::max() - 300;
    connection.addCommand(MeasurementMode::Body, 37.2);
    beginPress();
    advance(699);
    LONGS_EQUAL(0, connection.measurementCount);
    advance(1);
    LONGS_EQUAL(1, connection.measurementCount);
}
