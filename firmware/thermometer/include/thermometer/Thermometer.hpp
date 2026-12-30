#pragma once

#include "IBuzzer.hpp"
#include "IConnection.hpp"
#include "IDisplay.hpp"
#include "ITrigger.hpp"
#include "Types.hpp"

#include <optional>

namespace thermometer {

class Thermometer
{
public:
    Thermometer(
        IDisplay& display,
        IBuzzer& buzzer,
        ITrigger& trigger,
        IConnection& connection);

    void start();
    void stop();

    void update();

    void setMode(MeasurementMode mode);
    MeasurementMode mode() const;

private:
    void processCommand();
    void processTrigger();
    std::optional<double> currentTemperature() const;

    IDisplay& display_;
    IBuzzer& buzzer_;
    ITrigger& trigger_;
    IConnection& connection_;

    MeasurementMode mode_{MeasurementMode::Body};

    std::optional<double> bodyTemperature_;
    std::optional<double> surfaceTemperature_;

    bool previousTriggerState_{false};
};

} // namespace thermometer