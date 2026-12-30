#pragma once

#include "IBuzzer.hpp"
#include "IConnection.hpp"
#include "IDisplay.hpp"
#include "ITrigger.hpp"
#include "Types.hpp"

#include <optional>

namespace thermometer {

/**
 * @brief Controls the behaviour of a simulated thermometer.
 *
 * The thermometer receives temperature commands from the
 * scenario engine and performs measurements when the
 * trigger is pressed.
 *
 * Hardware and communication dependencies are supplied
 * through interfaces to allow independent unit testing.
 */
class Thermometer
{
public:
    /**
     * @brief Constructs a thermometer with external dependencies.
     */
    Thermometer(
        IDisplay& display,
        IBuzzer& buzzer,
        ITrigger& trigger,
        IConnection& connection);

    /**
     * @brief Starts the thermometer and announces its availability.
     */
    void start();

    /**
     * @brief Stops the thermometer and clears stored temperatures.
     */
    void stop();

    /**
     * @brief Processes incoming commands and trigger input.
     *
     * Should be called repeatedly from the application loop.
     */
    void update();

    /**
     * @brief Selects the measurement mode.
     */
    void setMode(MeasurementMode mode);

    /**
     * @brief Returns the currently selected measurement mode.
     */
    MeasurementMode mode() const;

    /**
     * @brief Returns whether the thermometer is running.
     */
    bool isRunning() const;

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
    bool running_{false};
};

} // namespace thermometer