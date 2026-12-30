#pragma once

namespace thermometer {

enum class MeasurementMode
{
    Body,
    Surface
};

struct TemperatureCommand
{
    MeasurementMode mode;
    double valueC;
};

} // namespace thermometer