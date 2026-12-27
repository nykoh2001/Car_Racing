#ifndef SENSOR_DRIVER_HPP
#define SENSOR_DRIVER_HPP

/* Common init/poll contract of the sensor drivers. poll() never blocks on the sensor
 * and changes 'out' only when it returns true. */
template <typename T>
class ISensorDriver
{
public:
    virtual bool init() = 0;
    virtual bool poll(T& out) = 0;

protected:
    ~ISensorDriver() = default; // never deleted through the interface
};

#endif
