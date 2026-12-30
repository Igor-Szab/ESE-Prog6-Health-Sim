#pragma once

namespace thermometer {

class IDisplay
{
public:
    virtual ~IDisplay() = default;

    virtual void showReady() = 0;
    virtual void showMeasuring() = 0;
    virtual void showTemperature(double valueC) = 0;
};

} // namespace thermometer