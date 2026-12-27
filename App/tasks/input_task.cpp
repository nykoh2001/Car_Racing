#include "input_task.hpp"

#include "../drivers/adc_bus.hpp"
#include "../util/uart_log.hpp"

namespace
{
/* Average, minimum and maximum over one print window, to see how much a channel moves. */
struct Stats
{
    int min = 4095;
    int max = 0;
    long sum = 0;
    int count = 0;

    void add(int value)
    {
        if (value < 0)
        {
            return; // conversion error
        }
        min = value < min ? value : min;
        max = value > max ? value : max;
        sum += value;
        ++count;
    }

    int average() const
    {
        return count > 0 ? static_cast<int>(sum / count) : -1;
    }
};
} // namespace

/* Step 1: only prints raw ADC values. Joystick (step 2) and LightSensor (step 4) come later. */
void InputTask::run()
{
    constexpr uint32_t PERIOD_MS = 10;
    constexpr uint32_t PRINT_EVERY = 50; // 500 ms

    TickType_t wake = xTaskGetTickCount();
    uint32_t ticks = 0;
    Stats joyX;
    Stats light;
    for (;;)
    {
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(PERIOD_MS));
        joyX.add(AdcBus::read(AdcBus::Channel::JoystickX));
        light.add(AdcBus::read(AdcBus::Channel::Light));
        if (++ticks < PRINT_EVERY)
        {
            continue;
        }

        uartLog("joyX=%4d (%4d..%4d)  light=%4d (%4d..%4d)\r\n", joyX.average(), joyX.min, joyX.max, light.average(),
                light.min, light.max);
        ticks = 0;
        joyX = Stats();
        light = Stats();
    }
}
