#pragma once

#include "thermometer/IBuzzer.hpp"

namespace thermometer {

/**
 * @brief Simulates the thermometer buzzer.
 *
 * Records the number of requested beeps without
 * requiring physical hardware.
 */
class FakeBuzzer final : public IBuzzer
{
public:
    void beep() override
    {
        ++beepCount;
    }

    int beepCount{0};
};

} // namespace thermometer