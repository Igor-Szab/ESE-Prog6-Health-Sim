#include "thermometer/Thermometer.hpp"

#include <cmath>

namespace thermometer {

Thermometer::Thermometer(
    IDisplay& display,
    IBuzzer& buzzer,
    ITrigger& trigger,
    IConnection& connection)
    : display_(display),
      buzzer_(buzzer),
      trigger_(trigger),
      connection_(connection)
{
}

void Thermometer::start()
{
    // Prevent repeated initialization.
    if (running_) {
        return;
    }

    running_ = true;

    // A held trigger during startup must not
    // immediately produce a measurement.
    previousTriggerState_ = trigger_.isPressed();

    display_.showReady();

    connection_.publishStatus(true);
}

void Thermometer::stop()
{
    // Prevent repeated shutdown operations.
    if (!running_) {
        return;
    }

    running_ = false;

    // Prevent previously stored temperatures from
    // being reused after restarting the device.
    bodyTemperature_.reset();
    surfaceTemperature_.reset();

    previousTriggerState_ = false;

    connection_.publishStatus(false);
}

void Thermometer::update()
{
    // Ignore commands and trigger input while stopped.
    if (!running_) {
        return;
    }

    processCommand();
    processTrigger();
}

void Thermometer::setMode(MeasurementMode mode)
{
    mode_ = mode;
}

MeasurementMode Thermometer::mode() const
{
    return mode_;
}

bool Thermometer::isRunning() const
{
    return running_;
}

void Thermometer::processCommand()
{
    const auto command =
        connection_.receiveTemperatureCommand();

    if (!command.has_value()) {
        return;
    }

    // Reject invalid floating-point temperatures.
    if (!std::isfinite(command->valueC)) {
        return;
    }

    // Store body and surface temperatures independently.
    switch (command->mode) {
        case MeasurementMode::Body:
            bodyTemperature_ = command->valueC;
            break;

        case MeasurementMode::Surface:
            surfaceTemperature_ = command->valueC;
            break;

        default:
            return;
    }
}

void Thermometer::processTrigger()
{
    const bool triggerPressed = trigger_.isPressed();

    // Only react to the rising edge of the trigger.
    if (triggerPressed && !previousTriggerState_) {

        const auto temperature = currentTemperature();

        // A measurement requires a valid temperature
        // for the selected measurement mode.
        if (temperature.has_value()) {

            display_.showMeasuring();

            buzzer_.beep();

            display_.showTemperature(*temperature);

            connection_.publishMeasurement(
                *temperature,
                mode_);
        }
    }

    previousTriggerState_ = triggerPressed;
}

std::optional<double> Thermometer::currentTemperature() const
{
    switch (mode_) {
        case MeasurementMode::Body:
            return bodyTemperature_;

        case MeasurementMode::Surface:
            return surfaceTemperature_;

        default:
            return std::nullopt;
    }
}

} // namespace thermometer