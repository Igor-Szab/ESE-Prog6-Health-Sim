#pragma once

#include "thermometer/IConnection.hpp"

#include <optional>
#include <queue>

namespace thermometer {

/**
 * @brief Simulates communication with the scenario engine.
 *
 * Incoming temperature commands are stored in a queue.
 * Published measurements and connection status changes
 * are recorded for verification.
 */
class FakeConnection final : public IConnection
{
public:
    std::optional<TemperatureCommand>
    receiveTemperatureCommand() override
    {
        if (commands_.empty()) {
            return std::nullopt;
        }

        const TemperatureCommand command =
            commands_.front();

        commands_.pop();

        return command;
    }

    void publishMeasurement(const Measurement& reading) override
    {
        lastMeasurement = reading.valueC;
        lastMeasurementMode = reading.mode;
        lastTimestamp = reading.timestamp;

        ++measurementCount;
    }

    void publishStatus(bool connected) override
    {
        lastStatus = connected;

        ++statusCount;
    }

    /**
     * @brief Simulates an incoming temperature command.
     *
     * @param mode Measurement mode.
     * @param valueC Temperature in degrees Celsius.
     */
    void addCommand(
        MeasurementMode mode,
        double valueC)
    {
        commands_.push(
            TemperatureCommand{mode, valueC});
    }

    int measurementCount{0};
    int statusCount{0};

    double lastMeasurement{0.0};
    std::int64_t lastTimestamp{0};

    MeasurementMode lastMeasurementMode{
        MeasurementMode::Body
    };

    bool lastStatus{false};

private:
    std::queue<TemperatureCommand> commands_;
};

} // namespace thermometer
