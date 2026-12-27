#include "joystick.hpp"

#include "adc_bus.hpp"

namespace
{
/* Measured on the board: about 3 at the left end and 4093 at the right end. */
constexpr int LEFT_BELOW = 1000;
constexpr int RIGHT_ABOVE = 3100;
constexpr int CENTER_LOW = 1500;
constexpr int CENTER_HIGH = 2600;
} // namespace

bool Joystick::init()
{
    armed = false; // the stick must be seen at the center first
    return true;   // the shared ADC is initialized in App_Start()
}

bool Joystick::poll(InputEvent& out)
{
    const int raw = readRaw();
    if (raw < 0)
    {
        return false;
    }
    if (!armed)
    {
        armed = raw > CENTER_LOW && raw < CENTER_HIGH;
        return false;
    }
    if (raw < LEFT_BELOW)
    {
        out.type = InputEvent::Type::Left;
    }
    else if (raw > RIGHT_ABOVE)
    {
        out.type = InputEvent::Type::Right;
    }
    else
    {
        return false;
    }
    armed = false;
    return true;
}

int Joystick::readRaw()
{
    return AdcBus::read(AdcBus::Channel::JoystickX);
}
