#include "thermometer/Thermometer.hpp"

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
    display_.showReady();
    connection_.publishStatus(true);
}

void Thermometer::stop()
{
    connection_.publishStatus(false);
}

void Thermometer::update()
{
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

void Thermometer::processCommand()
{
    const auto command =
        connection_.receiveTemperatureCommand();

    if (!command.has_value()) {
        return;
    }

    if (command->mode == MeasurementMode::Body) {
        bodyTemperature_ = command->valueC;
    } else {
        surfaceTemperature_ = command->valueC;
    }
}

void Thermometer::processTrigger()
{
    const bool triggerPressed = trigger_.isPressed();

    // Only react to the rising edge of the trigger.
    if (triggerPressed && !previousTriggerState_) {
        const auto temperature = currentTemperature();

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
    if (mode_ == MeasurementMode::Body) {
        return bodyTemperature_;
    }

    return surfaceTemperature_;
}

} // namespace thermometer