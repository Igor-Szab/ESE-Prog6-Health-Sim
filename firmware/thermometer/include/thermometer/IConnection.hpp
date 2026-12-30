#pragma once

#include "Types.hpp"

#include <optional>

namespace thermometer {

class IConnection
{
public:
    virtual ~IConnection() = default;

    virtual std::optional<TemperatureCommand>
    receiveTemperatureCommand() = 0;

    virtual void publishMeasurement(
        double valueC,
        MeasurementMode mode) = 0;

    virtual void publishStatus(bool connected) = 0;
};

} // namespace thermometer