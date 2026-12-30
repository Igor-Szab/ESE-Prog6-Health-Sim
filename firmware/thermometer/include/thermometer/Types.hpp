#pragma once

#include <cstdint>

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

enum class State
{
    Stopped,
    Ready,
    Measuring,
    Result
};

struct Measurement
{
    double valueC;
    MeasurementMode mode;
    std::int64_t timestamp; // Unix seconds at the trigger edge
};

} // namespace thermometer
