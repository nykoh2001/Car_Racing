#include "light_sensor.hpp"

#include "adc_bus.hpp"

namespace
{
/* Chosen from readings on the board: about 1170 in the room (must stay day), and night
 * should start when the sensor is covered to 500 or less. The gap is the hysteresis. */
constexpr int NIGHT_AT_OR_BELOW = 500;
constexpr int DAY_ABOVE = 800;
} // namespace

bool LightSensor::init()
{
    hasState = false;
    return true; // the shared ADC is initialized in App_Start()
}

bool LightSensor::poll(LightState& out)
{
    raw = readRaw();
    if (raw < 0)
    {
        return false;
    }

    LightState next = state;
    if (!hasState)
    {
        next = raw < (NIGHT_AT_OR_BELOW + DAY_ABOVE) / 2 ? LightState::Night : LightState::Day;
    }
    else if (raw <= NIGHT_AT_OR_BELOW)
    {
        next = LightState::Night;
    }
    else if (raw > DAY_ABOVE)
    {
        next = LightState::Day;
    }

    if (hasState && next == state)
    {
        return false;
    }
    hasState = true;
    state = next;
    out = next;
    return true;
}

int LightSensor::readRaw()
{
    return AdcBus::read(AdcBus::Channel::Light);
}
