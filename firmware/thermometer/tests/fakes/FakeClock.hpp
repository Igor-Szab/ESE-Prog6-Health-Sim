#pragma once

#include "thermometer/IClock.hpp"

namespace thermometer {

/** Tests control elapsed time and wall-clock corrections independently. */
class FakeClock final : public IClock
{
public:
    std::uint32_t milliseconds() const override { return nowMs; }
    std::int64_t unixSeconds() const override { return epoch; }

    std::uint32_t nowMs{0};
    std::int64_t epoch{1700000000};
};

} // namespace thermometer
