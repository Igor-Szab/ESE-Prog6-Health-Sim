#pragma once

#include "thermometer/IDisplay.hpp"

namespace thermometer {

/**
 * @brief Simulates a thermometer display for unit testing.
 *
 * Stores the most recently displayed temperature and counts
 * how often each display operation is performed.
 */
class FakeDisplay final : public IDisplay
{
public:
    void showReady() override
    {
        ++readyCount;
    }

    void showMeasuring() override
    {
        ++measuringCount;
    }

    void showTemperature(double valueC) override
    {
        lastTemperature = valueC;
        ++temperatureCount;
    }

    int readyCount{0};
    int measuringCount{0};
    int temperatureCount{0};

    double lastTemperature{0.0};
};

} // namespace thermometer