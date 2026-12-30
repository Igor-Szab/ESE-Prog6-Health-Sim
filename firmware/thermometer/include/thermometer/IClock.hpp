#pragma once

#include <cstdint>

namespace thermometer {

/** Monotonic time for durations and Unix time for the scenario log. */
class IClock
{
public:
    virtual ~IClock() = default;

    virtual std::uint32_t milliseconds() const = 0;
    virtual std::int64_t unixSeconds() const = 0;
};

} // namespace thermometer
