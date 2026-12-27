#ifndef COMBO_TASK_HPP
#define COMBO_TASK_HPP

#include "../game/combo_detector.hpp"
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

    ComboDetector detector;
    QueueHandle_t comboQueue;
    QueueHandle_t commandQueue;
    uint32_t commandDrops = 0;
};

#endif
