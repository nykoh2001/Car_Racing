#ifndef JOYSTICK_HPP
#define JOYSTICK_HPP

#include "../types.hpp"
#include "sensor_driver.hpp"

/* KY-023 left/right axis. poll() returns true once per tilt; the stick has to return
 * to the center before the next event. */
class Joystick : public ISensorDriver<InputEvent>
{
public:
    bool init() override;
    bool poll(InputEvent& out) override;

private:
    int readRaw();

    bool armed = false;
};

#endif
