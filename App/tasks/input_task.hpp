#ifndef INPUT_TASK_HPP
#define INPUT_TASK_HPP

#include "../drivers/joystick.hpp"
#include "../drivers/light_sensor.hpp"
#include "FreeRTOS.h"
#include "queue.h"
#include "task.hpp"

class InputTask : public Task
{
public:
    InputTask(QueueHandle_t inputQueue, QueueHandle_t lightMailbox)
        : inputQueue(inputQueue), lightMailbox(lightMailbox)
    {
    }

private:
    void run() override;

    Joystick joystick;
    LightSensor lightSensor;
    QueueHandle_t inputQueue;
    QueueHandle_t lightMailbox;
    uint32_t inputDrops = 0;
};

#endif
