#include "input_task.hpp"

#include "../drivers/adc_bus.hpp"
#include "../util/uart_log.hpp"

void InputTask::run()
{
    constexpr uint32_t PERIOD_MS = 10;
    constexpr uint32_t LIGHT_EVERY = 20;  // 200 ms
    constexpr uint32_t PRINT_EVERY = 100; // 1 s

    joystick.init();
    lightSensor.init();

    TickType_t wake = xTaskGetTickCount();
    uint32_t ticks = 0;
    uint32_t lightTicks = LIGHT_EVERY - 1; // read the light on the first pass
    for (;;)
    {
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(PERIOD_MS));

        InputEvent event;
        if (joystick.poll(event))
        {
            if (xQueueSend(inputQueue, &event, 0) != pdTRUE)
            {
                ++inputDrops;
                uartLog("input queue drops=%lu\r\n", static_cast<unsigned long>(inputDrops));
            }
            uartLog("JOY %s\r\n", event.type == InputEvent::Type::Left ? "left" : "right");
        }

        if (++lightTicks >= LIGHT_EVERY)
        {
            lightTicks = 0;
            LightState light;
            if (lightSensor.poll(light))
            {
                xQueueOverwrite(lightMailbox, &light);
                uartLog("LIGHT %s raw=%d\r\n", light == LightState::Night ? "night" : "day", lightSensor.lastRaw());
            }
        }

        /* Raw values for wiring checks and for choosing the light thresholds in step 4. */
        if (++ticks >= PRINT_EVERY)
        {
            ticks = 0;
            uartLog("joyX=%d light=%d\r\n", AdcBus::read(AdcBus::Channel::JoystickX),
                    AdcBus::read(AdcBus::Channel::Light));
        }
    }
}
