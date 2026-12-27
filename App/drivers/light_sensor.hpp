#ifndef LIGHT_SENSOR_HPP
#define LIGHT_SENSOR_HPP

#include "../types.hpp"
#include "sensor_driver.hpp"

/* 5528 CDS in a divider (brighter = higher value). poll() returns true on the first
 * reading and whenever the day/night state changes. */
class LightSensor : public ISensorDriver<LightState>
{
public:
    bool init() override;
    bool poll(LightState& out) override;
    int lastRaw() const // for the log
    {
        return raw;
    }

private:
    int readRaw();

    LightState state = LightState::Day;
    bool hasState = false;
    int raw = -1;
};

#endif
