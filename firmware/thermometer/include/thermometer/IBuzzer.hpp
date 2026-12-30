#pragma once

namespace thermometer {

class IBuzzer
{
public:
    virtual ~IBuzzer() = default;

    virtual void beep() = 0;
};

} // namespace thermometer