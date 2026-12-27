#ifndef COMBO_TASK_HPP
#define COMBO_TASK_HPP

#include "FreeRTOS.h"
#include "queue.h"
#include "task.hpp"

class ComboTask : public Task
{
public:
    ComboTask(QueueHandle_t comboQueue, QueueHandle_t commandQueue) : comboQueue(comboQueue), commandQueue(commandQueue)
    {
    }

private:
    void run() override;

    QueueHandle_t comboQueue;
    QueueHandle_t commandQueue;
};

#endif
