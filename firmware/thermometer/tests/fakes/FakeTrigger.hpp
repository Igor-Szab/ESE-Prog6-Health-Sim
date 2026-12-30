#pragma once

#include "thermometer/ITrigger.hpp"

namespace thermometer {

/**
 * @brief Simulates a physical thermometer trigger.
 *
 * Allows unit tests to control whether the trigger
 * is pressed or released.
 */
class FakeTrigger final : public ITrigger
{
public:
    bool isPressed() const override
    {
        return pressed;
    }

    bool pressed{false};
};

} // namespace thermometer