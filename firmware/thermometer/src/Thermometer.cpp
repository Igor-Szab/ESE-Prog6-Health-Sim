#include "thermometer/Thermometer.hpp"

#include <cmath>

namespace thermometer {

Thermometer::Thermometer(
    IDisplay& display,
    IBuzzer& buzzer,
    ITrigger& trigger,
    IConnection& connection,
    IClock& clock,
    std::uint32_t delayMs)
    : display_(display),
      buzzer_(buzzer),
      trigger_(trigger),
      connection_(connection),
      clock_(clock),
      delayMs_(delayMs)
{
}

void Thermometer::start()
{
    // Prevent repeated initialization.
    if (isRunning()) {
        return;
    }

    state_ = State::Ready;

    // A held trigger during startup must not
    // immediately produce a measurement.
    previousTriggerState_ = trigger_.isPressed();

    display_.showReady();

    connection_.publishStatus(true);
}

void Thermometer::stop()
{
    // Prevent repeated shutdown operations.
    if (!isRunning()) {
        return;
    }

    state_ = State::Stopped;
    pending_ = {};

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
    if (!isRunning()) {
        return;
    }

    processCommand();
    processTrigger();
    finishIfDue();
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
    return state_ != State::Stopped;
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
    const bool pressed = trigger_.isPressed();
    const bool risingEdge = pressed && !previousTriggerState_;
    previousTriggerState_ = pressed;

    // Consume edges while busy so a held button cannot queue a reading.
    if (!risingEdge || state_ == State::Measuring) {
        return;
    }

    const auto temperature = currentTemperature();
    if (!temperature) {
        return;
    }

    startedMs_ = clock_.milliseconds();
    pending_ = Measurement{*temperature, mode_, clock_.unixSeconds()};
    state_ = State::Measuring;
    display_.showMeasuring();
}

void Thermometer::finishIfDue()
{
    if (state_ != State::Measuring) {
        return;
    }

    // Unsigned subtraction handles rollover of the millisecond counter.
    const std::uint32_t elapsed = clock_.milliseconds() - startedMs_;
    if (elapsed < delayMs_) {
        return;
    }

    const Measurement result = pending_;
    state_ = State::Result;
    display_.showTemperature(result.valueC);
    buzzer_.beep();
    connection_.publishMeasurement(result);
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
