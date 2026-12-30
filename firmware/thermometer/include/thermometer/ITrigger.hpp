#pragma once

namespace thermometer {

class ITrigger
{
public:
    virtual ~ITrigger() = default;

    virtual bool isPressed() const = 0;
};

} // namespace thermometer