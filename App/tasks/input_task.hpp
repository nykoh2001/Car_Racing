#ifndef INPUT_TASK_HPP
#define INPUT_TASK_HPP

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

    QueueHandle_t inputQueue;
    QueueHandle_t lightMailbox;
};

#endif
